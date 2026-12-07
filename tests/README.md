Build EFAULT check from package root after the patched kernel and module are active:

```sh
gcc -Wall -Wextra -Iinclude -o tests/efault tests/efault.c
./tests/efault
```

Expected: `PASS: EFAULT`. This has not been run in the current macOS environment.
