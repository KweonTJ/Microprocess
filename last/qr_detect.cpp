// #include <opencv2/opencv.hpp>
// #include <opencv2/objdetect.hpp>
// #include <iostream>
// #include <string>
// #include <vector>
// //#include <fstream>
// using namespace cv;
// using namespace std;
// // 실습 자료[4, p.10]의 openCamera 함수와 동일한 방식
// VideoCapture openCamera(int deviceID) {
//     VideoCapture capture(deviceID, CAP_V4L2);
//     if (!capture.isOpened()) {
//         cerr << "Error: Could not open video device " << deviceID << "." << endl;
//     }
//     return capture;
// }
// int main() {
//     // 실습 코드와 동일하게 deviceID1 = 1 사용
//     int deviceID1 = 1;
//     VideoCapture capture1 = openCamera(deviceID1);
//     if (!capture1.isOpened()) {
//         cerr << "/dev/video1 not available." << endl;
//         return -1;
//     }
//     // 실습 자료[4, p.11]와 동일한 해상도 설정
//     capture1.set(CAP_PROP_FRAME_WIDTH, 640);
//     capture1.set(CAP_PROP_FRAME_HEIGHT, 480);
//     cout << "/dev/video1 camera opened successfully." << endl;
//     // QR 코드 감지기 초기화
//     QRCodeDetector qrDecoder;
//     string last;
//     int missing_cnt = 0;
//     const int MISSING_RESET = 5;
//     int detectCount = 0;
//     const int MAX_DETECT = 50;
//     while (true)
//     {
//         Mat frame;
//         capture1 >> frame;
//         if (frame.empty()) break;
//         vector<Point> points;
//         string decoded = qrDecoder.detectAndDecode(frame, points);
//         /* ───── QR 코드가 보이는 경우 ───── */
//         if (!decoded.empty())
//         {
//             missing_cnt = 0;                        // QR이 보였으니 리셋
//             if (decoded != last)                    // 새 문자열일 때만
//             {
//                 cout << decoded << '\n';
//                 last = decoded;
//                 ++detectCount;
//                 /* 윤곽선 그리기 */
//                 if (points.size() >= 4)
//                     for (size_t i = 0; i < points.size(); ++i)
//                         line(frame, points[i],
//                              points[(i + 1) % points.size()],
//                              Scalar(0, 255, 0), 3);
//                 if (detectCount >= MAX_DETECT)
//                 {
//                     imshow("QR Code Detection", frame);
//                     waitKey(500);
//                     break;
//                 }
//             }
//         }
//         /* ───── QR 코드가 안 보이는 경우 ───── */
//         else
//         {
//             if (++missing_cnt >= MISSING_RESET)
//                 last.clear();                       // 연속 MISSING_RESET 프레임 후 초기화
//         }
//     imshow("QR Code Detection", frame);
//     if (waitKey(30) >= 0) break;
// }
//     // 실습 코드와 동일한 정리 과정
//     capture1.release();
//     destroyAllWindows();
//     cout << "/dev/video1 closed." << endl;
//     return 0;
// }

#include <opencv2/opencv.hpp>
#include <opencv2/objdetect.hpp>
#include <iostream>
#include <string>
#include <vector>
#include <cctype>               // isdigit

using namespace cv;
using namespace std;

/* 카메라 열기 */
VideoCapture openCamera(int id) {
    VideoCapture cap(id, CAP_V4L2);
    if (!cap.isOpened())
        cerr << "Error: Could not open video device " << id << ".\n";
    return cap;
}

int main() {
    VideoCapture cam = openCamera(1);              // /dev/video1
    if (!cam.isOpened()) return -1;
    cam.set(CAP_PROP_FRAME_WIDTH, 640);
    cam.set(CAP_PROP_FRAME_HEIGHT,480);
    cout << "/dev/video1 camera opened successfully.\n";

    QRCodeDetector qr;
    string last; int miss = 0, count = 0;
    const int MISS_RESET = 5, MAX_DETECT = 50;

    while (true) {
        Mat frame;  cam >> frame;
        if (frame.empty()) break;

        vector<Point> pts;
        string decoded = qr.detectAndDecode(frame, pts);

        if (!decoded.empty()) {
            /* 숫자만 포함되어 있는지 검사 */
            if (!all_of(decoded.begin(), decoded.end(),
                        [](char c){ return isdigit(c); }))
                continue;                       // 숫자 외 문자 → 무시

            miss = 0;
            if (decoded != last) {
                cout << decoded << '\n';        // 숫자만 출력
                last = decoded;
                if (++count >= MAX_DETECT) {
                    imshow("QR Detect", frame); waitKey(500); break;
                }

                if (pts.size() >= 4)
                    for (size_t i = 0; i < pts.size(); ++i)
                        line(frame, pts[i], pts[(i+1)%pts.size()],
                             Scalar(0,255,0), 3);
            }
        } else if (++miss >= MISS_RESET) {
            last.clear();
        }

        imshow("QR Detect", frame);
        if (waitKey(30) >= 0) break;            // 아무 키로 종료
    }

    cam.release();
    destroyAllWindows();
    cout << "/dev/video1 closed.\n";
    return 0;
}
