#include<sys/types.h>
#include<stdio.h>
#include<unistd.h>
#include<fcntl.h>
#include<stdlib.h>

int main()
{
	int fd;
	char Ubuff[1]; // Buffer to store the character

	printf("Enter the character to be sent to Kernel : ");
	scanf("%c", &Ubuff[0]); // Gets the character from the user

	fd = open("/dev/chardev", O_RDWR); // Opens the device file
	if(fd < 0)
	{
		perror("open failed");
		exit(-1);
	}

	if(write(fd, Ubuff, 1) != 1) // Sends the character to the kernel
	{
		perror("write failed");
		close(fd);
		exit(-1);
	}
	printf("%c is successfully transferred to Kernel\n", Ubuff[0]);

	if(read(fd, Ubuff, 1) != 1) // Gets the reply from the kernel
	{
		perror("read failed");
		close(fd);
		exit(-1);
	}
	printf("Data successfully received from kernel : %c\n", Ubuff[0]);

	close(fd); // Closes the device file
	return 0;
}
