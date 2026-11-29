#include <stdio.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>

#define SIZE 100

#define RST_RD_POINTER _IO('a', 0)
#define RST_WR_POINTER _IO('a', 1)

int main(){
    char input[SIZE] = "Test string sent from user space app.";
    char output[SIZE] = {0};
    
    printf("Initially, output is: %s\n", output);
    int fd = open("/dev/driver", O_RDWR);
    if(fd == -1){
        printf("ERROR\n");
        return -1;
    }
    
    // Write to driver
    printf("Writing to driver:\n%s\n\n", input);
    int ret = write(fd, input, SIZE);
    if(ret < 0){
        printf("Resetting write pointer...\n");
        if(ioctl(fd, RST_WR_POINTER, &input)){
            printf("ERROR: Could not reset write pointer.\n");
            return -1;
        }
        ret = write(fd, input, SIZE);
    }
    if(ret < 0){
        printf("ERROR: Could not write to driver. Error code: %d\n", ret);
        return -1;
    }

    // Read from driver
    printf("Reading from driver:\n");
    for(int i=0; i<SIZE; i+=10) {
        memset(output, 0, strlen(output));
        ret = read(fd, output, 10);
        if(ret < 0){
            if(ioctl(fd, RST_RD_POINTER, &input) < 0 ){
                printf("ERROR: Could not reset read pointer.\n");
                return -1;
            }
            ret = read(fd, output, 10);
            if(ret < 0){
                printf("ERROR: Could not read from driver. Error code: %d\n", ret);
            }
        }
        printf("%s\n",output);
    }

    close(fd);
    return 0;
}