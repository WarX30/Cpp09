#include "../include/PmergeMe.hpp"
#include "../include/color.hpp"
#include <algorithm>
#include <cctype>
#include <cerrno>
#include <cstddef>
#include <cstdlib>
#include <ctime>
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

template <typename Sequence, typename PairContainer>
static void makePairs(const  Sequence& sequence,
	PairContainer& pairs,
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

template <typename PairContainer, typename Sequence, typename UsedContainer>
static void reorderPairs(PairContainer& pairs,
				const Sequence& sortedLarges)
{
	PairContainer reordered;
	UsedContainer used(pairs.size(), false);

	for (size_t i = 0; i < sortedLarges.size(); i++)
	{
		bool found = false;
		for (size_t j = 0; j < pairs.size(); j++)
		{
			if (!used[j] && pairs[j].large == sortedLarges[i])
			{
				reordered.push_back(pairs[j]);
				used[j] = true;
				found = true;
				break;
			}
		}
		if (!found)
			throw std::runtime_error("Error: pair association failed.");
	}
	if (reordered.size() != pairs.size())
		throw std::runtime_error("Error: incomplete pair ordering.");

	pairs = reordered;
}

template <typename PairContainer, typename Chain>
static void buildMainChain(const PairContainer& pairs,
				Chain& mainChain)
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

template <typename OrderContainer>
static OrderContainer makeInsertionOrder(size_t pairCount)
{
	OrderContainer order;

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
		
		if (previous > (std::numeric_limits<size_t>::max() - current) / 2)
			break;

		size_t next = current + 2 * previous;
		previous = current;
		current = next;
	}
	return order;
}

template <typename PairContainer, typename Chain, typename OrderContainer>
static void insertRemainingPairs(const PairContainer& pairs,
		Chain& mainChain)
{
	size_t pairCount = pairs.size();

	OrderContainer order = makeInsertionOrder<OrderContainer>(pairCount);

	for (size_t i = 0; i < order.size(); i++)
	{
		size_t pairIndex = order[i] - 1;

		int small = pairs[pairIndex].small;
		size_t partnerId = pairs[pairIndex].id;

		typename Chain::iterator partner = mainChain.begin();

		while (partner != mainChain.end())
		{
			if (partner->pairId == partnerId)
				break;
			++partner;
		}
		if (partner == mainChain.end())
			throw std::runtime_error("Error: partner not found.");

		typename Chain::iterator pos;

		pos = std::lower_bound(mainChain.begin(), partner, small, ElementCompare());

		Element element;
		element.value = small;
		element.pairId = partnerId;

		mainChain.insert(pos, element);
	}
}

template <typename Chain>
static void insertOdd(int oddElement, Chain& mainChain)
{
	typename Chain::iterator pos;

	pos = std::lower_bound(mainChain.begin(), mainChain.end(), oddElement, ElementCompare());
	
	Element element;

	element.value = oddElement;
	element.pairId = 0;
	
	mainChain.insert(pos, element);
}

template <typename Container>
Container fordJohnson(const Container& sequence)
{
	if (sequence.size() <= 1)
		return sequence;

	typedef ContainerTraits<Container> Traits;
	
	typename Traits::PairContainer pairs;
	typename Traits::IntContainer larges;
	typename Traits::Chain mainChain;

	int oddElement = 0;
	bool hasOdd = false;


	makePairs(sequence, pairs, oddElement, hasOdd);

	for(size_t i = 0; i < pairs.size(); i++)
		larges.push_back(pairs[i].large);

	typename Traits::IntContainer sortedLarges = fordJohnson(larges);
	reorderPairs<typename Traits::PairContainer,
			     typename Traits::IntContainer,
				 typename Traits::UsedContainer>(pairs, sortedLarges);
	buildMainChain(pairs, mainChain);
	insertRemainingPairs<typename Traits::PairContainer,
						 typename Traits::Chain,
						 typename Traits::IndexContainer>(pairs, mainChain);

	if (hasOdd)
		insertOdd(oddElement, mainChain);

	typename Traits::IntContainer result;
	for (size_t i = 0; i < mainChain.size(); i++)
		result.push_back(mainChain[i].value);
	
	return result;
}

void PmergeMe::sortVector()
{
	this->_vec = fordJohnson(this->_vec);
}

void PmergeMe::sortDeque()
{
	this->_deq = fordJohnson(this->_deq);
}

void PmergeMe::sort(double &timeVec, double &timeDeq)
{
	// Time to tri Vector
	clock_t	startVec = clock();
	this->sortVector();
	clock_t endVec = clock();
	timeVec = static_cast<double>(endVec - startVec) / CLOCKS_PER_SEC * 1000000.0;

	// Time to tri Deque
	clock_t	startDeq = clock();
	this->sortDeque();
	clock_t endDeq = clock();
	timeDeq = static_cast<double>(endDeq - startDeq) / CLOCKS_PER_SEC * 1000000.0;
}

const std::vector<int> &PmergeMe::getVector() const
{
	return this->_vec;
}

const std::deque<int> &PmergeMe::getDeque() const
{
	return this->_deq;
}
