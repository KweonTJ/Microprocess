#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define SYSFS_PWM_DIR "/sys/class/pwm/pwmchip0/"
#define PWM_CH "pwm0"

int exportPWM() {
    char buffer[64];
    FILE *file;

    snprintf(buffer, sizeof(buffer), SYSFS_PWM_DIR "export");
    file = fopen(buffer, "w");
    if (file == NULL) {
        perror("Export PWM failed");
        return -1;
    }

    fprintf(file, "%s", PWM_CH + 3);
    fclose(file);

    return 0;
}

int unexportPWM() {
    char buffer[64];
    FILE *file;

    snprintf(buffer, sizeof(buffer), SYSFS_PWM_DIR "unexport");
    file = fopen(buffer, "w");
    if (file == NULL) {
        perror("Unexport PWM failed");
        return -1;
    }

    fprintf(file, "%s", PWM_CH + 3);  // pwm0의 '0'만 전달
    fclose(file);

    return 0;
}

int setPWMProperties(unsigned int period, unsigned int duty_cycle) {
    char buffer[64];
    FILE *file;

    snprintf(buffer, sizeof(buffer), SYSFS_PWM_DIR PWM_CH "/period");
    file = fopen(buffer, "w");
    if (file == NULL) {
        perror("Set PWM Period failed");
        return -1;
    }
    fprintf(file, "%u", period);
    fclose(file);

    snprintf(buffer, sizeof(buffer), SYSFS_PWM_DIR PWM_CH "/duty_cycle");
    file = fopen(buffer, "w");
    if (file == NULL) {
        perror("Set PWM Duty Cycle failed");
        return -1;
    }
    fprintf(file, "%u", duty_cycle);
    fclose(file);

    return 0;
}

int enablePWM() {
    char buffer[64];
    FILE *file;

    snprintf(buffer, sizeof(buffer), SYSFS_PWM_DIR PWM_CH "/enable");
    file = fopen(buffer, "w");
    if (file == NULL) {
        perror("Enable PWM failed");
        return -1;
    }

    fprintf(file, "1");
    fclose(file);

    return 0;
}

int disablePWM() {
    char buffer[64];
    FILE *file;

    snprintf(buffer, sizeof(buffer), SYSFS_PWM_DIR PWM_CH "/enable");
    file = fopen(buffer, "w");
    if (file == NULL) {
        perror("Disable PWM failed");
        return -1;
    }

    fprintf(file, "0");
    fclose(file);

    return 0;
}

int main() {
    unsigned int period = 1000000;      // 1초 주기 (나노초 단위)
    unsigned int step = 10000;          // 듀티 조절 간격
    unsigned int increment = period / 100;  // 1% 증가

    if (exportPWM() != 0) {
        fprintf(stderr, "Failed to export PWM\n");
        return 1;
    }

    if (setPWMProperties(period, 0) != 0) {
        fprintf(stderr, "Failed to set PWM properties\n");
        unexportPWM();
        return 1;
    }

    if (enablePWM() != 0) {
        fprintf(stderr, "Failed to enable PWM\n");
        unexportPWM();
        return 1;
    }

    while (1) {
        for (unsigned int duty_cycle = 0; duty_cycle <= period; duty_cycle += increment) {
            setPWMProperties(period, duty_cycle);
            usleep(step);
        }
        for (unsigned int duty_cycle = period; duty_cycle > 0; duty_cycle -= increment) {
            setPWMProperties(period, duty_cycle);
            usleep(step);
        }
    }

    return 0;
}
