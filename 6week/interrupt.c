#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <signal.h>
#include <poll.h>

#define GPIO_PIN_BUTTON "89"
#define GPIO_PATH_BUTTON "/sys/class/gpio/gpio" GPIO_PIN_BUTTON "/"
#define EXPORT_PATH_BUTTON "/sys/class/gpio/export"
#define UNEXPORT_PATH_BUTTON "/sys/class/gpio/unexport"

#define GPIO_PIN_LED "84"
#define GPIO_PATH_LED "/sys/class/gpio/gpio" GPIO_PIN_LED "/"
#define EXPORT_PATH_LED "/sys/class/gpio/export"
#define UNEXPORT_PATH_LED "/sys/class/gpio/unexport"

volatile int button_pressed = 0;

void InitGPIO(const char *pin, const char *direction) {
    int fd;
    char path[128];
    fd = open(EXPORT_PATH_BUTTON, O_WRONLY);
    if (fd == -1) {
        perror("Failed to export GPIO");
        exit(EXIT_FAILURE);
    }
    write(fd, pin, strlen(pin));
    close(fd);

    snprintf(path, sizeof(path), "/sys/class/gpio/gpio%s/direction", pin);
    fd = open(path, O_WRONLY);
    if (fd == -1) {
        perror("Failed to set GPIO direction");
        exit(EXIT_FAILURE);
    }
    write(fd, direction, strlen(direction));
    close(fd);
    if (strcmp(direction, "in") == 0) {
        snprintf(path, sizeof(path), "/sys/class/gpio/gpio%s/edge", pin);
        fd = open(path, O_WRONLY);
        if(fd == -1){
            perror("Failed to set GPIO edge");
            exit(EXIT_FAILURE);
        }
        write(fd, "rising", 6);
        close(fd);
    }
}

void SetGPIOValue(const char *pin, int value) {
    char path[128];
    snprintf(path, sizeof(path), "/sys/class/gpio/gpio%s/value", pin);
    FILE *file = fopen(path, "w");
    if (!file) {
        perror("Failed to set GPIO value");
        exit(EXIT_FAILURE);
    }
    fprintf(file, "%d", value);
    fclose(file);
}

void Sigusr1Handler(int signum) {
    button_pressed = 1;
}

int main(int argc, char* argv[]) {
    struct pollfd fdset[1];
    int button_fd;
    char buf[64];
    int count = 0;

    InitGPIO(GPIO_PIN_BUTTON, "in");
    InitGPIO(GPIO_PIN_LED, "out");

    signal(SIGUSR1, Sigusr1Handler);
    button_fd=open(GPIO_PATH_BUTTON "value",O_RDONLY | O_NONBLOCK);

    if (button_fd == -1) {
        perror("Failed to open GPIO value file");
        exit(EXIT_FAILURE);
    }

    printf("Waiting for button events...\n");

    while (1) {
        if (!button_pressed) {
            printf("Count: %d\n", count++);
            sleep(1);
        } else {
            printf("Button Pressed! LED ON for 3 seconds.\n");
            SetGPIOValue(GPIO_PIN_LED, 1);
            sleep(3);
            SetGPIOValue(GPIO_PIN_LED, 0);
            button_pressed = 0;
        }

        memset(fdset, 0, sizeof(fdset));
        fdset[0].fd = button_fd;
        fdset[0].events = POLLPRI;
        int ret = poll(fdset, 1, 0);
        if (ret > 0 && (fdset[0].revents & POLLPRI)) {
            lseek(button_fd, 0, SEEK_SET);
            if (read(button_fd, buf, sizeof(buf)) == -1) {
                perror("Read Error");
                continue;
            }
            if (buf[0] == '1') {
                kill(getpid(), SIGUSR1);
            }
        }
    }
    close(button_fd);
    return EXIT_SUCCESS;    
}

