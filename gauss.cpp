#include "gauss.hpp"

int gaussBase[3][3] = {
	{1,2,1},
	{2,4,2},
	{1,2,1}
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
void gaussFilterBase(const std::string& pathImg) {

	int weight = 16;
	cv::Mat img = cv::imread(pathImg, cv::IMREAD_COLOR);
	if (img.empty()) {
		std::cout << "Could not read image" << std::endl;
		return;
	}
	int height = img.rows;
	int width = img.cols;

	cv::Mat blankImg = cv::Mat::zeros(height, width, CV_8UC3);
	for (int y = 1; y < height - 1; y++) {
		for (int x = 1; x < width - 1; x++) {
			int pixelBlue = 0;
			int pixelRed = 0;
			int pixelGreen = 0;
			for (int k = -1; k <= 1; k++) {
				for (int m = -1; m <= 1; m++) {
					int currentX = x + m;
					int currentY = y + k;
					cv::Vec3b pixel = img.at<cv::Vec3b>(currentY, currentX);
					pixelBlue = pixelBlue + (pixel[0] * (gaussBase[k + 1][m + 1]));
					pixelRed = pixelRed + (pixel[2] * (gaussBase[k + 1][m + 1]));
					pixelGreen = pixelGreen + (pixel[1] * (gaussBase[k + 1][m + 1]));

				}
			}

			blankImg.at<cv::Vec3b>(y, x) = cv::Vec3b(pixelBlue / weight,
													pixelGreen / weight,
													pixelRed / weight);

		}
	}

	cv::imwrite("/output/outputGaussBase.png", blankImg);
}

void gaussFilterMedium(const std::string& pathImg) {

	int weight = 256;
	cv::Mat img = cv::imread(pathImg, cv::IMREAD_COLOR);
	if (img.empty()) {
		std::cout << "Could not read image" << std::endl;
		return;
	}

	int height = img.rows;
	int width = img.cols;

	cv::Mat blankImg = cv::Mat::zeros(height, width, CV_8UC3);
	for (int y = 2; y < height - 2; y++) {
		for (int x = 2; x < width - 2; x++) {
			int pixelBlue = 0;
			int pixelRed = 0;
			int pixelGreen = 0;
			for (int k = -2; k <= 2; k++) {
				for (int m = -2; m <= 2; m++) {
					int currentX = x + m;
					int currentY = y + k;
					try {
						cv::Vec3b pixel = img.at<cv::Vec3b>(currentY, currentX);
						pixelBlue = pixelBlue + (pixel[0] * (gaussMedium[k + 2][m + 2]));
						pixelRed = pixelRed + (pixel[2] * (gaussMedium[k + 2][m + 2]));
						pixelGreen = pixelGreen + (pixel[1] * (gaussMedium[k + 2][m + 2]));
					}
					catch (...) {
						std::cout << "Deu pau" << std::endl;
					}

				}
			}

			blankImg.at<cv::Vec3b>(y, x) = cv::Vec3b(pixelBlue / weight,
				pixelGreen / weight,
				pixelRed / weight);

		}
	}

	cv::imwrite("/output/outputGaussMedium.png", blankImg);
}

void gaussFilterHigh(const std::string& pathImg) {

	int weight = 4096;
	cv::Mat img = cv::imread(pathImg, cv::IMREAD_COLOR);
	if (img.empty()) {
		std::cout << "Could not read image" << std::endl;
		return;
	}

	int height = img.rows;
	int width = img.cols;

	cv::Mat blankImg = cv::Mat::zeros(height, width, CV_8UC3);
	for (int y = 3; y < height - 3; y++) {
		for (int x = 3; x < width - 3; x++) {
			int pixelBlue = 0;
			int pixelRed = 0;
			int pixelGreen = 0;
			for (int k = -3; k <= 3; k++) {
				for (int m = -3; m <= 3; m++) {
					int currentX = x + m;
					int currentY = y + k;
					
					cv::Vec3b pixel = img.at<cv::Vec3b>(currentY, currentX);
					pixelBlue = pixelBlue + (pixel[0] * (gaussHigh[k + 3][m + 3]));
					pixelRed = pixelRed + (pixel[2] * (gaussHigh[k + 3][m + 3]));
					pixelGreen = pixelGreen + (pixel[1] * (gaussHigh[k + 3][m + 3]));
					
				}
			}

			blankImg.at<cv::Vec3b>(y, x) = cv::Vec3b(pixelBlue / weight,
				pixelGreen / weight,
				pixelRed / weight);

		}
	}

	cv::imwrite("/output/outputGaussHigh.png", blankImg);
}