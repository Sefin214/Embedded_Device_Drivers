#include <linux/init.h>
#include <linux/module.h>
#include <linux/types.h>
#include <linux/kdev_t.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/uaccess.h>

MODULE_LICENSE("GPL"); // License for the module
MODULE_AUTHOR("Murali -Sefin"); // Module authors
MODULE_DESCRIPTION("Static device number allocated chardriver"); // Module description

dev_t deviceno;                 // Stores major and minor numbers
struct cdev *desd_cdev;         // Character device structure
char kbuff[100];                // Kernel buffer to store data


// Function declarations
int desd_open(struct inode *, struct file *);
int desd_release(struct inode *, struct file *);
ssize_t desd_read(struct file *, char __user *, size_t, loff_t *);
ssize_t desd_write(struct file *, const char __user *, size_t, loff_t *);

// File operations structure
struct file_operations fops =
{
    .owner = THIS_MODULE,
    .open = desd_open,
    .read = desd_read,
    .write = desd_write,
    .release = desd_release,
};


// Initialization function
static int __init chardriver_init(void)
{
    int result;

    // Dynamically allocate major and minor numbers
    // Minor number = 0
    // Number of devices = 1

    result = alloc_chrdev_region(&deviceno, 0, 1, "desd"); //dynamic allocation syntax

    if (result < 0)
    {
        printk(KERN_ALERT "Device number allocation failed\n");
        return result;
    }

    // Display dynamically allocated major and minor numbers
    printk(KERN_INFO "Major number = %d\n", MAJOR(deviceno));
    printk(KERN_INFO "Minor number = %d\n", MINOR(deviceno));


    // Allocate character device structure
    desd_cdev = cdev_alloc();

    if (desd_cdev == NULL)
    {
        printk(KERN_ALERT "Cdev allocation failed\n");

        unregister_chrdev_region(deviceno, 1);

        return -ENOMEM;
    }

    // Connect file operations with character device
    desd_cdev->ops = &fops;


    // Add character device to the kernel
    result = cdev_add(desd_cdev, deviceno, 1);

    if (result < 0)
    {
        printk(KERN_ALERT "Cdev add failed\n");
        kobject_put(&desd_cdev->kobj);
        unregister_chrdev_region(deviceno, 1);
        return result;
    }

    printk(KERN_INFO "Character driver registered successfully\n");

    return 0;
}


// Exit function
static void __exit chardriver_exit(void)
{
    // Remove character device from kernel
    cdev_del(desd_cdev);
    // Release dynamically allocated device numbers
    unregister_chrdev_region(deviceno, 1);
    printk(KERN_INFO "Character driver removed successfully\n");
}


// Open operation
int desd_open(struct inode *inode, struct file *filp)
{
    printk(KERN_INFO "I am in open function\n");
    return 0;
}


// Release operation
int desd_release(struct inode *inode, struct file *filp)
{
    printk(KERN_INFO "I am in release function\n");
    return 0;
}


// Read operation
ssize_t desd_read(struct file *filp,
                  char __user *Ubuff,
                  size_t count,
                  loff_t *f_pos)
{
    int result;

    // Do not read more than kernel buffer size
    if (count > sizeof(kbuff))
        count = sizeof(kbuff);

    // Copy data from kernel space to user space
    result = copy_to_user(Ubuff, kbuff, count);

    if (result == 0)
    {
        printk(KERN_INFO "Data successfully copied to user space\n");

        return count;
    }
    else
    {
        printk(KERN_ERR "Error in read function\n");

        return -EFAULT;
    }
}


// Write operation
ssize_t desd_write(struct file *filp,
                   const char __user *Ubuff,
                   size_t count,
                   loff_t *f_pos)
{
    int result;

    // Do not write more than kernel buffer size
    if (count > sizeof(kbuff))
        count = sizeof(kbuff);

    // Copy data from user space to kernel space
    result = copy_from_user(kbuff, Ubuff, count);

    if (result == 0)
    {
        printk(KERN_INFO "Data successfully received from user space\n");

        return count;
    }
    else
    {
        printk(KERN_ERR "Error in write function\n");

        return -EFAULT;
    }
}


// Register initialization and exit functions
module_init(chardriver_init);
module_exit(chardriver_exit);

