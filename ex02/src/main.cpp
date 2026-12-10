
#include "../include/PmergeMe.hpp"
#include "../include/color.hpp"
#include <iostream>
#include <exception>

static void printVector(const std::vector<int> &vec)
{
    for (size_t i = 0; i < vec.size(); i++)
    {
        std::cout << vec[i];
        if (i + 1 < vec.size())
            std::cout << " ";
    }
    std::cout << std::endl;
}

int main(int argc, char **argv)
{
    try
    {
        PmergeMe sorter;
		double timeVec = 0.0;
		double timeDeq = 0.0;

        sorter.parseInput(argc, argv);

        std::cout << "Before: ";
        printVector(sorter.getVector());

        sorter.sort(timeVec, timeDeq);

        std::cout << "After:  ";
        printVector(sorter.getVector());

		std::cout << YELLOW << "Time to process a range of " << sorter.getVector().size()
				  << " elements with std::vector : " << RESET 
				  << GREEN << timeVec << " µs" << RESET
				  << std::endl;
		std::cout << YELLOW << "Time to process a range of " << sorter.getDeque().size()
				  << " elements with std::deque : " << RESET 
				  << GREEN << timeDeq << " µs" << RESET
				  << std::endl;
    }
    catch (const std::exception &e)
    {
        std::cerr << e.what() << std::endl;
        return 1;
    }
    return 0;
}
