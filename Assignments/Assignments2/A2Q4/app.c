#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<fcntl.h>
#include<string.h>

int main(int argc, char *argv[])
{
	int fd;
	char Ubuff[]="SAMPLE CHARDRIVER USING LOWLEVEL FRAMEWORK";
	char Kbuff[50];

	if(argc != 2) { // Device file name is given while running
		printf("Usage : %s /dev/MyCharDevice0\n", argv[0]);
		return -1;
	}

	fd = open(argv[1], O_RDWR); // Opens the given device file
	if(fd < 0) {
		perror("Unable to open the device file");
		return -1;
	}

	if(write(fd , Ubuff , strlen(Ubuff) + 1) < 0) { // Sends the data to the kernel
		perror("write failed");
		close(fd);
		return -1;
	}

	memset(Kbuff , 0 ,sizeof(Kbuff)); // Clears the buffer
	if(read(fd , Kbuff , sizeof(Kbuff) - 1) < 0) { // Gets the data back from the kernel
		perror("read failed");
		close(fd);
		return -1;
	}
	printf("Data from kernel : %s\n", Kbuff);

	close(fd);	
	return 0;
}
