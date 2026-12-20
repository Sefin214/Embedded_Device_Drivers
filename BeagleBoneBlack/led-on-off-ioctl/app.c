#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include "bbb_gpio_ioctl.h"

int main(int argc, char *argv[])
{
    int fd, ret;

    if (argc != 2) {
        printf("usage: %s on|off\n", argv[0]);
        return 1;
    }

    fd = open("/dev/bbb_gpio", O_RDWR);
    if (fd < 0) {
        perror("open");
        return 1;
    }

    if (strcmp(argv[1], "on") == 0)
        ret = ioctl(fd, BBB_LED_ON);
    else if (strcmp(argv[1], "off") == 0)
        ret = ioctl(fd, BBB_LED_OFF);
    else {
        printf("invalid argument\n");
        ret = -1;
    }

    if (ret < 0)
        perror("ioctl");

    close(fd);
    return ret < 0;
}
