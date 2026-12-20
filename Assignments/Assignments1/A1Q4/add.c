#include<linux/init.h> 
#include<linux/module.h>

MODULE_LICENSE("GPL"); // license to generate .ko
MODULE_AUTHOR("Murali-Sefin"); // Author info for the module
MODULE_DESCRIPTION("Kernel module for addition");

int add(int a, int b); //Function declaration
int add(int a, int b) // Function definition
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

EXPORT_SYMBOL(add); // Exports the add function to make it available for other modules
