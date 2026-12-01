#include<linux/init.h>
#include<linux/module.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Murali-Sefin");
MODULE_DESCRIPTION("Kernel module for addition");

int add(int a, int b);
int add(int a, int b)
{
	return a+b;
}
static int __init add_init(void) 
{
	return 0;
}

static void __exit add_exit(void)
{
	printk("I am removing Addition module.....\n");
}

module_init(add_init);
module_exit(add_exit);

EXPORT_SYMBOL(add);
