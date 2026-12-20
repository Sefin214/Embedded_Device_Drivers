#include<linux/module.h> 
#include<linux/init.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Sefin-Murali");
MODULE_DESCRIPTION("Menu Driven Calc");

static int a = 0;
static int b = 0;

module_param(a,int,0664); // Getting parameters during load time.
module_param(b,int,0664); // Getting parameters during load time.

// Declare mathematical functions defined in another module.
extern int add(int,int);
extern int sub(int,int);
extern int mul(int,int);
extern int div(int,int);
extern int avg(int,int);

static int __init module2_init(void){
	printk(KERN_INFO "Sum:  %d\n", add(a,b));
	printk(KERN_INFO "Difference: %d\n", sub(a,b));
	printk(KERN_INFO "Product: %d\n", mul(a,b));
	printk(KERN_INFO "Division: %d\n", div(a,b));
	printk(KERN_INFO "Average: %d\n", avg(a,b));
	return 0;
}

static void __exit module2_exit(void){
	printk("KERN_INFO I am exiting. Bye!!!!!!!\n");
}
	
module_init(module2_init);
module_exit(module2_exit);	
