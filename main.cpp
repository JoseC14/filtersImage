#include <iostream>
#include "sobel.hpp"
#include "gauss.hpp"
int main(int argc, char* argv[]) {



	cv::Mat k3(3, 3, CV_32S, &gaussBase[0][0]);
	cv::Mat k5(5, 5, CV_32S, &gaussMedium[0][0]);
	cv::Mat k7(7, 7, CV_32S, &gaussHigh[0][0]);

	gaussFilter(argv[1], k3,    16, "base.png");
	gaussFilter(argv[1], k5,   256, "medium.png");
	gaussFilter(argv[1], k7,  4096, "high.png");
	sobelFilter(argv[1]);

	std::cout << "End of the filtering" << std::endl;
	return 0;
}
