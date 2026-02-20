#include "../include/gmm_segmenter.h"
#include <opencv2/video.hpp>
#include <opencv2/imgproc.hpp>

GMMSegmenter::GMMSegmenter(const Config& cfg)
	: cfg_(cfg)
{
	pMOG2_ = cv::createBackgroundSubtractorMOG2(cfg_.history, cfg_.var_threshold, cfg_.detect_shadows);
	kernel_open_ = cv::getStructuringElement(cv::MORPH_ELLIPSE, cv::Size(cfg_.morph_open_k, cfg_.morph_open_k));
	kernel_close_ = cv::getStructuringElement(cv::MORPH_ELLIPSE, cv::Size(cfg_.morph_close_k, cfg_.morph_close_k));
}

cv::Mat GMMSegmenter::apply(const cv::Mat& frame) {
	cv::Mat fgmask;
	pMOG2_->apply(frame, fgmask, -1); // learningRate = automatic

	// Remove shadows (127) -> threshold at 200 keeps only foreground (255)
	cv::Mat clean;
	cv::threshold(fgmask, clean, 200, 255, cv::THRESH_BINARY);

	// Morphological operations to clean mask
	if (!kernel_open_.empty()) cv::morphologyEx(clean, clean, cv::MORPH_OPEN, kernel_open_);
	if (!kernel_close_.empty()) cv::morphologyEx(clean, clean, cv::MORPH_CLOSE, kernel_close_);

	return clean;
}

std::vector<cv::Rect> GMMSegmenter::getRegions(const cv::Mat& mask) const {
	std::vector<std::vector<cv::Point>> contours;
	std::vector<cv::Rect> boxes;
	cv::Mat tmp = mask.clone();
	std::vector<cv::Vec4i> hierarchy;
	cv::findContours(tmp, contours, hierarchy, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);
	for (const auto& c : contours) {
		double area = cv::contourArea(c);
		if (area >= cfg_.min_area) boxes.push_back(cv::boundingRect(c));
	}
	return boxes;
}

cv::Mat GMMSegmenter::getBackground() const {
	cv::Mat bg;
	pMOG2_->getBackgroundImage(bg);
	return bg;
}
