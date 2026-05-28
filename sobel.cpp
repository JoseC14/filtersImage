#include "sobel.hpp"

int sobelX[3][3] = { {-1,0,1},
					{-2,0,2},
					{-1,0,1} };


int sobelY[3][3] = { {1,2,1},
					{0,0,0},
					{-1,-2,-1} };
					
void sobelFilter(const std::string& pathImg) {

	cv::Mat img = cv::imread(pathImg, cv::IMREAD_GRAYSCALE);
	if (img.empty()) {
		std::cout << "Could not read image" << std::endl;
		return;
	}
	

	int height = img.rows;
	int width = img.cols;

	

	
	cv::Mat blankImg = cv::Mat::zeros(height, width, CV_8UC1);
	for (int y = 1; y < height - 2; y++) {
		for (int x = 1; x < width - 2; x++) {
			int pixelX = 0;
			int pixelY = 0;

			for (int k = -1; k <= 1; k++) {
				for (int m = -1; m <= 1; m++) {
					int currentX = x + m;
					int currentY = y + k;
					cv::Vec3b pixel = img.at<uchar>(currentY, currentX);
					pixelX = pixelX + (pixel[0] * sobelX[k + 1][ m + 1]);
					pixelY = pixelY + (pixel[0] * sobelY[k + 1][m + 1]);
				}
			}

			int magnitude = std::abs(pixelX) + std::abs(pixelY);
			if (magnitude > 255) {
				blankImg.at<uchar>(y, x) = 255;
			}
			else if (magnitude < 0) {
				blankImg.at<uchar>(y, x) = 0;
			}
			else {
					blankImg.at<uchar>(y, x) = magnitude;
			}

		}
	}
	cv::imwrite("/output/outputSobel.png", blankImg);

}