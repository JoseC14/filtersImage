#pragma once
#include <opencv2/opencv.hpp>
extern int gaussBase[3][3];
extern int gaussMedium[5][5];
extern int gaussHigh[7][7];

void gaussFilterBase(const std::string& pathImg);
void gaussFilterMedium(const std::string& pathImg);
void gaussFilterHigh(const std::string& pathImg);