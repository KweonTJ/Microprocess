#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <linux/i2c-dev.h>
#include <sys/ioctl.h>

#define I2C_ADDR 0x27

void lcd_init(int file) {
    lcd_send_cmd(file, 0x33);
    lcd_send_cmd(file, 0x32);
    lcd_send_cmd(file, 0x28);
    lcd_send_cmd(file, 0x0C);
    lcd_send_cmd(file, 0x06);
    lcd_send_cmd(file, 0x01);
    usleep(2000);
}

void lcd_send_cmd(int file, char cmd) {
    char data_u, data_l;
    data_u = (cmd & 0xF0) | 0x08;
    data_l = ((cmd << 4) & 0xF0) | 0x08;
    char cmds[4] = {data_u | 0x04, data_u, data_l | 0x04, data_l};
    write(file, cmds, sizeof(cmds));
    usleep(50);
}

void lcd_send_data(int file, char cmd) {
    char data_u, data_l;
    data_u = (cmd & 0xF0) | 0x09;
    data_l = ((cmd << 4) & 0xF0) | 0x09;
    char cmds[4] = {data_u | 0x04, data_u, data_l | 0x04, data_l};
    write(file, cmds, sizeof(cmds));
    usleep(50);
}

void lcd_display_string(int file, char *str, int line) {
    lcd_send_cmd(file, line == 1 ? 0x80 : 0xC0);
    while (*str) {
        lcd_send_data(file, *str++);
    }    
}

void lcd_clear_display(int file) {
    lcd_send_cmd(file, 0x01);
    lcd_send_cmd(file, 0x08);
    usleep(2000);
}

int main() {
    int file = open("/dev/i2c-1", O_RDWR);
    if (file < 0) {
        perror("Failed to open the i2c bus");
        exit(1);
    }

    if (ioctl(file, I2C_SLAVE, I2C_ADDR) < 0) {
        perror("Failed to acquire bus access and/or talk to slave.");
        close(file);
        exit(1);
    }

    lcd_init(file);
    lcd_display_string(file, "Hello World", 1);
    lcd_display_string(file, "First trial", 2);
    sleep(5);

    lcd_clear_display(file);
    close(file);
    return 0;
}
