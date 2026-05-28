#pragma once
#include <opencv2/opencv.hpp>
extern int gaussBase[3][3];
extern int gaussMedium[5][5];
extern int gaussHigh[7][7];


void gaussFilter(const std::string& pathImg, const cv::Mat& kernel, int weight, const std::string& output);