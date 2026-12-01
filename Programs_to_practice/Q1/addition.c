#include<linux/init.h>
#include<linux/module.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Murali-Sefin");
MODULE_DESCRIPTION("Kernel module for addition");

static int a = 0;
static int b = 0;

module_param(a,int,S_IRUGO);
module_param(b,int,S_IRUGO);

static int __init addition_entry(void) 
{
	int sum = a + b;

	printk("First Number: %d\n", a);
	printk("Second Number: %d\n", b);
	printk("Sum: %d\n", sum);
	return 0;
}

static void __exit addition_exit(void)
{
	printk("I am in removing Addition module.....\n");
}

module_init(addition_entry);
module_exit(addition_exit);

