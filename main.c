#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
int main(void){
    int fd = open("/dev/pts/1", O_RDWR);
    if(fd == -1){
        printf("Open failed\n");
        return 1;
    }
    else{
        printf("Open success\n");
        printf("fd = %d\n", fd);
        close(fd);
        return 0;
    }
}