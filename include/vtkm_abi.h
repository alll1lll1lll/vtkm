#ifndef VTKM_ABI_H
#define VTKM_ABI_H
#include <linux/types.h>
#define VTKM_ABI_VERSION 1
struct vtkm_task_info { __u32 abi_version; __s32 pid, tgid, parent_pid; __u32 state, flags; char comm[16]; };
#define __NR_vtkm_get_task_info 548
#endif
