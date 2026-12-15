#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/uaccess.h>
#include <linux/string.h>

#define DRIVER_NAME "static_cdev"
#define BUFFER_SIZE 1024

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Sefin");
MODULE_DESCRIPTION("Simple Static Character Driver");

/* Statically allocated kernel buffer */
static char Kbuff[BUFFER_SIZE];

/* Device number */
static dev_t devno;

/* Character device structure */
static struct cdev my_cdev;

/* Class and device pointers */
static struct class *my_class;
static struct device *my_device;

/* Open function */
static int my_open(struct inode *inode, struct file *filp)
{
    printk(KERN_INFO "Device opened\n");
    return 0;
}

/* Release function */
static int my_release(struct inode *inode, struct file *filp)
{
    printk(KERN_INFO "Device closed\n");
    return 0;
}

/* Read function */
static ssize_t my_read(struct file *filp,
                       char __user *ubuff,
                       size_t count,
                       loff_t *offp)
{
    size_t len;
    size_t bytes;

    if (*offp >= BUFFER_SIZE)
        return 0;

    len = strnlen(Kbuff, BUFFER_SIZE);

    if (*offp >= len)
        return 0;

    bytes = min(count, len - (size_t)*offp);

    if (copy_to_user(ubuff, Kbuff + *offp, bytes))
        return -EFAULT;

    *offp += bytes;

    pr_info("Read %zu bytes\n", bytes);

    return bytes;
}

/* Write function */
static ssize_t my_write(struct file *filp,
                        const char __user *ubuff,
                        size_t count,
                        loff_t *offp)
{
    size_t bytes;

    if (*offp >= BUFFER_SIZE)
        return -ENOSPC;

    bytes = min(count, (size_t)BUFFER_SIZE - (size_t)*offp);

    if (copy_from_user(Kbuff + *offp, ubuff, bytes))
        return -EFAULT;

    *offp += bytes;

    pr_info("Written %zu bytes\n", bytes);

    return bytes;
}

/* File operations */
static const struct file_operations fops = {
    .owner   = THIS_MODULE,
    .open    = my_open,
    .release = my_release,
    .read    = my_read,
    .write   = my_write,
};

/* Module initialization */
static int __init my_driver_init(void)
{
    int ret;

    pr_info("Initializing static character driver\n");

    /* Allocate major and minor numbers */
    ret = alloc_chrdev_region(&devno, 0, 1, DRIVER_NAME);

    if (ret < 0) {
        pr_err("Device number allocation failed\n");
        return ret;
    }

    /* Initialize character device */
    cdev_init(&my_cdev, &fops);

    my_cdev.owner = THIS_MODULE;

    /* Add character device to kernel */
    ret = cdev_add(&my_cdev, devno, 1);

    if (ret < 0) {
        pr_err("cdev_add failed\n");
        goto err_unregister;
    }

    /* Create device class */
    my_class = class_create(DRIVER_NAME);

    if (IS_ERR(my_class)) {
        ret = PTR_ERR(my_class);
        pr_err("Class creation failed\n");
        goto err_cdev;
    }

    /* Create device node */
    my_device = device_create(my_class, NULL, devno,
                              NULL, DRIVER_NAME);

    if (IS_ERR(my_device)) {
        ret = PTR_ERR(my_device);
        pr_err("Device creation failed\n");
        goto err_class;
    }

    pr_info("Driver loaded: /dev/%s\n", DRIVER_NAME);
    pr_info("Major: %d Minor: %d\n",
            MAJOR(devno), MINOR(devno));

    return 0;

err_class:
    class_destroy(my_class);

err_cdev:
    cdev_del(&my_cdev);

err_unregister:
    unregister_chrdev_region(devno, 1);

    return ret;
}

/* Module cleanup */
static void __exit my_driver_exit(void)
{
    device_destroy(my_class, devno);

    class_destroy(my_class);

    cdev_del(&my_cdev);

    unregister_chrdev_region(devno, 1);

    pr_info("Static character driver unloaded\n");
}

module_init(my_driver_init);
module_exit(my_driver_exit);

