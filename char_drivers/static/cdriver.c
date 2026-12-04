
/*Build simple Character Diver in which device is the memory block and using static major number assignment*/

#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/module.h>
#include <linux/vmalloc.h>

#include <linux/fs.h>
#include <linux/major.h>
#include <linux/cdev.h>

#include <asm/uaccess.h>
MODULE_LICENSE("GPL");

#define KERNEL_BUF_SIZE  (100)

/*Prototypes for Functions*/
static int driver_open(struct inode *inode, struct file *file);
static int driver_close(struct inode *inode, struct file *file);
static ssize_t driver_read(struct file *file, char __user *buf,
				size_t count, loff_t *ppos);
static ssize_t driver_write(struct file *file, const char __user *buf,
				size_t count, loff_t *ppos);

dev_t dev_num;

char Kbuff[KERNEL_BUF_SIZE];

/*File operations structure*/
struct file_operations fops=
{
	.open=driver_open,
	.read=driver_read,
	.write=driver_write,
	.release=driver_close,
};

struct cdev *mycdev;


/* Driver initialisation function */
static int __init cdriver_init(void)
{
	int res;

	printk("Char driver init function\n");

	/*Obtaining device number*/
	dev_num=MKDEV(255,0);
	printk("Char device major number= %d and minor number= %d \n",MAJOR(dev_num),MINOR(dev_num));
	
	/*Registration of device*/
	res=register_chrdev_region(dev_num,1,"Char_driver");
	if(res<0)
		printk(KERN_ERR"Registration failed\n");

	else
	{
		/*Registration with kernel*/
		mycdev=cdev_alloc();
		mycdev->ops=&fops;
	
		/*Attach the device to the kernel*/
		res=cdev_add(mycdev,dev_num,1);
		if(res<0)
			printk(KERN_ERR"Attaching Failed");
	}
	
	return 0;		
}

static void __exit cdriver_exit(void)
{
	printk("Char driver exit function\n");
	
	/*Unregistering the device*/
	unregister_chrdev_region(dev_num,1);
	
	/*Detach the device*/	
	cdev_del(mycdev);	
}

int driver_open(struct inode *inode,struct file *filp)
{
	printk("Char driver open function\n");
	return 0;
}

static ssize_t driver_read(struct file *file, char __user *buf,
				size_t count, loff_t *ppos)
{
	size_t bytes = count;
	loff_t fpos = *ppos;
	int res;

	if (fpos >= KERNEL_BUF_SIZE)
		return 0;
	
	if (fpos+bytes >= KERNEL_BUF_SIZE)
		bytes = KERNEL_BUF_SIZE-fpos;
	
	/*Send the data to user space*/
	res=copy_to_user((void __user *)buf, (char *)Kbuff,bytes);
	
	if(res < 0) {
		printk("Error while copying the data\n");
		return -EFAULT;
	}
	
	if(res==0)
	{
		printk("Data has been read successfully with count=%d\n",count);
	
	}
	
	*ppos = fpos+bytes;
	return bytes;

}

static ssize_t driver_write(struct file *file, const char __user *buf,
				size_t count, loff_t *ppos)
{

	size_t bytes = count;
	loff_t fpos = *ppos;
	int res;

	if (fpos >= KERNEL_BUF_SIZE)
		return -ENOSPC;

	if (fpos+bytes >= KERNEL_BUF_SIZE)
		bytes = KERNEL_BUF_SIZE-fpos;

	/*Receive data from user space*/
	res = copy_from_user((char *)Kbuff,(const void __user *)buf,bytes);		
	
	if(res < 0) {
		printk("Error while copying the data\n");
		return -EFAULT;
	}
	
	if(res == 0){
	  printk(KERN_ALERT "Data sucessfully copied into kernel space with count = %d\n",count);

	  }
	  
	printk("Data received from user space : %s",Kbuff);
	
	*ppos = fpos+bytes;
	return bytes;

}

int driver_close(struct inode *inode,struct file *filp)
{
	printk("Char driver release function\n");
	return 0;
}


module_init(cdriver_init);
module_exit(cdriver_exit);

















