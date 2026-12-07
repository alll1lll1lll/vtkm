#!/usr/bin/env bash
set -euo pipefail
[[ $# == 1 ]] || { echo "Usage: $0 /path/to/linux-msft-wsl-source" >&2; exit 2; }
K=$(cd "$1" && pwd)
T="$K/arch/x86/entry/syscalls/syscall_64.tbl"
[[ -f "$T" && -f "$K/include/linux/syscalls.h" ]] || { echo "Expected x86_64 Linux source" >&2; exit 1; }
[[ ! -e "$K/kernel/vtkm_syscall.c" ]] || { echo "Already patched; use a clean checkout" >&2; exit 1; }
cp "$(dirname "$0")/vtkm_syscall.c" "$K/kernel/vtkm_syscall.c"
cp "$(dirname "$0")/vtkm_provider.h" "$K/include/linux/vtkm_provider.h"
cp "$(dirname "$0")/../include/vtkm_abi.h" "$K/include/linux/vtkm_abi.h"
P=$(cd "$(dirname "$0")/.." && pwd)
python3 - "$K" "$P" <<'PY2'
from pathlib import Path
import sys
k=Path(sys.argv[1]); tbl=k/'arch/x86/entry/syscalls/syscall_64.tbl'; s=tbl.read_text()
used={int(x.split()[0]) for x in s.splitlines() if x.strip() and x.split()[0].isdigit()}
n=548
while n in used: n+=1
with tbl.open('a') as f: f.write(f'\n{n}\tcommon\tvtkm_get_task_info\tsys_vtkm_get_task_info\n')
(k/'kernel/vtkm_syscall_number').write_text(str(n)+'\n')
abi=Path(sys.argv[2])/'include/vtkm_abi.h'
text=abi.read_text(); abi.write_text(text.replace('#define __NR_vtkm_get_task_info 548', f'#define __NR_vtkm_get_task_info {n}'))
header=k/'include/linux/vtkm_abi.h'; header.write_text(abi.read_text())
p=k/'include/linux/syscalls.h'; s=p.read_text(); pos=s.find('asmlinkage long sys_')
if pos<0: raise SystemExit('syscall declaration anchor missing')
s=s[:pos]+'struct vtkm_task_info;\nasmlinkage long sys_vtkm_get_task_info(pid_t, struct vtkm_task_info __user *);\n'+s[pos:]; p.write_text(s)
p=k/'kernel/Makefile'; p.write_text(p.read_text()+'\nobj-y += vtkm_syscall.o\n')
print('Added syscall number',n)
PY2
