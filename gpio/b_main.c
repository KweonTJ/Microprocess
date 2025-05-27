#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define RED_LED    83
#define YELLOW_LED 84
#define GREEN_LED  85
#define GPIO_PATH  "/sys/class/gpio"

void ExportGPIO(int pin) {
    char buffer[64];
    int fd = open(GPIO_PATH "/export", O_WRONLY);
    if (fd < 0) return;
    sprintf(buffer, "%d", pin);
    write(fd, buffer, strlen(buffer));
    close(fd);
}

void UnexportGPIO(int pin) {
    char buffer[64];
    int fd = open(GPIO_PATH "/unexport", O_WRONLY);
    if (fd < 0) return;
    sprintf(buffer, "%d", pin);
    write(fd, buffer, strlen(buffer));
    close(fd);
}

void SetGPIODirection(int pin, const char *direction) {
    char path[64];
    sprintf(path, GPIO_PATH "/gpio%d/direction", pin);
    int fd = open(path, O_WRONLY);
    if (fd < 0) return;
    write(fd, direction, strlen(direction));
    close(fd);
}

void WriteGPIOValue(int pin, int value) {
    char path[64];
    sprintf(path, GPIO_PATH "/gpio%d/value", pin);
    int fd = open(path, O_WRONLY);
    if (fd < 0) return;
    if (value)
        write(fd, "1", 1);
    else
        write(fd, "0", 1);
    close(fd);
}

void LightLED(int pin) {
    WriteGPIOValue(pin, 1);
    sleep(3);
    WriteGPIOValue(pin, 0);
}

int main() {
    char input;
    ExportGPIO(RED_LED);
    ExportGPIO(YELLOW_LED);
    ExportGPIO(GREEN_LED);
    SetGPIODirection(RED_LED, "out");
    SetGPIODirection(YELLOW_LED, "out");
    SetGPIODirection(GREEN_LED, "out");

    printf("press character (r or y or g or e): \n");

    while (1) {
        printf("your selected ");
        scanf(" %c", &input);

        switch (input) {
            case 'r':
                printf("RED!!!!\n");
                LightLED(RED_LED);
                break;
            case 'y':
                printf("YELLOW!!!!\n");
                LightLED(YELLOW_LED);
                break;
            case 'g':
                printf("GREEN!!!!\n");
                LightLED(GREEN_LED);
                break;
            case 'e':
                printf("exit program\n");
                UnexportGPIO(RED_LED);
                UnexportGPIO(YELLOW_LED);
                UnexportGPIO(GREEN_LED);
                return 0;
            default:
                printf("잘못된 입력입니다. r, y, g, e 중 하나를 입력해주세요.\n");
        }
    }

    return 0;
}
