#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#define DEVICE_NAME "mychardev"

static int my_open(struct inode *inode, struct file *file);
static ssize_t my_read(struct file *file, char __user *buf, size_t len, loff_t	*offset);
static ssize_t my_write(struct file *file, const char __user *bug, size_t len, loff_t *offset);
static int my_release(struct inode *inode, struct file *file);

struct file_operations fops = 
{
	.owner	= THIS_MODULE,
	.open	= my_open,
	.read	= my_read,
	.write	= my_write,
	.release= my_release,
};

static int my_open(struct inode *inode, struct file *file)
{
	printk(KERN_INFO "Device opened\n");
	return 0;
}

static ssize_t my_read(struct file *file, char __user *buf, size_t len, loff_t	*offset)
{
	printk(KERN_INFO "Read Called\n");
	return 0;
}

static ssize_t my_write(struct file *file, const char __user *bug, size_t len, loff_t *offset)
{	
	printk(KERN_INFO "Write called\n");
	return len;
}

static int my_release(struct inode *inode, struct file *file)
{
	printk(KERN_INFO "Deivce closed\n");
	return 0;
}

static int __init CharacterDriver_init(void) 
{
	printk(KERN_INFO "Hello Kernel\n");
	
	register_chrdev(262, DEVICE_NAME, &fops);

	return 0;
}

static void __exit CharacterDriver_exit(void)
{
	printk(KERN_INFO "Bye Kernel\n");

	unregister_chrdev(262, DEVICE_NAME);
}

module_init(CharacterDriver_init);
module_exit(CharacterDriver_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Venkatesh");
MODULE_DESCRIPTION("Sample Character Driver Code");
