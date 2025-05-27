// #include <stdio.h>
// #include <stdlib.h>
// #include <unistd.h>
// #include <sys/timerfd.h>
// #include <string.h>
// #include <fcntl.h>
// #include <stdint.h>
// #include <time.h>

// #define SYSFS_GPIO_DIR "/sys/class/gpio"
// #define GPIO_EXPORT SYSFS_GPIO_DIR "/export"
// #define GPIO_UNEXPORT SYSFS_GPIO_DIR "/unexport"

// #define GPIO_PIN1 "84"
// #define GPIO_PIN2 "85"
// #define GPIO_PIN3 "86"

// void SetGPIOValue(const char *pin, int value) {
//     char path[128];
//     snprintf(path, sizeof(path), "/sys/class/gpio/gpio%s/value", pin);
//     FILE *file = fopen(path, "w");
//     if (!file) {
//         perror("Failed to set GPIO value");
//         exit(EXIT_FAILURE);
//     }
//     fprintf(file, "%d", value);
//     fclose(file);
// }

// void ExportGPIO(int pin) {
//     char buffer[64];
//     int fd = open(GPIO_PATH "/export", O_WRONLY);
//     if (fd < 0) return;
//     sprintf(buffer, "%d", pin);
//     write(fd, buffer, strlen(buffer));
//     close(fd);
// }

// void WriteGPIOValue(int pin, int value) {
//     char path[64];
//     sprintf(path, GPIO_PATH "/gpio%d/value", pin);
//     int fd = open(path, O_WRONLY);
//     if (fd < 0) return;
//     if (value)
//         write(fd, "1", 1);
//     else
//         write(fd, "0", 1);
//     close(fd);
// }

// void SetGPIODirection(int pin, const char *direction) {
//     char path[64];
//     sprintf(path, GPIO_PATH "/gpio%d/direction", pin);
//     int fd = open(path, O_WRONLY);
//     if (fd < 0) return;
//     write(fd, direction, strlen(direction));
//     close(fd);
// }

// int main()
// {
//     ExportGPIO(GPIO_PIN1);
//     ExportGPIO(GPIO_PIN2);
//     ExportGPIO(GPIO_PIN3);

//     SetGPIODirection(GPIO_PIN1, "out");
//     SetGPIODirection(GPIO_PIN2, "out");
//     SetGPIODirection(GPIO_PIN3, "out");

//     int timer_fd = timerfd_create(CLOCK_REALTIME, 0);
//     if (timer_fd == -1) {
//         perror("timerfd_create");
//         return EXIT_FAILURE;
//     }

//     struct itimerspec timer_spec;
//     struct itimerspec timer_spec_old;
//     uint64_t num_expirations;

//     timer_spec.it_value.tv_sec = 0;
//     timer_spec.it_value.tv_nsec = 500000000;
//     timer_spec.it_interval.tv_sec = 0;
//     timer_spec.it_interval.tv_nsec = 500000000;

//     if(timerfd_settime(timer_fd, 0, &timer_spec, &timer_spec_old) == -1) {
//         perror("timerfd_settime");
//         return EXIT_FAILURE;
//     }

//     printf("Timer started. LEDs will toggle every 0.5 seconds.\n");

//     int current_led = 0;

//     while (1) {
//         ssize_t res = read(timer_fd, &num_expirations, sizeof(num_expirations));
//         if (res == -1) {
//             perror("read");
//             return EXIT_FAILURE;
//         }

//         WriteGPIOValue(GPIO_PIN1, 0);
//         WriteGPIOValue(GPIO_PIN2, 0);
//         WriteGPIOValue(GPIO_PIN3, 0);

//         if (current_led == 0)
//             WriteGPIOValue(GPIO_PIN1, 1);
//         else if (current_led == 1)
//             WriteGPIOValue(GPIO_PIN2, 1);
//         else if (current_led == 2)
//             WriteGPIOValue(GPIO_PIN3, 1);
        
//         current_led = (current_led + 1) % 3;
//     }

//     UnexportGPIO(GPIO_PIN1);
//     UnexportGPIO(GPIO_PIN2);
//     UnexportGPIO(GPIO_PIN3);
//     close(timer_fd);
    
