#pragma once
#include <opencv2/opencv.hpp>

extern int sobelX[3][3];

extern int sobelY[3][3];
void sobelFilter(const std::string& pathImg);