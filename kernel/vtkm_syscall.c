// SPDX-License-Identifier: GPL-2.0
#include <linux/kernel.h>
#include <linux/syscalls.h>
#include <linux/uaccess.h>
#include <linux/mutex.h>
#include <linux/module.h>
#include <linux/vtkm_provider.h>
#include <linux/vtkm_abi.h>
static DEFINE_MUTEX(vtkm_provider_lock);
static const struct vtkm_provider *active_provider;
int vtkm_register_provider(const struct vtkm_provider *p) {
 int ret=0; if (!p || !p->owner || !p->query) return -EINVAL;
 mutex_lock(&vtkm_provider_lock); if (active_provider) ret=-EBUSY; else active_provider=p;
 mutex_unlock(&vtkm_provider_lock); return ret;
}
EXPORT_SYMBOL_GPL(vtkm_register_provider);
void vtkm_unregister_provider(const struct vtkm_provider *p) {
 mutex_lock(&vtkm_provider_lock); if (active_provider==p) active_provider=NULL; mutex_unlock(&vtkm_provider_lock);
}
EXPORT_SYMBOL_GPL(vtkm_unregister_provider);
SYSCALL_DEFINE2(vtkm_get_task_info, pid_t, pid, struct vtkm_task_info __user *, out) {
 const struct vtkm_provider *p; struct vtkm_task_info_kern k={}; struct vtkm_task_info u={}; int ret;
 if (pid<=0 || !out) return -EINVAL;
 mutex_lock(&vtkm_provider_lock); p=active_provider;
 if (!p || !try_module_get(p->owner)) p=NULL; mutex_unlock(&vtkm_provider_lock);
 if (!p) return -ENODEV; ret=p->query(pid,&k); module_put(p->owner); if (ret) return ret;
 u.abi_version=VTKM_ABI_VERSION; u.pid=k.pid; u.tgid=k.tgid; u.parent_pid=k.parent_pid; u.state=k.state; u.flags=k.flags;
 memcpy(u.comm,k.comm,sizeof(u.comm)); if (copy_to_user(out,&u,sizeof(u))) return -EFAULT; return 0;
}
