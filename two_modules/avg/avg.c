#include<linux/init.h>
#include<linux/module.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Sefin");

extern int add2(int,int);

static int __init avg_init(void)
{
	int avg;
	avg=add2(10,20)/2;
	printk("average value of 10,20=%d ",avg);
	return 0;
}

static void __exit avg_exit(void)
{
}

module_init(avg_init);
module_exit(avg_exit);
