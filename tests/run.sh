#!/usr/bin/env bash
set -uo pipefail
cd "$(dirname "$0")/../userspace"; make || exit 1
./vtkm "$$"; a=$?
./vtkm 2147483000; b=$?
./vtkm abc; c=$?
echo "Expected: valid=0, nonexistent nonzero, malformed=2; got $a $b $c"
[[ $a == 0 && $b != 0 && $c == 2 ]]
