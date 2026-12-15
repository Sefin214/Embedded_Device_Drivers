#include<linux/init.h>
#include<linux/module.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Sefin");

int add2(int a,int b);


int add2(int a,int b)
{
	printk("In add function");
	return a+b;
}


static int __init add_init(void)
{
	printk("Init function\n");
	return 0;
}

static void __exit add_exit(void)
{
	printk("Exit function\n");
}

module_init(add_init);
module_exit(add_exit);

EXPORT_SYMBOL(add2);

