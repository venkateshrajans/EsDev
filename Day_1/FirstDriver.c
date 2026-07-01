#include <linux/module.h>
#include <linux/kernel.h>

static int __init Hello_init(void)
{
	printk(KERN_INFO "Hello Kernel\n");
	return 0;
}

static void __exit hello_exit(void)
{
	printk(KERN_INFO "Bye Kernel\n");
}

module_init(Hello_init);
module_exit(hello_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Venkatesh");
MODULE_DESCRIPTION("First Driver Code");
