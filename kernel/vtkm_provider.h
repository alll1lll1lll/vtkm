#ifndef _LINUX_VTKM_PROVIDER_H
#define _LINUX_VTKM_PROVIDER_H
#include <linux/types.h>
#include <linux/module.h>
struct vtkm_task_info_kern { pid_t pid, tgid, parent_pid; unsigned int state, flags; char comm[16]; };
struct vtkm_provider { struct module *owner; int (*query)(pid_t, struct vtkm_task_info_kern *); };
int vtkm_register_provider(const struct vtkm_provider *provider);
void vtkm_unregister_provider(const struct vtkm_provider *provider);
#endif
