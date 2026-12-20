obj-m := chardriver.o

KERN_SRC := /lib/modules/$(shell uname -r)/build

all:
	make -C $(KERN_SRC) M=$(PWD) modules
	gcc app.c -o app

clean:
	make -C $(KERN_SRC) M=$(PWD) clean
	rm -f app
