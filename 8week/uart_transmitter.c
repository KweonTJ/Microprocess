#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <termios.h>

int main() {
    int uart0_filestream = -1;

    uart0_filestream = open("/dev/ttyAMA2", O_WRONLY | O_NOCTTY | O_NDELAY);
    if (uart0_filestream == -1) {
        printf("UART device file open failure\n");
        return -1;
    }

    struct termios options;
    tcgetattr(uart0_filestream, &options);
    options.c_cflag = B9600 | CS8 | CLOCAL | CREAD;
    options.c_iflag = IGNPAR;
    options.c_oflag = 0;
    options.c_lflag = 0;
    tcflush(uart0_filestream, TCIFLUSH);
    tcsetattr(uart0_filestream, TCSANOW, &options);

    while (1) {
        unsigned char tx_buffer[] = "Hello";
        int count = write(uart0_filestream, tx_buffer, sizeof(tx_buffer)-1);
        if (count < 0) {
            printf("UART send failure\n");
            break;
        }
        printf("%s \n", tx_buffer);
        sleep(1);
    }
    close(uart0_filestream);
    return 0;
}
