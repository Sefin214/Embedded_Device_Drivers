#include<linux/init.h>
#include<linux/module.h>

MODULE_LICENSE("GPL");  // license to generate .ko
MODULE_AUTHOR("Murali-Sefin"); // Author info for the module
MODULE_DESCRIPTION("Kernel module for addition"); // Description of module

static int a = 0;
static int b = 0;

module_param(a,int,S_IRUGO); // taking parameters during load time
module_param(b,int,S_IRUGO);

static int __init first_init(void)  // function to execute when kernel module is loaded
{
	int sum = a + b;

	printk("First Number: %d\n", a);
	printk("Second Number: %d\n", b);
	printk("Sum: %d\n", sum);
	return 0;
}

static void __exit first_exit(void) // function to execute when kernel module is unloaded
{
	printk("I am in removing Addition module.....\n");
}

module_init(first_init);
module_exit(first_exit);