//     return EXIT_SUCCESS;
// }

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/timerfd.h>
#include <string.h>
#include <fcntl.h>
#include <stdint.h>
#include <time.h>

#define SYSFS_GPIO_DIR "/sys/class/gpio"
#define GPIO_EXPORT SYSFS_GPIO_DIR "/export"
#define GPIO_UNEXPORT SYSFS_GPIO_DIR "/unexport"

#define GPIO_PIN1 "84"
#define GPIO_PIN2 "85"
#define GPIO_PIN3 "86"

void ExportGPIO(const char *pin) {
    int fd = open(GPIO_EXPORT, O_WRONLY);
    if (fd < 0) {
        perror("Failed to open GPIO export");
        exit(EXIT_FAILURE);
    }
    write(fd, pin, strlen(pin));
    close(fd);
}

void UnexportGPIO(const char *pin) {
    int fd = open(GPIO_UNEXPORT, O_WRONLY);
    if (fd < 0) {
        perror("Failed to open GPIO unexport");
        return;
    }
    write(fd, pin, strlen(pin));
    close(fd);
}

void SetGPIODirection(const char *pin, const char *direction) {
    char path[128];
    snprintf(path, sizeof(path), SYSFS_GPIO_DIR "/gpio%s/direction", pin);
    int fd = open(path, O_WRONLY);
    if (fd < 0) {
        perror("Failed to open GPIO direction");
        return;
    }
    write(fd, direction, strlen(direction));
    close(fd);
}

void WriteGPIOValue(const char *pin, int value) {
    char path[128];
    snprintf(path, sizeof(path), SYSFS_GPIO_DIR "/gpio%s/value", pin);
    int fd = open(path, O_WRONLY);
    if (fd < 0) {
        perror("Failed to open GPIO value");
        return;
    }
    const char *val_str = value ? "1" : "0";
    write(fd, val_str, 1);
    close(fd);
}

int main()
{
    // GPIO 핀 export 및 direction 설정
    ExportGPIO(GPIO_PIN1);
    ExportGPIO(GPIO_PIN2);
    ExportGPIO(GPIO_PIN3);

    SetGPIODirection(GPIO_PIN1, "out");
    SetGPIODirection(GPIO_PIN2, "out");
    SetGPIODirection(GPIO_PIN3, "out");

    // 타이머 생성
    int timer_fd = timerfd_create(CLOCK_REALTIME, 0);
    if (timer_fd == -1) {
        perror("timerfd_create");
        return EXIT_FAILURE;
    }

    struct itimerspec timer_spec;
    struct itimerspec timer_spec_old;
    uint64_t num_expirations;

    timer_spec.it_value.tv_sec = 0;
    timer_spec.it_value.tv_nsec = 500000000;         // 0.5초 후 첫 실행
    timer_spec.it_interval.tv_sec = 0;
    timer_spec.it_interval.tv_nsec = 500000000;      // 이후 0.5초 간격

    if (timerfd_settime(timer_fd, 0, &timer_spec, &timer_spec_old) == -1) {
        perror("timerfd_settime");
        return EXIT_FAILURE;
    }

    printf("Timer started. LEDs will toggle every 0.5 seconds.\n");

    int current_led = 0;

    while (1) {
        ssize_t res = read(timer_fd, &num_expirations, sizeof(num_expirations));
        if (res == -1) {
            perror("read");
            return EXIT_FAILURE;
        }

        // 모든 LED OFF
        WriteGPIOValue(GPIO_PIN1, 0);
        WriteGPIOValue(GPIO_PIN2, 0);
        WriteGPIOValue(GPIO_PIN3, 0);

        // 선택 LED ON
        if (current_led == 0)
            WriteGPIOValue(GPIO_PIN1, 1);
        else if (current_led == 1)
            WriteGPIOValue(GPIO_PIN2, 1);
        else if (current_led == 2)
            WriteGPIOValue(GPIO_PIN3, 1);

        current_led = (current_led + 1) % 3;
    }

    // 아래 코드는 도달되지 않지만 안전하게 정리
    UnexportGPIO(GPIO_PIN1);
    UnexportGPIO(GPIO_PIN2);
    UnexportGPIO(GPIO_PIN3);
    close(timer_fd);

    return EXIT_SUCCESS;
}
