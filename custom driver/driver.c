#include <linux/fs.h>
#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/uaccess.h>
#include <linux/kern_levels.h>

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("Custom driver for ECE4310");

#define DRIVER_BUF_SIZE 256
#define RST_RD_POINTER _IO('a', 0)
#define RST_WR_POINTER _IO('a', 1)

// Global variables
static char driver_buffer[DRIVER_BUF_SIZE];
int is_registered;
int major_number;
int write_offset;
int read_offset;

// Function prototypes
int driver_init(void);
void driver_exit(void);
static ssize_t driver_write(struct file*, const char*, size_t, loff_t*);
static ssize_t driver_read(struct file*, char*, size_t, loff_t*);
static long driver_ioctl(struct file*, unsigned int, unsigned long);

static struct file_operations driver_fops = {
    .read= driver_read,
    .write = driver_write,
    .unlocked_ioctl =  driver_ioctl,
};

int driver_init(void){
    major_number = register_chrdev(0, "driver", &driver_fops);
    write_offset = 0;
    read_offset = 0;

    if(major_number < 0){
        is_registered = 0;
        printk(KERN_INFO "ECE4310 DRIVER: Error. Could not install driver. Abort.\n");
    }
    else{
        is_registered = 1;
        printk(KERN_INFO "ECE4310 DRIVER: Driver installed.\n");
    }
    return 0;
}

void driver_exit(void){
    if(is_registered){
        unregister_chrdev(major_number, "driver");
        printk(KERN_INFO "ECE4310 DRIVER: Driver removed.\n");
    }
    else{
        printk(KERN_INFO "ECE4310 DRIVER: Driver was never installed ");
        printk("so nothing to be done.\n");
    }
}

static ssize_t driver_write(struct file *fp, const char *user_buffer, size_t write_size, loff_t *op){
    // Check write size
    if(write_offset + write_size >= DRIVER_BUF_SIZE){
        printk(KERN_INFO "ECE4310 DRIVER: Error. Write overflow. Message too big. Abort.\n");
        return -2;
    }

    // Write
    ssize_t ret = 0;
    printk(KERN_INFO "ECE4310 DRIVER: Writing to driver...\n");
    ret = copy_from_user(&driver_buffer[write_offset], user_buffer, write_size);
    if(ret){
        printk(KERN_INFO "ECE4310 DRIVER: Error. Cannot write to driver. Abort.\n");
        printk(KERN_ERR "Error: %d\n", ret);
        return -1;
    }
    write_offset = write_offset + write_size;
    return write_size;
}

static ssize_t driver_read(struct file *fp, char *user_buffer, size_t read_size, loff_t *offset){
    // Check read size
    if(read_offset + read_size >= DRIVER_BUF_SIZE){
        printk(KERN_INFO "ECE4310 DRIVER: Error. Read overflow. Abort.\n");
        return -2;
    }

    // Read
    ssize_t ret = 0;
    printk(KERN_INFO "ECE4310 DRIVER: Reading from driver...\n");
    ret = copy_to_user(user_buffer, &driver_buffer[read_offset], read_size);
    if(ret){
        printk(KERN_INFO "ECE4310 DRIVER: Error. Cannot read from driver. Abort.\n");
        printk(KERN_ERR "Error: %d\n", ret);
        return -1;
    }
    read_offset = read_offset + read_size;
    return read_size;
}

static long driver_ioctl(struct file *fp, unsigned int cmd, unsigned long buf){
    switch(cmd){
        case RST_RD_POINTER:
            read_offset = 0;
            printk(KERN_INFO "ECE4310 DRIVER: Read pointer reset.\n");
            break;
        case RST_WR_POINTER:
            write_offset = 0;
            printk(KERN_INFO "ECE4310 DRIVER: Write pointer reset.\n");
            break;
        default:
            pr_info("Default\n");
    }
    return 0;
}

module_init(driver_init);
module_exit(driver_exit);