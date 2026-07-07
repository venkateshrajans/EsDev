#include <linux/init.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/uaccess.h>
#include <linux/device.h>
#include <linux/string.h>

#define DEVICE_NAME "mychardev"
#define CLASS_NAME "mycharclass"

/* Device number */
dev_t dev_num;

/* Character Device Structure */
struct cdev my_cdev;

/* Device Class */
struct class *my_class;

/* Device object */
struct device *my_device;

/* Kernel Buffer */
char kernel_buffer[100] = "Hello form kernel Driver\n";

/*--------------------------------------------------------------*/
static int my_open(struct inode *inode, struct file *file);
static ssize_t my_read(struct file *file, char __user *buf, size_t len, loff_t	*offset);
static ssize_t my_write(struct file *file, const char __user *bug, size_t len, loff_t *offset);
static int my_release(struct inode *inode, struct file *file);

static const struct file_operations fops = 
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
	int bytes;
	bytes = min(len, strlen(kernel_buffer));

	if(*offset >= bytes)
	{
		return 0;
	}

	if(copy_to_user(buf, kernel_buffer, bytes))
	{
		return -EFAULT;
	}

	*offset += bytes;

	printk(KERN_INFO "Data sent to user\n");

	return bytes;
}

static ssize_t my_write(struct file *file, const char __user *buf, size_t len, loff_t *offset)
{	
	if(len > sizeof(kernel_buffer) - 1)
	{
		len = sizeof(kernel_buffer) - 1;
	}

	if(copy_from_user(kernel_buffer, buf, len))
	{
		return -EFAULT;
	}

	kernel_buffer[len] = '\0';

	printk(KERN_INFO "Recieved from User: %s\n", kernel_buffer);

	return len;
}

static int my_release(struct inode *inode, struct file *file)
{
	printk(KERN_INFO "Deivce closed\n");
	return 0;
}

static int __init FullCharacterDriver_init(void) 
{
	int ret;

	printk(KERN_INFO "Loading Driver...\n");

	/* step 1: Allocate Major & Minor Number */
	ret = alloc_chrdev_region(&dev_num, 0, 1, DEVICE_NAME);
	if(ret < 0)
	{
		printk(KERN_ERR "Failed to allocate device number\n");
		return ret;
	}	

	printk(KERN_INFO "MAJOR = %d MINOR = %d\n", MAJOR(dev_num), MINOR(dev_num));

	/* step 2 : Initialize cdev */
	cdev_init(&my_cdev, &fops);

	/* step 3 : Add cdev to kernel */
	ret = cdev_add(&my_cdev, dev_num, 1);
	if(ret)
	{
		unregister_chrdev_region(dev_num, 1);
		printk(KERN_ERR "Unable to add cdev\n");
		return ret;
	}

	/* step 4 : Create Device Class */
	my_class = class_create(CLASS_NAME);
	if(IS_ERR(my_class))
	{
		cdev_del(&my_cdev);
		unregister_chrdev_region(dev_num, 1);
		printk(KERN_ERR "Unable to create class\n");
		return PTR_ERR(my_class);
	}

	/* step 5 : Create Device Node */
	my_device = device_create(my_class, NULL, dev_num, NULL, DEVICE_NAME);
	if(IS_ERR(my_device))
	{
		class_destroy(my_class);
		cdev_del(&my_cdev);
		unregister_chrdev_region(dev_num, 1);
		printk(KERN_ERR "Unable to create device\n");
		return PTR_ERR(my_device);
	}

	printk(KERN_INFO "Driver Loaded Successfully\n");
	
	return 0;
}

static void __exit FullCharacterDriver_exit(void)
{
	device_destroy(my_class, dev_num);

	class_destroy(my_class);
	
	cdev_del(&my_cdev);
	
	unregister_chrdev_region(dev_num, 1);
	
	printk(KERN_INFO "Bye Kernel\n");
}

module_init(FullCharacterDriver_init);
module_exit(FullCharacterDriver_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Venkatesh");
MODULE_DESCRIPTION("Full Character Driver Code");
MODULE_VERSION("1.0");
