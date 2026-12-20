#include<linux/init.h> // for __init and __exit
#include<linux/module.h> // for module_init and module_exit
#include<linux/types.h> // for dev_t
#include<linux/kdev_t.h> // for MAJOR, MINOR and MKDEV
#include<linux/fs.h> // for file_operations and alloc_chrdev_region
#include<linux/cdev.h> // for cdev functions
#include<linux/uaccess.h> // for copy_to_user and copy_from_user
 
MODULE_LICENSE("GPL"); // license to generate .ko
MODULE_AUTHOR("Murali - Sefin"); // authors of the module
MODULE_DESCRIPTION("Static device number allocated character driver"); // shows in modinfo
 
#define MAX_DEVICES 5 // maximum devices supported
#define BUFFER_SIZE 100 // size of buffer of each device
 
#define STATIC_MAJOR 255 // static major number
 
int num_devices = 5; // number of devices, can be changed while loading
 
module_param(num_devices, int, 0444); // makes num_devices a command line argument
MODULE_PARM_DESC(num_devices, "Number of devices");
 
dev_t deviceno; // stores the major and minor number of first device
 
struct cdev *desd_cdev[MAX_DEVICES]; // character device pointer of each device
 
struct my_device // separate data for each device
{
	char kbuff[BUFFER_SIZE]; // buffer of the device
	int size; // number of bytes stored in the buffer
	int opened; // 1 if the device is already opened
};
 
struct my_device device[MAX_DEVICES]; // array of devices
 
int desd_open(struct inode *, struct file *);
int desd_release(struct inode *, struct file *);
ssize_t desd_read(struct file *, char __user *, size_t, loff_t *);
ssize_t desd_write(struct file *, const char __user *, size_t, loff_t *);
 
struct file_operations fops = // connects the system calls with our functions
{
	.owner = THIS_MODULE,
	.open = desd_open,
	.read = desd_read,
	.write = desd_write,
	.release = desd_release,
};
 
static void first_driver_cleanup(int n) // removes the first n devices and releases the device numbers
{
	int i;
 
	for (i = 0; i < n; i++)
	{
		cdev_del(desd_cdev[i]);
	}
 
	unregister_chrdev_region(deviceno, num_devices); // releases the device numbers
}
 
static int __init first_driver_init(void) // function to execute when kernel module is loaded
{
	int result;
	int i;
 
	printk(KERN_INFO "Static driver initialization\n"); // prints in kernel buffer
 
	if (num_devices < 1 || num_devices > MAX_DEVICES) // checks the number of devices
		return -EINVAL;
 
	deviceno = MKDEV(STATIC_MAJOR, 0); // static major number with minor number 0
 
	result = register_chrdev_region(deviceno, num_devices, "static_driver"); // registers the device numbers statically
	if (result < 0)
	{
		printk(KERN_ERR "Device number registration failed\n");
		return result;
	}
 
	printk(KERN_INFO "Major = %d Minor = %d\n", MAJOR(deviceno), MINOR(deviceno));
 
	for (i = 0; i < num_devices; i++) // sets up the devices one by one
	{
		device[i].size = 0; // buffer is empty
		device[i].opened = 0; // device is not opened
 
		desd_cdev[i] = cdev_alloc(); // allocates the cdev structure
		if (desd_cdev[i] == NULL)
		{
			first_driver_cleanup(i); // removes the devices which were added before
			return -ENOMEM;
		}
 
		desd_cdev[i]->ops = &fops; // connects the file operations
 
		result = cdev_add(desd_cdev[i], MKDEV(STATIC_MAJOR, i), 1); // adds the device with its own minor number
		if (result < 0)
		{
			cdev_del(desd_cdev[i]);
			desd_cdev[i] = NULL;
			first_driver_cleanup(i); // removes the devices which were added before
			return result;
		}
 
		printk(KERN_INFO "Device %d registered\n", i);
	}
 
	printk(KERN_INFO "Static driver registered successfully\n");
	return 0;
}
 
static void __exit first_driver_exit(void) // function to execute when kernel module is unloaded
{
	printk(KERN_INFO "Static driver cleanup\n");
 
	first_driver_cleanup(num_devices); // removes all the devices
 
	printk(KERN_INFO "Static driver removed successfully\n");
}
 
int desd_open(struct inode *inode, struct file *filp) // called when open() is used on the device file
{
	int minor;
 
	minor = iminor(inode); // gets the minor number
 
	printk(KERN_INFO "Open function called for minor %d\n", minor);
 
	if (minor >= num_devices) // minor number is not valid
		return -ENODEV;
 
	if (device[minor].opened == 1) // device is already opened by someone
	{
		printk(KERN_ERR "Device is busy\n");
		return -EBUSY;
	}
 
	device[minor].opened = 1; // marks the device as opened
 
	filp->private_data = &device[minor]; // saves this device so read and write can use it
 
	printk(KERN_INFO "Device %d opened successfully\n", minor);
 
	return 0;
}
 
int desd_release(struct inode *inode, struct file *filp) // called when close() is used on the device file
{
	struct my_device *dev;
 
	dev = filp->private_data; // gets the device which was opened
 
	dev->opened = 0; // device can be opened again
 
	printk(KERN_INFO "Device closed successfully\n");
 
	return 0;
}
 
ssize_t desd_read(struct file *filp, char __user *Ubuff, size_t count, loff_t *f_pos) // called when read() is used on the device file
{
	int result;
	struct my_device *dev;
 
	dev = filp->private_data; // gets the device which was opened
 
	if (dev->size == 0) // nothing to read, returns without waiting
	{
		printk(KERN_INFO "No data available\n");
		return -EAGAIN;
	}
 
	if (count > dev->size) // cannot read more than what is stored
		count = dev->size;
 
	result = copy_to_user(Ubuff, dev->kbuff, count); // copies the data from kernel to user
	if (result == 0)
	{
		printk(KERN_INFO "Data successfully copied to user\n");
 
		dev->size = 0; // buffer is empty after reading
 
		return count;
	}
	else
	{
		printk(KERN_ERR "Error in read function\n");
		return -EFAULT;
	}
}
 
ssize_t desd_write(struct file *filp, const char __user *Ubuff, size_t count, loff_t *f_pos) // called when write() is used on the device file
{
	int result;
	struct my_device *dev;
 
	dev = filp->private_data; // gets the device which was opened
 
	if (count > BUFFER_SIZE) // cannot write more than the buffer size
		count = BUFFER_SIZE;
 
	result = copy_from_user(dev->kbuff, Ubuff, count); // copies the data from user to kernel
	if (result == 0)
	{
		dev->size = count; // saves the number of bytes written
 
		printk(KERN_INFO "Data successfully received from user\n");
 
		return count;
	}
	else
	{
		printk(KERN_ERR "Error in write function\n");
		return -EFAULT;
	}
}
 
module_init(first_driver_init);
module_exit(first_driver_exit);
 
