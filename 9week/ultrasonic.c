// #include <stdio.h>
// #include <stdlib.h>
// #include <string.h>
// #include <unistd.h>
// #include <fcntl.h>
// #include <sys/time.h>
// #include <error.h>

// #define TRIG_PIN "118"
// #define ECHO_PIN "120"
// #define SYSFS_GPIO_DIR "/sys/class/gpio"
// #define GPIO_EXPORT SYSFS_GPIO_DIR "/export"
// #define GPIO_UNEXPORT SYSFS_GPIO_DIR "/unexport"

// void ExportGPIO(const char* pin_num)
// {
//     int fd = open(GPIO_EXPORT, O_WRONLY);
//     if (fd == -1) {
//         perror("Failed to open export");
//         return;
//     }
//     if (write(fd, pin_num, strlen(pin_num)) == -1) {
//         perror("Failed to export pin");
//     }
//     close(fd);
// }

// void UnexportGPIO(const char* pin_num)
// {
//     int fd = open(GPIO_UNEXPORT, O_WRONLY);
//     if (fd == -1) {
//         perror("Failed to open unexport");
//         return;
//     }
//     if (write(fd, pin_num, strlen(pin_num)) == -1) {
//         perror("Failed to unexport pin");
//     }
//     close(fd);
// }

// void SetGPIODirection(const char* pin_num, const char* direction)
// {
//     char path[100];
//     snprintf(path, sizeof(path), SYSFS_GPIO_DIR "/gpio%s/direction", pin_num);
//     int fd = open(path, O_WRONLY);
//     if (direction == "out")
//         write(fd, "out", 3);
//     else
//         write(fd, "in", 2);
//     close(fd);
// }

// void WriteGPIOValue(const char* pin_num, int value)
// {
//     char path[100];
//     snprintf(path, sizeof(path), SYSFS_GPIO_DIR "/gpio%s/value", pin_num);
//     int fd = open(path, O_WRONLY);
//     if (value == 1)
//         write(fd, "1", 1);
//     else
//         write(fd, "0", 1);
//     close(fd);
// }

// int GetGPIOValue(const char* pin_num)
// {
//     char buff[64];
//     char value_str[3];  // Buffer to store the read value (0 or 1 + null terminator)
//     int fd, ret;

//     snprintf(buff, sizeof(buff), SYSFS_GPIO_DIR "/gpio%s/value", pin_num);
//     // Open the GPIO value file
//     fd = open(buff, O_RDONLY);
//     if (fd == -1) {
//         // Error handling: Failed to open the file
//         printf("Failed to open GPIO value file for pin %s: %s\n", pin_num, strerror(errno));
//         return -1;
//     }
//     // Read the GPIO value
//     ret = read(fd, value_str, sizeof(value_str) - 1);  // Read only up to 2 characters
//     if (ret == -1) {
//         // Error handling: Failed to read the file
//         printf("Failed to read GPIO value for pin %s: %s\n", pin_num, strerror(errno));
//         close(fd);
//         return -1;
//     }
//     // Null-terminate the string
//     value_str[ret] = '\0';
//     // Close the file
//     close(fd);
//     // Convert the string to an integer (expected values: "0" or "1")
//     return atoi(value_str);
// }

// void triggerSensor()
// {
//     WriteGPIOValue(TRIG_PIN, 0);
//     usleep(2);
//     WriteGPIOValue(TRIG_PIN, 1);
//     usleep(10);
//     WriteGPIOValue(TRIG_PIN, 0);
// }

// float measureDistance()
// {
//     struct timeval start, end;
//     float pulse_duration, distance;
    

//     WriteGPIOValue(TRIG_PIN, 0);
//     usleep(200000);

//     WriteGPIOValue(TRIG_PIN, 1);
//     usleep(10);
//     WriteGPIOValue(TRIG_PIN, 0);

//     while(GetGPIOValue(ECHO_PIN) == 0);
//     gettimeofday(&start, NULL);

