#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>

#define DEVICE_PATH "/dev/bbb_gpio"

int main() {
    int fd;
    char input;

    fd = open(DEVICE_PATH, O_WRONLY);
    if (fd < 0) {
        perror("Failed to open the device");
        return 1;
    }

    while (1) {
        printf("Enter 1 to turn ON LED, 0 to turn OFF, q to quit: ");
        scanf(" %c", &input);

        if (input == 'q')
            break;

        if (input != '0' && input != '1') {
            printf("Invalid input. Use 1, 0, or q.\n");
            continue;
        }

        if (write(fd, &input, 1) < 0) {
            perror("Failed to write to the device");
        }
    }

    close(fd);
    return 0;
}

