#include "chardriver_lowlevel.h"

#define SIZE 1024 // Size of each device buffer

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Sefin-Murali");
MODULE_DESCRIPTION("Generic chardriver for multiple devices");

// Data of each device
typedef struct privatedata {
	int nMinor; // Minor number of the device
	char Kbuff[SIZE]; // Every device gets its own buffer
	struct cdev mycdev;

} chardriver_lowlevel_private;

chardriver_lowlevel_private devices[NMINORS]; // Array of devices

int major = MAJORNO; // Static major number
int minor = 0; // Minor numbers start from 0
dev_t deviceno;
struct class *chardriver_lowlevel_class;
struct device *chardriver_lowlevel_device;

// Open operation
int chardriver_lowlevel_open(struct inode *inod, struct file *filp)
{

	// Finding which device is opened
	chardriver_lowlevel_private *dev = container_of(inod->i_cdev,
			chardriver_lowlevel_private, mycdev);
	filp->private_data = dev;

	printk("char driver open() function device node : %d\n", dev->nMinor);

	return 0;
}

// Release operation
int chardriver_lowlevel_release(struct inode *inod, struct file *filp)
{

	chardriver_lowlevel_private *dev = filp->private_data;

	printk("char driver release() function device node : %d\n", dev->nMinor);
	return 0;
}

// Read operation, sending the data to user space
ssize_t chardriver_lowlevel_read(struct file *filp, char __user *Ubuff, size_t count, loff_t *offp)
{

	chardriver_lowlevel_private *dev = filp->private_data;
	unsigned long res;
	size_t len = strnlen(dev->Kbuff, SIZE);
	size_t to_copy;

	printk("In read() function\n");

	// All the data is already read
	if(*offp >= len)
		return 0;

	to_copy = min_t(size_t, count, len - *offp); // Limits the count to the available data

	res = copy_to_user(Ubuff , dev->Kbuff + *offp , to_copy); // Copies the data from kernel to user
	if(res == 0)
	{
		printk("data from kernel buffer to user buffer copied successfully with bytes : %zu\n",
				to_copy);
		*offp += to_copy;
		return to_copy;

	} else {

		printk("copy from kernel to user failed\n");
		return -EFAULT;
	}

}

// Write operation, getting the data from user space
ssize_t chardriver_lowlevel_write(struct file *filp, const char __user *Ubuff,
		size_t count, loff_t *offp)
{

	chardriver_lowlevel_private *dev = filp->private_data;
	unsigned long res;

	printk("In write() function\n");

	if(count > SIZE - 1) // Data is bigger than the buffer
		return -ENOSPC;

	memset(dev->Kbuff,0,sizeof(dev->Kbuff));
	res = copy_from_user(dev->Kbuff , Ubuff , count); // Copies the data from user to kernel
	if(res == 0)
	{
		printk("data from the user space : %s no of bytes : %zu\n",dev->Kbuff, count);
		*offp = 0;
		return count;
	} else {

		printk("copy from user space to kernel failed\n");
		return -EFAULT;
	}
}

// File operations structure, common for all the devices
struct file_operations chardriver_lowlevel_fops= {
	.owner 			= THIS_MODULE,
	.open			= chardriver_lowlevel_open,
	.release		= chardriver_lowlevel_release,
	.read			= chardriver_lowlevel_read,
	.write			= chardriver_lowlevel_write
};

// Removing the first "n" devices, the class and the device numbers
static void chardriver_lowlevel_cleanup(int n)
{
	int i;

	for(i = 0; i < n; i++) {

		device_destroy(chardriver_lowlevel_class , MKDEV(major, minor + i)); // Removes the device file
		cdev_del(&devices[i].mycdev); // Removes the character device
	}

	class_destroy(chardriver_lowlevel_class); // Removes the class
	unregister_chrdev_region(MKDEV(major, minor), NMINORS); // Releases the device numbers
}

// Initialization function
static int __init chardriver_lowlevel_init(void)
{
	int i;
	int res;

	PINFO("In init() function\n");

	deviceno = MKDEV(major, minor); // Combines the static major number and the first minor number
	res = register_chrdev_region(deviceno , NMINORS , DRIVER_NAME); // Registers the device numbers statically
	if(res <0) {

		PERR("register device no failed\n");
		return res;
	}

	chardriver_lowlevel_class = class_create(DRIVER_NAME); // Creates the class
	if(IS_ERR(chardriver_lowlevel_class)) {
		PERR("class creation failed\n");
		res = PTR_ERR(chardriver_lowlevel_class);
		unregister_chrdev_region(MKDEV(major, minor), NMINORS);
		return res;
	}

	// Creating the devices one by one
	for(i = 0; i < NMINORS; i++) {

		deviceno = MKDEV(major, minor + i);

		devices[i].nMinor = minor + i;

		cdev_init(&devices[i].mycdev , &chardriver_lowlevel_fops); // Connects the file operations with the device
		devices[i].mycdev.owner = THIS_MODULE;
		res = cdev_add(&devices[i].mycdev, deviceno,1); // Adds the device to the kernel
		if(res < 0) {
			PERR("cdev add failed\n");
			chardriver_lowlevel_cleanup(i); // Removes the devices created before
			return res;
		}

		chardriver_lowlevel_device = device_create(chardriver_lowlevel_class , // Creates the device file
				NULL , deviceno , NULL ,"MyCharDevice%d",i);
		if(IS_ERR(chardriver_lowlevel_device)) {

			PERR("device creation failed\n");
			res = PTR_ERR(chardriver_lowlevel_device);
			cdev_del(&devices[i].mycdev);
			chardriver_lowlevel_cleanup(i); // Removes the devices created before
			return res;
		}

	}

	return 0;
}

// Exit function
static void __exit chardriver_lowlevel_exit(void)
{
	PINFO("In exit() function\n");

	chardriver_lowlevel_cleanup(NMINORS); // Removes all the devices
}

module_init(chardriver_lowlevel_init)
module_exit(chardriver_lowlevel_exit)
