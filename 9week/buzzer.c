#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>

#define GPIO_PIN "84"
#define SYSFS_GPIO_DIR "/sys/class/gpio"
#define GPIO_EXPORT SYSFS_GPIO_DIR "/export"
#define GPIO_UNEXPORT SYSFS_GPIO_DIR "/unexport"

void ExportGPIO(const char* pin_num)
{
    int fd = open(GPIO_EXPORT, O_WRONLY);
    if (fd == -1) {
        perror("Failed to open export");
        return;
    }
    if (write(fd, pin_num, strlen(pin_num)) == -1) {
        perror("Failed to export pin");
    }
    close(fd);
}

void UnexportGPIO(const char* pin_num)
{
    int fd = open(GPIO_UNEXPORT, O_WRONLY);
    if (fd == -1) {
        perror("Failed to open unexport");
        return;
    }
    if (write(fd, pin_num, strlen(pin_num)) == -1) {
        perror("Failed to unexport pin");
    }
    close(fd);
}

void SetGPIODirection(const char* pin_num, const char* direction)
{
    char path[100];
    snprintf(path, sizeof(path), SYSFS_GPIO_DIR "/gpio%s/direction", pin_num);
    int fd = open(path, O_WRONLY);
    if (direction == "out")
        write(fd, "out", 3);
    else
        write(fd, "in", 2);
    close(fd);
}

void WriteGPIOValue(const char* pin_num, int value)
{
    char path[100];
    snprintf(path, sizeof(path), SYSFS_GPIO_DIR "/gpio%s/value", pin_num);
    int fd = open(path, O_WRONLY);
    if (value == 1)
        write(fd, "1", 1);
    else
        write(fd, "0", 1);
    close(fd);
}

int main(int argc, char* argv)
{
    ExportGPIO(GPIO_PIN);
    SetGPIODirection(GPIO_PIN, "out");

    while (1)
    {
        WriteGPIOValue(GPIO_PIN, 1);
        usleep(1000000);
        WriteGPIOValue(GPIO_PIN, 0);
        usleep(1000000);
        WriteGPIOValue(GPIO_PIN, 1);
        usleep(1000000);
        WriteGPIOValue(GPIO_PIN, 0);
        usleep(1000000);
        break;
    }

    UnexportGPIO(GPIO_PIN);
    
    return 0;
}