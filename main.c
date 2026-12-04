#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <termios.h>
int configure_serial(int fd);
int send_all(int fd, const unsigned char *data, size_t len);
int receive_all(int fd, unsigned char *buffer, size_t len);

int main(void){
    int fd = open("/dev/pts/1", O_RDWR);
    if(fd == -1){
        printf("Open failed\n");
        return 1;
    }
    else{
        printf("Open success\n");
        printf("fd = %d\n", fd);
        if(configure_serial(fd) == -1){
            printf("Configured failed\n");
            close(fd);
            return 1;
        }
        else{
            printf("Configured success\n");
            close(fd);
            return 0;
        }
    }
}



int configure_serial(int fd){
    struct termios tty;
    if(tcgetattr(fd, &tty) == -1){
        printf("Get Serial Attributes Failed\n");
        return -1;
    }
    else{
        cfmakeraw(&tty);
        if(cfsetispeed(&tty, B115200) == -1 || 
        cfsetospeed(&tty, B115200) == -1){
            printf("Set baud rate failed\n");
            return -1;
        }
        tty.c_cflag &= ~CSTOPB;
        tty.c_cflag &= ~CRTSCTS;
        tty.c_iflag &= ~(IXON | IXOFF | IXANY);
        tty.c_cflag |= CLOCAL;
        tty.c_cflag |= CREAD;
        tty.c_cc[VMIN] = 0;
        tty.c_cc[VTIME] = 10;
        if(tcsetattr(fd, TCSANOW, &tty) == -1){
            printf("Failed\n");
            return -1;
        }
        else{
            return 0;
        }
    }
}


int send_all(int fd, const unsigned char *data, size_t len){
    size_t sent = 0;
    while (sent < len){
        ssize_t n = write(fd, data + sent, len - sent);
        if(n <= 0){
            printf("Sent failed\n");
            return -1;
        }
        sent += n;
    }
    return 0;
}


int receive_all(int fd, unsigned char *buffer, size_t len){
    size_t received = 0;
    while(received < len){
        ssize_t n = read(fd, buffer + received, len - received);
        if(n == -1){
            printf("Read failed\n");
            return -1;
        }
        else if(n == 0){
            printf("Read timeout\n");
            return -2;
        }
        else{
            received += n;
        }
    }
    return 0;
}