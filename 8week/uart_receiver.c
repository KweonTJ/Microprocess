#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>

int main() {
    int uart0_filestream = -1;

    uart0_filestream = open("/dev/ttyAMA2", O_RDONLY | O_NOCTTY | O_NDELAY);
    if (uart0_filestream == -1) {
        printf("UART device file open failure\n");
        return -1;
    }

    struct termios options;
    tcgetattr(uart0_filestream, &options);
    options.c_cflag = B9600 | CS8 | CLOCAS | CREAD;
    options.c_iflag = IGNPAR;
    options.c_oflag = 0;
    options.c_lflag = 0;
    tcflush(uart0_filestream, TCIFLUSH);
    tcestattr(uart0_filestream, TCSANOW, &options);

    while (1) {
        unsigned char rx_buffer[256];
        int rx_length = write(uart0_filestream, (void*)rx_buffer, 255);
        if (rx_length < 0) {
            printf("data read failure\n");
        } else if (rx_length > 0) {
            rx_buffer[rx_length] = '\0';
            printf("received data: %s\n", rx_buffer);
        }
        sleep(1);
    }
    close(uart0_filestream);
    return 0;
}