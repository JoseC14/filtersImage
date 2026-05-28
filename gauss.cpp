#include "gauss.hpp"

int gaussBase[3][3] = {
    {1, 2, 1},
    {2, 4, 2},
    {1, 2, 1}
};

int gaussMedium[5][5] = {
    { 1,  4,  6,  4,  1},
    { 4, 16, 24, 16,  4},
    { 6, 24, 36, 24,  6},
    { 4, 16, 24, 16,  4},
    { 1,  4,  6,  4,  1}
};

int gaussHigh[7][7] = {
    {  1,   6,  15,  20,  15,   6,   1},
    {  6,  36,  90, 120,  90,  36,   6},
    { 15,  90, 225, 300, 225,  90,  15},
    { 20, 120, 300, 400, 300, 120,  20},
    { 15,  90, 225, 300, 225,  90,  15},
    {  6,  36,  90, 120,  90,  36,   6},
    {  1,   6,  15,  20,  15,   6,   1}
};
void gaussFilter(const std::string& pathImg, const cv::Mat& kernel, int weight, const std::string& output) {
    cv::Mat img = cv::imread(pathImg, cv::IMREAD_COLOR);
    if (img.empty()) return;

    int height = img.rows;
    int width  = img.cols;
    int half   = kernel.rows / 2;

    cv::Mat blankImg = cv::Mat::zeros(height, width, CV_8UC3);

    for (int y = half; y < height - half; y++) {
        for (int x = half; x < width - half; x++) {
            long long b = 0, g = 0, r = 0;

            for (int k = -half; k <= half; k++) {
                for (int m = -half; m <= half; m++) {
                    cv::Vec3b pixel = img.at<cv::Vec3b>(y + k, x + m);
                    int w = kernel.at<int>(k + half, m + half);
                    b += pixel[0] * w;
                    g += pixel[1] * w;
                    r += pixel[2] * w;
                }
            }

            blankImg.at<cv::Vec3b>(y, x) = cv::Vec3b(b / weight, g / weight, r / weight);
        }
    }

    cv::imwrite("/output/"+output, blankImg);
}