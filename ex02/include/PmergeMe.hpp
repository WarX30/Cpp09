#pragma once

#include <iostream>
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
	std::size_t pairId;
};

template <typename T>
struct ContainerTraits;

template <>
struct ContainerTraits<std::vector<int> >
{
    typedef std::vector<Pair> PairContainer;
    typedef std::vector<int> IntContainer;
    typedef std::vector<Element> Chain;
	typedef std::vector<std::size_t> IndexContainer;
	typedef std::vector<bool> UsedContainer;
};

template <>
struct ContainerTraits<std::deque<int> >
{
    typedef std::deque<Pair> PairContainer;
    typedef std::deque<int> IntContainer;
    typedef std::deque<Element> Chain;
	typedef std::deque<std::size_t> IndexContainer;
	typedef std::deque<bool> UsedContainer;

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
		void sort(double &timeVec, double &timeDeq);

		const std::vector<int> &getVector() const;
		const std::deque<int> &getDeque() const;
};
