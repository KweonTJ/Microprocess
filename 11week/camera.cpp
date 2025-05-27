#include <opencv2/opencv.hpp>
#include <iostream>

cv::VideoCapture openCamera(int deviceID) {
    cv::VideoCapture capture(deviceID, cv::CAP_V4L2);
    if (!capture.isOpened()) {
        std::cerr << "Error: Could not open video device" << deviceID << "." <<std::endl;
    }
    return capture;
}

int main() {
    int deviceID1 = 1;

    cv::VideoCapture capture1 = openCamera(deviceID1);
    if (!capture1.isOpened()) {
        std::cerr << "/dev/video1 not available." << std::endl;
        return -1;
    }

    while (true) {
        cv::Mat frame;
        capture1 >> frame;
        if (frame.empty()) {
            std::cerr << "Error: Failed to capture image from /dev/video1." << std::endl;
            break;
        }

        cv::imshow("Webcam1 - /dev/video1", frame);
        if (cv::waitKey(30) >= 0) {
            break;
        }
    }

    capture1.release();
    cv::destroyAllWindows();
    std::cout << "/dev/video1 closed." << std::endl;

    return 0;
}