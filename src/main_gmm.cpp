#include <opencv2/opencv.hpp>
#include <iostream>
#include "../include/gmm_segmenter.h"

int main(int argc, char** argv) {
    std::string source = (argc > 1) ? argv[1] : "0";
    cv::VideoCapture cap;
    if (source == "0") cap.open(0);
    else cap.open(source);

    if (!cap.isOpened()) {
        std::cerr << "Error opening video source for GMM: " << source << std::endl;
        return -1;
    }

    GMMSegmenter::Config cfg;
    GMMSegmenter segmenter(cfg);

    cv::Mat frame;
    while (true) {
        if (!cap.read(frame) || frame.empty()) break;

        cv::Mat mask = segmenter.apply(frame);
        auto boxes = segmenter.getRegions(mask);

        for (const auto& r : boxes) cv::rectangle(frame, r, cv::Scalar(0,255,0), 2);

        cv::imshow("GMM Frame", frame);
        cv::imshow("GMM Mask", mask);

        cv::Mat bg = segmenter.getBackground();
        if (!bg.empty()) cv::imshow("GMM Background", bg);

        int key = cv::waitKey(30);
        if (key == 27) break; // ESC
    }

    cap.release();
    cv::destroyAllWindows();
    return 0;
}
