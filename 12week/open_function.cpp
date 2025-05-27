#include <opencv2/opencv.hpp>
#include <iostream>

int main() {
    // 1) 이미지 읽기
    std::string imagePath = "/home/root/test.png";
    cv::Mat frame = cv::imread(imagePath);
    if (frame.empty()) {
        std::cerr << "Error: Could not open or find the image." << std::endl;
        return -1;
    }

    // 2) 크기 변경
    cv::Mat resizedFrame;
    cv::resize(frame, resizedFrame, cv::Size(640, 480));
    cv::imshow("Image", resizedFrame);

    // 3) 그레이스케일 변환
    cv::Mat grayFrame;
    cv::cvtColor(resizedFrame, grayFrame, cv::COLOR_BGR2GRAY);
    cv::imshow("Grayscale", grayFrame);

    // 4) 90도 시계방향 회전
    cv::Mat rotatedFrame;
    cv::rotate(resizedFrame, rotatedFrame, cv::ROTATE_90_CLOCKWISE);
    cv::imshow("Rotated", rotatedFrame);

    // 5) 상하 반전
    cv::Mat flippedFrame;
    cv::flip(resizedFrame, flippedFrame, 0);
    cv::imshow("Flipped", flippedFrame);

    // 6) 가우시안 블러
    cv::Mat blurredFrame;
    cv::GaussianBlur(resizedFrame, blurredFrame, cv::Size(15, 15), 0);
    cv::imshow("Gaussian Blur", blurredFrame);

    // 종료 대기 및 윈도우 해제
    cv::waitKey(0);
    cv::destroyAllWindows();
    std::cout << "Image processing completed." << std::endl;

    return 0;
}
