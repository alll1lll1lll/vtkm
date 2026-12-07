all:
	$(MAKE) -C userspace
clean:
	$(MAKE) -C userspace clean
.PHONY: all clean
