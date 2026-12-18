# Microprocessor

C/C++와 Linux 기반 하드웨어 인터페이스를 활용하여 GPIO, 주변장치 통신, 센서 및 액추에이터 제어를 실습하고, OpenCV 기반 영상 처리와 QR 코드 인식을 구현한 임베디드 시스템 실습 프로젝트입니다.

## 1. Project Overview

- **목적:** 마이크로프로세서 기반 하드웨어 제어 및 임베디드 응용 프로그래밍 실습
- **개발 언어:** C, C++
- **주요 기술:** Linux GPIO, PWM, I2C, UART, OpenCV, V4L2
- **주요 장치:** LED, 버튼, LCD, 부저, HC-SR04 초음파 센서, DC 모터, 카메라
- **실행 환경:** Linux 기반 임베디드 시스템

## 2. Key Features

- **GPIO & Interrupt**
  - GPIO 기반 LED 출력 및 버튼 입력
  - `poll`과 시그널 기반 버튼 이벤트 처리
  - `timerfd` 기반 주기적 LED 제어
- **Peripheral Communication**
  - I2C 기반 LCD 초기화 및 문자 출력
  - UART 기반 직렬 통신 송수신 실습
- **Sensor & Actuator Control**
  - 초음파 센서의 Echo 펄스 폭 기반 거리 측정
  - GPIO 기반 부저 제어
  - PWM 듀티비 기반 LED 밝기 및 DC 모터 출력 제어
- **Computer Vision**
  - OpenCV 및 V4L2 기반 실시간 카메라 영상 입력
  - 이미지 전처리 및 Haar Cascade 기반 얼굴·눈 검출
  - 숫자 QR 코드 인식 및 중복 출력 방지 로직

## 3. Source Code

### Basic Programming & GPIO

- [`4week/`](4week/): C 언어 기본 입출력 실습
- [`gpio/`](gpio/): 콘솔 입력을 활용한 RGB LED 개별 제어
- [`gpio_led/`](gpio_led/): GPIO 기반 LED 점멸 제어
- [`gpio_button/`](gpio_button/): 버튼 입력 및 입력 횟수 측정
- [`gpio_lb/`](gpio_lb/): 버튼 입력과 LED 출력 연동

### Interrupt & Timer

- [`6week/interrupt.c`](6week/interrupt.c): GPIO 버튼 이벤트 및 시그널 처리
- [`6week/timer.c`](6week/timer.c): Linux 타이머 기반 순차 LED 제어

### Peripheral Communication

- [`8week/i2c_lcd.c`](8week/i2c_lcd.c): I2C 기반 LCD 제어
- [`8week/uart_transmitter.c`](8week/uart_transmitter.c): UART 데이터 송신
- [`8week/uart_receiver.c`](8week/uart_receiver.c): UART 데이터 수신 실습

### Sensor & Actuator Control

- [`9week/buzzer.c`](9week/buzzer.c): GPIO 기반 부저 제어
- [`9week/ultrasonic.c`](9week/ultrasonic.c): HC-SR04 초음파 센서 거리 측정
- [`10week/pwm_led.c`](10week/pwm_led.c): PWM 기반 LED 밝기 조절
- [`10week/pwm_dc_moter.c`](10week/pwm_dc_moter.c): PWM 기반 DC 모터 출력 제어

### Computer Vision

- [`11week/camera.cpp`](11week/camera.cpp): V4L2 기반 실시간 카메라 영상 출력
- [`12week/open_function.cpp`](12week/open_function.cpp): 이미지 크기 변환, Grayscale, 회전, 반전 및 Gaussian Blur
- [`12week/face_detection.cpp`](12week/face_detection.cpp): Haar Cascade 기반 얼굴 및 눈 검출
- [`last/qr_detect.cpp`](last/qr_detect.cpp): 실시간 숫자 QR 코드 인식 및 중복 출력 제어

## 4. Development Notes

- GPIO 및 PWM 실습에는 해당 sysfs 인터페이스를 지원하는 Linux 환경과 장치 접근 권한 필요
- GPIO 핀 번호, PWM 채널, I2C·UART 장치 경로는 실습 보드 환경에 맞게 설정 필요
- 영상 처리 실습에는 OpenCV 및 V4L2 호환 카메라 필요
- 얼굴 및 눈 검출에는 Haar Cascade XML 모델 파일 필요
- 기존 실습용 코드 및 빌드 결과물을 포함하며, 일부 소스코드는 컴파일 오류나 장치 입출력 처리 수정이 필요할 수 있음
