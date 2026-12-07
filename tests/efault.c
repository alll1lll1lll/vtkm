#define _GNU_SOURCE
#include <errno.h>
#include <stdio.h>
#include <unistd.h>
#include <sys/syscall.h>
#include "../include/vtkm_abi.h"
int main(void) {
    errno = 0;
    long rc = syscall(__NR_vtkm_get_task_info, getpid(), (void *)1);
    if (rc == -1 && errno == EFAULT) { puts("PASS: EFAULT"); return 0; }
    fprintf(stderr, "FAIL: rc=%ld errno=%d (expected EFAULT)\n", rc, errno);
    return 1;
}
