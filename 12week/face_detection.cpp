#include <opencv2/opencv.hpp>
#include <opencv2/objdetect.hpp>
#include <iostream>

using namespace cv;
using namespace std;

int main() {
    // 1) 카메라 열기 (device 1)
    VideoCapture capture(1, CAP_V4L2);
    if (!capture.isOpened()) {
        cerr << "Error opening video capture" << endl;
        return -1;
    }
    capture.set(CAP_PROP_FRAME_WIDTH, 640);
    capture.set(CAP_PROP_FRAME_HEIGHT, 480);

    // 2) CascadeClassifier 로드
    CascadeClassifier face_cascade, eye_cascade;
    string face_cascade_name = "/usr/share/opencv4/haarcascades/haarcascade_frontalface_alt.xml";
    string eye_cascade_name  = "/usr/share/opencv4/haarcascades/haarcascade_eye_tree_eyeglasses.xml";

    if (!face_cascade.load(face_cascade_name)) {
        cerr << "Error loading face cascade" << endl;
        return -1;
    }
    if (!eye_cascade.load(eye_cascade_name)) {
        cerr << "Error loading eye cascade" << endl;
        return -1;
    }

    Mat frame, gray;
    while (true) {
        // 3) 프레임 캡처
        capture >> frame;
        if (frame.empty()) {
            cerr << "No captured frame -- Break!" << endl;
            break;
        }

        // 4) 그레이스케일 & 히스토그램 평활화
        cvtColor(frame, gray, COLOR_BGR2GRAY);
        equalizeHist(gray, gray);

        // 5) 얼굴 / 눈 검출
        vector<Rect> faces, eyes;
        face_cascade.detectMultiScale(gray, faces, 1.1, 5, 0, Size(30, 30));
        eye_cascade. detectMultiScale(gray, eyes, 1.1, 5, 0, Size(20, 20));

        // 6) 검출 결과 그리기
        for (size_t i = 0; i < faces.size(); i++)
            rectangle(frame, faces[i], Scalar(255,255,255), 2, LINE_4);
        for (size_t i = 0; i < eyes.size();  i++)
            rectangle(frame, eyes[i],  Scalar(0,0,255),     2, LINE_4);

        imshow("original", frame);
        if (waitKey(1) == 'q')
            break;
    }

    capture.release();
    destroyAllWindows();
    return 0;
}
