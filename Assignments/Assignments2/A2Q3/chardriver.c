#include <linux/init.h> // Provides __init and __exit
#include <linux/module.h> // Provides module related macros
#include <linux/types.h> // Provides dev_t type
#include <linux/kdev_t.h> // Provides MAJOR and MINOR macros
#include <linux/fs.h> // Provides file operations structure
#include <linux/cdev.h> // Provides character device functions
#include <linux/uaccess.h> // Provides copy_to_user and copy_from_user

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Murali -Sefin");
MODULE_DESCRIPTION("Chardriver: receives 'a' or 'A', sends back 'b' or 'B'");

static dev_t deviceno; // Stores the major and minor numbers
static struct cdev *desd_cdev; // Character device structure
static char kbuff[1]; // Kernel buffer to store the reply

// Open operation
static int desd_open(struct inode *inode, struct file *filp)
{
    printk(KERN_INFO "I am in open function\n");
    return 0;
}

// Release operation
static int desd_release(struct inode *inode, struct file *filp)
{
    printk(KERN_INFO "I am in release function\n");
    return 0;
}

// Read operation, sending the reply to user space
static ssize_t desd_read(struct file *filp, char __user *Ubuff,
                         size_t count, loff_t *f_pos)
{
    if (count < 1)
        return -EINVAL;

    if (copy_to_user(Ubuff, kbuff, 1) != 0) // Copies the data from kernel to user
    {
        printk(KERN_ERR "Error in read function\n");
        return -EFAULT;
    }

    printk(KERN_INFO "Sent to user space : %c\n", kbuff[0]);
    return 1; // Returns the number of bytes copied
}

// Write operation, getting the character from user space
static ssize_t desd_write(struct file *filp, const char __user *Ubuff,
                          size_t count, loff_t *f_pos)
{
    char input;

    if (count != 1)
        return -EINVAL;

    if (copy_from_user(&input, Ubuff, 1) != 0) // Copies the data from user to kernel
    {
        printk(KERN_ERR "Error in write function\n");
        return -EFAULT;
    }

    // Checking the character and storing the reply
    if (input == 'a')
        kbuff[0] = 'b';
    else if (input == 'A')
        kbuff[0] = 'B';
    else
    {
        printk(KERN_INFO "Invalid character received\n");
        return -EINVAL;
    }

    printk(KERN_INFO "Received from user space : %c\n", input);
    return 1; // Returns the number of bytes accepted
}

// File operations structure
static struct file_operations fops =
{
    .owner   = THIS_MODULE,
    .open    = desd_open,
    .read    = desd_read,
    .write   = desd_write,
    .release = desd_release,
};

// Initialization function
static int __init chardriver_init(void)
{
    int result;

    result = alloc_chrdev_region(&deviceno, 0, 1, "desd"); // Allocates the device number dynamically
    if (result < 0)
    {
        printk(KERN_ALERT "Device number allocation failed\n");
        return result;
    }

    printk(KERN_INFO "Major number = %d\n", MAJOR(deviceno)); // Gets the major number
    printk(KERN_INFO "Minor number = %d\n", MINOR(deviceno)); // Gets the minor number

    desd_cdev = cdev_alloc(); // Allocates the character device structure
    if (desd_cdev == NULL)
    {
        printk(KERN_ALERT "Cdev allocation failed\n");
        unregister_chrdev_region(deviceno, 1);
        return -ENOMEM;
    }

    desd_cdev->ops = &fops; // Connects the file operations with the device
    desd_cdev->owner = THIS_MODULE;

    result = cdev_add(desd_cdev, deviceno, 1); // Adds the character device to the kernel
    if (result < 0)
    {
        printk(KERN_ALERT "Cdev add failed\n");
        cdev_del(desd_cdev);
        unregister_chrdev_region(deviceno, 1);
        return result;
    }

    printk(KERN_INFO "Character driver registered successfully\n");
    return 0;
}

// Exit function
static void __exit chardriver_exit(void)
{
    cdev_del(desd_cdev); // Removes the character device
    unregister_chrdev_region(deviceno, 1); // Releases the device number
    printk(KERN_INFO "Character driver removed successfully\n");
}

module_init(chardriver_init);
module_exit(chardriver_exit);
