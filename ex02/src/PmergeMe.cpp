#include "../include/PmergeMe.hpp"
#include "../include/color.hpp"
#include <algorithm>
#include <cctype>
#include <cerrno>
#include <cstddef>
#include <cstdlib>
#include <iterator>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

PmergeMe::PmergeMe() {}

PmergeMe::PmergeMe(const PmergeMe &other) : _vec(other._vec), _deq(other._deq) {}

PmergeMe &PmergeMe::operator=(const PmergeMe &other)
{
	if (this != &other)
	{
		this->_vec = other._vec;
		this->_deq = other._deq;
	}
	return *this;
}

PmergeMe::~PmergeMe() {}

void PmergeMe::parseInput(int argc, char **argv)
{
	if (argc < 2)
		throw std::runtime_error("Error: no input.");

	for (int i = 1; i < argc; i++)
	{
		if (*argv[i] == '\0')
			throw std::runtime_error("Error: invalid input.");
		for (int j = 0; argv[i][j]; j++)
		{
			if (!std::isdigit(static_cast<unsigned char>(argv[i][j])))
				throw std::runtime_error("Error: invalid input.");
		}
		errno = 0;
		char *endptr;
		long num = std::strtol(argv[i], &endptr, 10);
		
		if (errno == ERANGE || *endptr != '\0')
			throw std::runtime_error("Error: integer overflow.");
		
		if (num <= 0)
			throw std::runtime_error("Error: only positive integers.");
		
		if (num > std::numeric_limits<int>::max())
			throw std::runtime_error("Error: integer overflow.");
		
		this->_vec.push_back(num);
		this->_deq.push_back(num);
	}
}
/*static void makePairs(const std::vector<int> &sequence,
			std::vector<std::pair<int, int> > &pairs,
			int &oddElement, bool &hasOdd)
{
	size_t i = 0;
	hasOdd = (sequence.size() % 2 != 0);
	oddElement = 0;

	size_t limit = sequence.size();
	if (hasOdd)
	{
		oddElement = sequence.back();
		limit--;
	}
	while(i < limit)
	{
		int first = sequence[i];
		int second = sequence[i + 1];
		if (first > second)
			std::swap(first, second);
		pairs.push_back(std::make_pair(first, second));
		i += 2;
	}
}*/

static void makePairs(const std::vector<int> &sequence,
	std::vector<Pair>& pairs,
	int &oddElement,
	bool &hasOdd)
{
	size_t i = 0;
	size_t id = 1;

	hasOdd = (sequence.size() % 2 != 0);
	oddElement = 0;

	size_t limit = sequence.size();
	
	if (hasOdd)
	{
		oddElement = sequence.back();
		limit--;
	}

	while (i < limit)
	{
		Pair p;
		p.small = sequence[i];
		p.large = sequence[i + 1];
		if (p.small > p.large)
			std::swap(p.small, p.large);
		p.id = id++;
		pairs.push_back(p);
		i += 2;
	}
}

static void reorderPairs(std::vector<Pair>& pairs,
				const std::vector<int>& sortedLarges)
{
	std::vector<Pair> reordered;
	std::vector<bool> used(pairs.size(), false);

	for (size_t i = 0; i < sortedLarges.size(); i++)
	{
		for (size_t j = 0; j < pairs.size(); j++)
		{
			if (!used[j] && pairs[j].large == sortedLarges[i])
			{
				reordered.push_back(pairs[j]);
				used[j] = true;
				break;
			}
		}
	}
	pairs = reordered;
}

static void buildMainChain(const std::vector<Pair>& pairs,
				std::vector<Element>& mainChain)
{
	if (pairs.empty())
		return ;

	Element first;

	first.value = pairs[0].small;
	first.pairId = pairs[0].id;
	mainChain.push_back(first);

	for (size_t i = 0; i < pairs.size(); i++)
	{
		Element element;

		element.value = pairs[i].large;
		element.pairId = pairs[i].id;
		mainChain.push_back(element);
	}
}

static std::vector<size_t> makeInsertionOrder(size_t pairCount)
{
	std::vector<size_t> order;

	size_t previous = 1;
	size_t current = 3;

	while (previous < pairCount)
	{
		size_t upper = current;
		if (upper > pairCount)
			upper = pairCount;

		size_t i = upper;
		while (i > previous)
		{
			order.push_back(i);
			i--;
		}

		size_t next = current + 2 * previous;
		previous = current;
		current = next;
	}
	return order;
}

static void insertRemainingPairs(const std::vector<Pair> &pairs,
		std::vector<Element> &mainChain)
{
	std::vector<size_t> order = makeInsertionOrder(pairs.size());
	for (size_t i = 0; i < order.size(); i++)
	{
		size_t pairIndex = order[i] - 1;

		int small = pairs[pairIndex].small;
		size_t partnerId = pairs[pairIndex].id;

		std::vector<Element>::iterator partner = mainChain.begin();
		while (partner != mainChain.end())
		{
			if (partner->pairId == partnerId)
				break;
			++partner;
		}

		std::vector<Element>::iterator pos;

		pos = std::lower_bound(mainChain.begin(), partner, small, ElementCompare());
		Element element;

		element.value = small;
		element.pairId = partnerId;

		mainChain.insert(pos, element);
	}
}

static void insertOdd(int oddElement, std::vector<Element>& mainChain)
{
	std::vector<Element>::iterator pos;

	pos = std::lower_bound(mainChain.begin(), mainChain.end(), oddElement, ElementCompare());
	
	Element element;

	element.value = oddElement;
	element.pairId = 0;
	
	mainChain.insert(pos, element);
}

std::vector<int> fordJohnson(const std::vector<int>& sequence)
{
	if (sequence.size() <= 1)
		return sequence;

	std::vector<Pair> pairs;
	std::vector<int> larges;
	std::vector<Element> mainChain;

	int oddElement = 0;
	bool hasOdd = false;


	makePairs(sequence, pairs, oddElement, hasOdd);

	for(size_t i = 0; i < pairs.size(); i++)
		larges.push_back(pairs[i].large);

	std::vector<int> sortedLarges = fordJohnson(larges);
	reorderPairs(pairs, sortedLarges);
	buildMainChain(pairs, mainChain);
	insertRemainingPairs(pairs, mainChain);

	if (hasOdd)
		insertOdd(oddElement, mainChain);

	std::vector<int> result;
	for (size_t i = 0; i < mainChain.size(); i++)
		result.push_back(mainChain[i].value);
	
	return result;
}

void PmergeMe::sortVector()
{
	this->_vec = fordJohnson(this->_vec);
}
