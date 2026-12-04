#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <termios.h>
int configure_serial(int fd);

int send_all(int fd, const unsigned char *data, size_t len);

int receive_all(int fd, unsigned char *buffer, size_t len);

void encode_u16_le(unsigned short num, unsigned char *buffer);

unsigned short decode_u16_le(const unsigned char *buffer);

int main(void){
    /*unsigned char data[2];
    encode_u16_le(0xA235, data);
    printf("%02X %02X\n", data[0], data[1])*/
    //encode函数日志测试
    /*unsigned char data[] = {0x35, 0xA2};
    unsigned short num = decode_u16_le(data);
    printf("%04X\n", num);*/
    //decode函数日志测试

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


//初始化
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
 
//发送函数，检查是否发送成功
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

//接收函数，判断是否成功接收或者超时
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

//小端序编码函数
void encode_u16_le(unsigned short num, unsigned char *buffer){
    buffer[0] = num & 0xFF;//与11111111按位与取低位
    buffer[1] = num >> 8;//向右移动8位/1字节获取高位，前面自动补00
}

//小端序解码函数
unsigned short decode_u16_le(const unsigned char *buffer){
    return (buffer[1] << 8) | buffer[0];
}