#ifndef BBB_GPIO_H
#define BBB_GPIO_H

#include <linux/ioctl.h>

#define BBB_IOC_MAGIC  'b'
#define BBB_LED_ON     _IO(BBB_IOC_MAGIC, 1)
#define BBB_LED_OFF    _IO(BBB_IOC_MAGIC, 2)

#endif
