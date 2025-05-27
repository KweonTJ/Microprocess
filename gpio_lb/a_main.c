#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

#define BUTTON_PIN "89"
#define RED_LED_PIN "83"
#define GPIO_PATH "/sys/class/gpio"

void Export(const char* pin) {
    int fd = open(GPIO_PATH "/export", O_WRONLY);
    write(fd, pin, strlen(pin));
    close(fd);
}

void Direction(const char* pin, const char* dir) {
    char path[64];
    snprintf(path, sizeof(path), GPIO_PATH "/gpio%s/direction", pin);
    int fd = open(path, O_WRONLY);
    write(fd, dir, strlen(dir));
    close(fd);
}

int ReadValue(const char* pin) {
    char path[64], val[2];
    snprintf(path, sizeof(path), GPIO_PATH "/gpio%s/value", pin);
    int fd = open(path, O_RDONLY);
    read(fd, val, 1);
    close(fd);
    return atoi(val);
}

void WriteValue(const char* pin, int value) {
    char path[64];
    snprintf(path, sizeof(path), GPIO_PATH "/gpio%s/value", pin);
    int fd = open(path, O_WRONLY);
    write(fd, value ? "1" : "0", 1);
    close(fd);
}

int main() {
    Export(BUTTON_PIN);
    Export(RED_LED_PIN);
    Direction(BUTTON_PIN, "in");
    Direction(RED_LED_PIN, "out");

    while (1) {
        if (ReadValue(BUTTON_PIN) == 1) {
            WriteValue(RED_LED_PIN, 1); // LED ON
            break;
        }
    }

    return 0;
}
