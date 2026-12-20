obj-m := operations.o

KERNDIR:= /lib/modules/$(shell uname -r)/build/
PWD:=	$(shell pwd)

default	:
	make -C $(KERNDIR) M=$(PWD) modules 
clean	:
	make -C $(KERNDIR) M=$(PWD) clean

