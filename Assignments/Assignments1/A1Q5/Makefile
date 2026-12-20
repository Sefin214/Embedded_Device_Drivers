obj-m := calculator.o
obj-m += operations.o
KERNSRC := /lib/modules/$(shell uname -r)/build
MODNAME := calculator

PWD := $(shell pwd)


modules:
	make -C $(KERNSRC) M=$(PWD) modules

install:modules
	make -C $(KERNSRC) M=$(PWD) modules_install
	depmod -a

load:
	modprobe $(MODNAME)
unload:
	modprobe -r $(MODNAME)

clean:
	make -C $(KERNSRC) M=$(PWD) clean




	
