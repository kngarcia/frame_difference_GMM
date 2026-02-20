#pragma once
#include <opencv2/opencv.hpp>
#include <vector>

class FrameDifferencer {
public:
    FrameDifferencer(int threshold_val, int min_contour_area,
                     double learning_rate = 0.0);

    void setBackground(const cv::Mat& frame);

    cv::Mat process(const cv::Mat& frame);

    std::vector<cv::Rect> getRegions(const cv::Mat& mask);

    void updateBackground(const cv::Mat& frame);

private:
    cv::Mat background_;       // Fondo en escala de grises
    int     threshold_val_;    // Umbral de binarizacion
    int     min_area_;         // Area minima de contorno valido
    double  learning_rate_;    // Alpha para actualizacion
    cv::Mat kernel_;           // Kernel morfologico
};
