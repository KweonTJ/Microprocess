#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <errno.h>

#define GPIO_PIN "89"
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
        perror("Failed to open export");
        return;
    }
    if (write(fd, pin_num, strlen(pin_num)) == -1) {
        perror("Failed to export pin");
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

int GetGPIOValue(const char* pin_num)
{
    char buff[64];
    char value_str[3];
    int fd, ret;

    snprintf(buff, sizeof(buff), SYSFS_GPIO_DIR "/gpio%s/value", pin_num);
    fd = open(buff, O_RDONLY);
    if (fd == -1) {
        printf("Failed to open GPIO value file for pin %s: %s\n", pin_num, strerror(errno));
        return -1;
    }
    ret = read(fd, value_str, sizeof(value_str) - 1);
    if (ret == -1) {
        printf("Failed to read GPIO value for pin %s: %s\n", pin_num, strerror(errno));
        close(fd);
        return -1;
    }

    value_str[ret] = '\0';
    close(fd);
    return atoi(value_str);
}

int main(int argc, char* argv)
{
    ExportGPIO(GPIO_PIN);
    SetGPIODirection(GPIO_PIN, "in");
    int count = 0;
    while (1)
    {
        if (count >3)
            break;

        int value = GetGPIOValue(GPIO_PIN);
        if (value == 1)
        {
            printf("Pressed button\n");
            count++;
            usleep(1000000);
        }
        else if (value == 0)
        {
            continue;
        }
        else
        {
            printf("Error reading GPIO\n");
            break;
        }
    }

    UnexportGPIO(GPIO_PIN);

    return 0;    
}