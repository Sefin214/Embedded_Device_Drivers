#include<linux/module.h> 
#include<linux/init.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Sefin-Murali");
MODULE_DESCRIPTION("Add,Sub,Mul,Div,Avg");

static int a = 0;
static int b = 0;

module_param(a,int,0444);
module_param(b,int,0444);

int add(int a, int b);
int sub(int a, int b);
int mul(int a, int b);
int div(int a, int b);
int avg(int a, int b);
int add(int a, int b){
	return a+b;
}
int sub(int a, int b){
	return a-b;
}
int mul(int a, int b){
	return a*b;
}
int div(int a, int b){
	if(b==0)return -1;
	return a/b;
}
int avg(int a, int b){
	return (a+b)/2;
}

static int __init module2_init(void){
	return 0;
}

static void __exit module2_exit(void){
	printk("KERN_INFO I am exiting. Bye!!!!!!!\n");
}

EXPORT_SYMBOL(add);
EXPORT_SYMBOL(sub);
EXPORT_SYMBOL(mul);
EXPORT_SYMBOL(div);
EXPORT_SYMBOL(avg);
	
module_init(module2_init);
module_exit(module2_exit);	
