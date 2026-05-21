#include <iostream>
#include "sobel.hpp"
#include "gauss.hpp"
int main(int argc, char* argv[]) {

	sobelFilter(argv[1]);
	gaussFilterBase(argv[1]);
	gaussFilterMedium(argv[1]);
	gaussFilterHigh(argv[1]);

	std::cout << "End of the filtering" << std::endl;
	return 0;
}
