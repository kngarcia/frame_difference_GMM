#include <opencv2/opencv.hpp>
#include <iostream>
#include "../include/frame_diff.h"

int main(int argc, char** argv) {
    std::string source;
    if (argc > 1) source = argv[1];
    else source = "0"; // use camera if no file provided

    cv::VideoCapture cap;
    if (source == "0") cap.open(0);
    else cap.open(source);

    if (!cap.isOpened()) {
        std::cerr << "Error opening video source: " << source << std::endl;
        return -1;
    }

    cv::Mat frame;
    if (!cap.read(frame) || frame.empty()) {
        std::cerr << "Cannot read first frame" << std::endl;
        return -1;
    }

    FrameDifferencer fd(30, 500, 0.01);
    fd.setBackground(frame);

    while (true) {
        if (!cap.read(frame) || frame.empty()) break;

        cv::Mat mask = fd.process(frame);
        auto boxes = fd.getRegions(mask);

        for (const auto& r : boxes) {
            cv::rectangle(frame, r, cv::Scalar(0,255,0), 2);
        }

        cv::imshow("Frame", frame);
        cv::imshow("Mask", mask);

        int key = cv::waitKey(30);
        if (key == 27) break; // ESC

        fd.updateBackground(frame);
    }

    cap.release();
    cv::destroyAllWindows();
    return 0;
}
