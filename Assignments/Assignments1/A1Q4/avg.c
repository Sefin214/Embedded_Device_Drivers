#include<linux/init.h>
#include<linux/module.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Murali-Sefin");
MODULE_DESCRIPTION("Kernel module for addition");


static int a = 0;
static int b = 0;

module_param(a,int,S_IRUGO);// Getting parameters during load time.
module_param(b,int,S_IRUGO); // S_IRUGO specifies read permission for everyone


extern int add(int,int); // Declare add function from another module. 
static int __init first_init(void) 
{
	int avg = add(a,b)/2; // Calling the add function to perform calculation.
	printk("in avg module\n");
	printk("First Number: %d\n", a);
	printk("Second Number: %d\n", b);
	printk("Avg: %d\n", avg);
	return 0;
}

static void __exit first_exit(void)
{
	printk("I am in removing averge module.....\n");
}

module_init(first_init);
module_exit(first_exit);

