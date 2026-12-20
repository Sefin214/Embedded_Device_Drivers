//headers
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

dev_t deviceno;                 // Stores major and minor number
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

// Start of init module
static int __init chardriver_init(void)
{
    int result;

    // Assign static major number 255 and minor number 0
    deviceno = MKDEV(255, 0);

    printk(KERN_INFO "I am char driver init function\n");

    // Register the device number statically
    result = register_chrdev_region(deviceno, 1, "mydevice");

    if (result < 0)
    {
        printk(KERN_ERR "Device number registration failed\n");
        return result;
    }

    printk(KERN_INFO "Major = %d Minor = %d\n",
           MAJOR(deviceno), MINOR(deviceno));


    // Allocate character device structure
    desd_cdev = cdev_alloc();

    if (desd_cdev == NULL)
    {
        unregister_chrdev_region(deviceno, 1);
        return -ENOMEM;
    }

    // Connect file operations with character device
    desd_cdev->ops = &fops;

    // Add character device to the system
    result = cdev_add(desd_cdev, deviceno, 1);

    if (result < 0)
    {
        printk(KERN_ERR "Cdev add failed\n");
        unregister_chrdev_region(deviceno, 1);
        return result;
    }

    printk(KERN_INFO "Character driver registered successfully\n");

    return 0;
}


// Exit module
static void __exit chardriver_exit(void)
{
    // Remove character device
    cdev_del(desd_cdev);

    // Unregister device number
    unregister_chrdev_region(deviceno, 1);

    printk(KERN_INFO "Bye bye character driver\n");
}


// Open function
int desd_open(struct inode *inode, struct file *filp)
{
    printk(KERN_INFO "I am in open function\n");

    return 0;
}


// Release function
int desd_release(struct inode *inode, struct file *filp)
{
    printk(KERN_INFO "I am in release function\n");

    return 0;
}


// Read function
ssize_t desd_read(struct file *filp,
                  char __user *Ubuff,
                  size_t count,
                  loff_t *f_pos)
{
    int result;

    // Copy data from kernel buffer to user buffer
    if (count > sizeof(kbuff))
        count = sizeof(kbuff);

    result = copy_to_user(Ubuff, kbuff, count);

    if (result == 0)
    {
        printk(KERN_INFO "Data successfully copied to user\n");
        return count;
    }
    else
    {
        printk(KERN_ERR "Error in read function\n");
        return -EFAULT;
    }
}


// Write function
ssize_t desd_write(struct file *filp,
                   const char __user *Ubuff,
                   size_t count,
                   loff_t *f_pos)
{
    int result;

    // Check buffer size
    if (count > sizeof(kbuff))
        count = sizeof(kbuff);

    // Copy data from user buffer to kernel buffer
    result = copy_from_user(kbuff, Ubuff, count);

    if (result == 0)
    {
        printk(KERN_INFO "Data successfully received from user\n");

        return count;
    }
    else
    {
        printk(KERN_ERR "Error in write function\n");
        return -EFAULT;
    }
}


module_init(chardriver_init);
module_exit(chardriver_exit);

