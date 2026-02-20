#include "../include/frame_diff.h"
#include <opencv2/imgproc.hpp>

FrameDifferencer::FrameDifferencer(int threshold_val, int min_contour_area,
                                   double learning_rate)
    : threshold_val_(threshold_val),
      min_area_(min_contour_area),
      learning_rate_(learning_rate)
{
    kernel_ = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(3,3));
}

void FrameDifferencer::setBackground(const cv::Mat& frame) {
    cv::Mat gray;
    if (frame.channels() == 3) cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
    else gray = frame.clone();
    gray.copyTo(background_);
}

cv::Mat FrameDifferencer::process(const cv::Mat& frame) {
    cv::Mat gray;
    if (frame.channels() == 3) cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
    else gray = frame;

    cv::Mat diff, mask;
    cv::absdiff(background_, gray, diff);

    cv::threshold(diff, mask, threshold_val_, 255, cv::THRESH_BINARY);

    cv::morphologyEx(mask, mask, cv::MORPH_OPEN, kernel_);
    cv::morphologyEx(mask, mask, cv::MORPH_CLOSE, kernel_);

    return mask;
}

std::vector<cv::Rect> FrameDifferencer::getRegions(const cv::Mat& mask) {
    std::vector<std::vector<cv::Point>> contours;
    std::vector<cv::Rect> boxes;
    cv::Mat tmp = mask.clone();
    std::vector<cv::Vec4i> hierarchy;
    cv::findContours(tmp, contours, hierarchy, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
    for (const auto& c : contours) {
        double area = cv::contourArea(c);
        if (area >= min_area_) {
            boxes.push_back(cv::boundingRect(c));
        }
    }
    return boxes;
}

void FrameDifferencer::updateBackground(const cv::Mat& frame) {
    if (learning_rate_ <= 0.0) return;
    cv::Mat gray;
    if (frame.channels() == 3) cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY);
    else gray = frame;

    if (background_.empty()) {
        gray.copyTo(background_);
        return;
    }

    // B = alpha * B + (1-alpha) * I  (alpha = learning_rate_)
    cv::addWeighted(background_, learning_rate_, gray, 1.0 - learning_rate_, 0.0, background_);
}
