#define _GNU_SOURCE
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/syscall.h>
#include "../include/vtkm_abi.h"
int main(int argc,char **argv) {
 char *end=NULL; long n; struct vtkm_task_info i;
 if(argc!=2){fprintf(stderr,"Usage: %s PID\n",argv[0]);return 2;}
 errno=0; n=strtol(argv[1],&end,10);
 if(errno || !end || *end || n<=0 || n>2147483647L){fprintf(stderr,"PID must be a positive decimal integer\n");return 2;}
 memset(&i,0,sizeof(i)); if(syscall(__NR_vtkm_get_task_info,(int)n,&i)<0){perror("vtkm_get_task_info");return 1;}
 if(i.abi_version!=VTKM_ABI_VERSION){fprintf(stderr,"Unsupported ABI version %u\n",i.abi_version);return 1;}
 printf("pid: %d\ntgid: %d\nparent_pid: %d\nstate: 0x%x\nflags: 0x%x\ncomm: %.*s\n",i.pid,i.tgid,i.parent_pid,i.state,i.flags,(int)sizeof(i.comm),i.comm); return 0;
}
