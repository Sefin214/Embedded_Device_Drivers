#include<linux/init.h> //for __init and __exit
#include<linux/module.h> //for module_init and module_exit

MODULE_LICENSE("GPL"); // license to generate .ko

static int __init first_init(void) // function to execute when kernel module is loaded
{
	printk("I am in init module\n"); // prints in kernel buffer
	return 0;
}

static void __exit first_exit(void) // function to execute when kernel module is unloaded
{
	printk("I am in cleanup module.....\n");
}

module_init(first_init);
module_exit(first_exit);

