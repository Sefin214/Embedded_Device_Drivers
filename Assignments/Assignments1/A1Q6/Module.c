#include<linux/init.h>
#include<linux/module.h>
#include<linux/kernel.h>
#include<linux/sched.h> // Provides process-related information.

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Sefin-Murali");
MODULE_DESCRIPTION("process-info");

static int __init mod_entry(void)
{
        // Displaying the process related info from the "current" structure
	printk(KERN_INFO "Process ID: %d\n", current->pid); // Gets the process ID
	printk(KERN_INFO "Thread group ID: %d\n", current->tgid); // Gets the thread ID
	printk(KERN_INFO "Process name: %s\n", current->comm); // Gets the process name
	printk(KERN_INFO "Process state: %u\n", current->__state); // Gets the process state
	return 0;
}

static void __exit mod_exit(void)
{
	printk("I am exiting the Module");
}

module_init(mod_entry);
module_exit(mod_exit);