//     while(GetGPIOValue(ECHO_PIN) == 1);
//     gettimeofday(&start, NULL);

//     pulse_duration = (end.tv_sec - start.tv_sec) * 1000000.0 +
//                      (end.tv_usec - start.tv_usec);
//     pulse_duration = pulse_duration / 1000000.0;
//     distance = pulse_duration * 17150;
//     return distance;
// }

// int main(int argc, char* argv)
// {
//     ExportGPIO(TRIG_PIN);
//     ExportGPIO(ECHO_PIN);

//     SetGPIODirection(TRIG_PIN, "out");
//     SetGPIODirection(ECHO_PIN, "in");

//     while(1)
//     {
//         triggerSensor();
//         float distance = measureDistance();
//         printf("Distance : %.2f cm \n", distance);
//         if (distance <= 7.0)
//         {
//             printf("Distance : %.2f cm \n", distance);
//             break;
//         }
//         usleep(5000);
//     }

//     UnexportGPIO(TRIG_PIN);
//     UnexportGPIO(ECHO_PIN);

//     return 0;
// }

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/time.h>
#include <errno.h>

#define TRIG_PIN "118" 
#define ECHO_PIN "120"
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

int GetGPIOValue(const char* pin_num)
{
    char buff[64];
    char value_str[3];  // Buffer to store the read value (0 or 1 + null terminator)
    int fd, ret;

    snprintf(buff, sizeof(buff), SYSFS_GPIO_DIR "/gpio%s/value", pin_num);
    // Open the GPIO value file
    fd = open(buff, O_RDONLY);
    if (fd == -1) {
        // Error handling: Failed to open the file
        printf("Failed to open GPIO value file for pin %s: %s\n", pin_num, strerror(errno));
        return -1;
    }
    // Read the GPIO value
    ret = read(fd, value_str, sizeof(value_str) - 1);  // Read only up to 2 characters
    if (ret == -1) {
        // Error handling: Failed to read the file
        printf("Failed to read GPIO value for pin %s: %s\n", pin_num, strerror(errno));
        close(fd);
        return -1;
    }
    // Null-terminate the string
    value_str[ret] = '\0';
    // Close the file
    close(fd);
    // Convert the string to an integer (expected values: "0" or "1")
    return atoi(value_str);
}
void triggerSensor() 
{
    WriteGPIOValue(TRIG_PIN, 0);
    usleep(2);
    WriteGPIOValue(TRIG_PIN, 1);
    usleep(10);
    WriteGPIOValue(TRIG_PIN, 0);
}

float measureDistance() 
{
    struct timeval start, end;
    float pulse_duration, distance;
    
    WriteGPIOValue(TRIG_PIN, 0);
    usleep(200000);

    WriteGPIOValue(TRIG_PIN, 1);
    usleep(10);
    WriteGPIOValue(TRIG_PIN, 0);

    while(GetGPIOValue(ECHO_PIN) == 0);
    gettimeofday(&start, NULL);

    while(GetGPIOValue(ECHO_PIN) == 1);
    gettimeofday(&end, NULL);

    pulse_duration = (end.tv_sec - start.tv_sec) * 1000000.0 +
                     (end.tv_usec - start.tv_usec);
    pulse_duration = pulse_duration / 1000000.0;
    distance = pulse_duration * 17150;
    return distance;
}

int main(int argc, char* argv)
{
    ExportGPIO(TRIG_PIN);
    ExportGPIO(ECHO_PIN);

    SetGPIODirection(TRIG_PIN, "out");
    SetGPIODirection(ECHO_PIN, "in");
    printf("HC-SR04 ON..");
    while(1)    
    {
        
        triggerSensor();
        float distance = measureDistance();
        printf("Distance : %.2f cm \n", distance);
        if (distance <= 7.0) 
        {
            printf("Distance : %.2f cm \n", distance);
            break;
        }
        usleep(5000);
    }
    UnexportGPIO(TRIG_PIN);
    UnexportGPIO(ECHO_PIN);

    printf("HC-SR04 OFF..\n");
    return 0;
}