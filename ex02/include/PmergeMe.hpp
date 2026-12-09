#pragma once

#include <cstddef>
#include <deque>
#include <vector>

struct Pair
{
	int	small;
	int	large;
	std::size_t id;
};

struct Element
{
	int value;
	size_t pairId;
};

struct ElementCompare
{
	bool operator()(const Element &element, int value) const
	{
		return element.value < value;
	}
};

class PmergeMe
{
	private:
		std::vector<int> _vec;
		std::deque<int>	_deq;

		PmergeMe(const PmergeMe &other);
		PmergeMe &operator=(const PmergeMe &other);

	// Methode
		void sortVector();
		void sortDeque();
	
	public:
		PmergeMe();
		~PmergeMe();
	
	// Methode
		void parseInput(int argc, char *argv[]);

		const std::vector<int> &getVector() const;
		const std::deque<int> &getDeque() const;
};
