// SPDX-License-Identifier: GPL-2.0
#include <linux/module.h>
#include <linux/sched/signal.h>
#include <linux/cred.h>
#include <linux/rcupdate.h>
#include <linux/errno.h>
#include <linux/pid.h>
#include <linux/vtkm_provider.h>
static int vtkm_query(pid_t pid, struct vtkm_task_info_kern *out) {
 struct pid *spid; struct task_struct *task; const struct cred *cred;
 if (pid<=0 || !out) return -EINVAL;
 spid=find_get_pid(pid);
 if (!spid) return -ESRCH;
 rcu_read_lock(); task=pid_task(spid,PIDTYPE_PID); if (task) get_task_struct(task); rcu_read_unlock();
 put_pid(spid);
 if (!task) return -ESRCH;
 cred=get_task_cred(task);
 if (!uid_eq(current_euid(),cred->euid) && !capable(CAP_SYS_PTRACE)) { put_cred(cred); put_task_struct(task); return -EPERM; }
 out->pid=task_pid_nr(task); out->tgid=task_tgid_nr(task);
 rcu_read_lock(); out->parent_pid=task_pid_nr(rcu_dereference(task->real_parent)); rcu_read_unlock();
 out->state=READ_ONCE(task->__state); out->flags=READ_ONCE(task->flags); get_task_comm(out->comm,task);
 put_cred(cred); put_task_struct(task); return 0;
}
static const struct vtkm_provider provider={.owner=THIS_MODULE,.query=vtkm_query};
static int __init vtkm_init(void) { return vtkm_register_provider(&provider); }
static void __exit vtkm_exit(void) { vtkm_unregister_provider(&provider); }
module_init(vtkm_init); module_exit(vtkm_exit);
MODULE_LICENSE("GPL"); MODULE_AUTHOR("Автор: редактируемое поле");
MODULE_DESCRIPTION("VTKM task_struct demo provider");
