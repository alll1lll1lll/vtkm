CC ?= gcc
CFLAGS ?= -O2 -Wall -Wextra -Werror
all: vtkm
vtkm: vtkm.c ../include/vtkm_abi.h
	$(CC) $(CFLAGS) -o $@ vtkm.c
clean:
	rm -f vtkm
.PHONY: all clean
