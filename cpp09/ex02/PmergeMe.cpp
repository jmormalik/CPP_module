#include "PmergeMe.hpp"

PmergeMe::PmergeMe() {}

PmergeMe::~PmergeMe() {}

PmergeMe::PmergeMe(const PmergeMe & obj) : _input(obj._input) {}

PmergeMe & PmergeMe::operator=(const PmergeMe & obj)
{
	if (this != &obj)
		_input = obj._input;
	return *this;
}

void PmergeMe::parse(int ac, char **av)
{
	for (int i = 1; i < ac; i++)
	{
		std::string tok(av[i]);
		if (tok.empty())
			throw std::runtime_error("Error");
		for (size_t j = 0; j < tok.size(); j++)
			if (!std::isdigit(static_cast<unsigned char>(tok[j])))
				throw std::runtime_error("Error");
		char *end = 0;
		long val = std::strtol(tok.c_str(), &end, 10);
		if (*end != '\0' || val <= 0 || val > INT_MAX)
			throw std::runtime_error("Error");
		_input.push_back(static_cast<int>(val));
	}
	if (_input.empty())
		throw std::runtime_error("Error");
}

std::vector<size_t> PmergeMe::jacobsthalOrder(size_t m)
{
	std::vector<size_t> order;
	size_t jPrev = 1;
	size_t jCur = 1;
	size_t prevBound = 0;

	while (prevBound < m)
	{
		size_t bound = jCur;
		if (bound > m)
			bound = m;
		for (size_t i = bound; i > prevBound; i--)
			order.push_back(i - 1);
		prevBound = jCur;
		size_t jNext = jCur + 2 * jPrev;
		jPrev = jCur;
		jCur = jNext;
	}
	return order;
}

std::vector<size_t> PmergeMe::fjOrderVector(const std::vector<std::pair<int, int> > & a)
{
	size_t n = a.size();
	std::vector<size_t> result;
	if (n <= 1)
	{
		for (size_t i = 0; i < n; i++)
			result.push_back(i);
		return result;
	}

	bool odd = (n % 2 == 1);
	size_t stragglerIdx = 0;
	if (odd)
		stragglerIdx = n - 1;

	std::vector<size_t> winnersIdx;
	std::vector<size_t> losersIdx;
	size_t limit = n;
	if (odd)
		limit = n - 1;
	for (size_t i = 0; i < limit; i += 2)
	{
		if (a[i].second > a[i + 1].second)
		{
			winnersIdx.push_back(i);
			losersIdx.push_back(i + 1);
		}
		else
		{
			winnersIdx.push_back(i + 1);
			losersIdx.push_back(i);
		}
	}

	std::vector<std::pair<int, int> > winnerVals;
	for (size_t c = 0; c < winnersIdx.size(); c++)
		winnerVals.push_back(a[winnersIdx[c]]);
	std::vector<size_t> subOrder = fjOrderVector(winnerVals);

	std::vector<size_t> main;
	std::vector<size_t> partnerPos;
	main.push_back(losersIdx[subOrder[0]]);
	for (size_t p = 0; p < subOrder.size(); p++)
	{
		partnerPos.push_back(main.size());
		main.push_back(winnersIdx[subOrder[p]]);
	}

	size_t pendCount = 0;
	if (subOrder.size() > 0)
		pendCount = subOrder.size() - 1;
	std::vector<size_t> order = jacobsthalOrder(pendCount);
	for (size_t k = 0; k < order.size(); k++)
	{
		size_t p = order[k] + 1;
		size_t idx = losersIdx[subOrder[p]];
		int val = a[idx].second;
		size_t lo = 0, hi = partnerPos[p];
		while (lo < hi)
		{
			size_t mid = (lo + hi) / 2;
			if (a[main[mid]].second < val)
				lo = mid + 1;
			else
				hi = mid;
		}
		main.insert(main.begin() + lo, idx);
		for (size_t t = 0; t < partnerPos.size(); t++)
			if (partnerPos[t] >= lo)
				partnerPos[t]++;
	}

	if (odd)
	{
		int val = a[stragglerIdx].second;
		size_t lo = 0, hi = main.size();
		while (lo < hi)
		{
			size_t mid = (lo + hi) / 2;
			if (a[main[mid]].second < val)
				lo = mid + 1;
			else
				hi = mid;
		}
		main.insert(main.begin() + lo, stragglerIdx);
	}

	return main;
}

void PmergeMe::sortVector(std::vector<int> & arr)
{
	if (arr.size() < 2)
		return;

	bool odd = (arr.size() % 2 == 1);
	int straggler = 0;
	if (odd)
		straggler = arr.back();

	std::vector<std::pair<int, int> > pairs;
	size_t limit = arr.size();
	if (odd)
		limit = arr.size() - 1;
	for (size_t i = 0; i < limit; i += 2)
	{
		int lo = arr[i], hi = arr[i + 1];
		if (lo > hi)
			std::swap(lo, hi);
		pairs.push_back(std::make_pair(lo, hi));
	}

	std::vector<size_t> order = fjOrderVector(pairs);

	std::vector<int> main;
	std::vector<size_t> partnerPos;
	main.reserve(arr.size());
	main.push_back(pairs[order[0]].first);
	for (size_t p = 0; p < order.size(); p++)
	{
		partnerPos.push_back(main.size());
		main.push_back(pairs[order[p]].second);
	}

	size_t pendCount = 0;
	if (order.size() > 0)
		pendCount = order.size() - 1;
	std::vector<size_t> ins = jacobsthalOrder(pendCount);
	for (size_t k = 0; k < ins.size(); k++)
	{
		size_t p = ins[k] + 1;
		int val = pairs[order[p]].first;
		size_t lo = 0, hi = partnerPos[p];
		while (lo < hi)
		{
			size_t mid = (lo + hi) / 2;
			if (main[mid] < val)
				lo = mid + 1;
			else
				hi = mid;
		}
		main.insert(main.begin() + lo, val);
		for (size_t t = 0; t < partnerPos.size(); t++)
			if (partnerPos[t] >= lo)
				partnerPos[t]++;
	}

	if (odd)
	{
		size_t lo = 0, hi = main.size();
		while (lo < hi)
		{
			size_t mid = (lo + hi) / 2;
			if (main[mid] < straggler)
				lo = mid + 1;
			else
				hi = mid;
		}
		main.insert(main.begin() + lo, straggler);
	}
	arr.swap(main);
}

std::vector<size_t> PmergeMe::fjOrderDeque(const std::deque<std::pair<int, int> > & a)
{
	size_t n = a.size();
	std::vector<size_t> result;
	if (n <= 1)
	{
		for (size_t i = 0; i < n; i++)
			result.push_back(i);
		return result;
	}

	bool odd = (n % 2 == 1);
	size_t stragglerIdx = 0;
	if (odd)
		stragglerIdx = n - 1;

	std::vector<size_t> winnersIdx;
	std::vector<size_t> losersIdx;
	size_t limit = n;
	if (odd)
		limit = n - 1;
	for (size_t i = 0; i < limit; i += 2)
	{
		if (a[i].second > a[i + 1].second)
		{
			winnersIdx.push_back(i);
			losersIdx.push_back(i + 1);
		}
		else
		{
			winnersIdx.push_back(i + 1);
			losersIdx.push_back(i);
		}
	}

	std::deque<std::pair<int, int> > winnerVals;
	for (size_t c = 0; c < winnersIdx.size(); c++)
		winnerVals.push_back(a[winnersIdx[c]]);
	std::vector<size_t> subOrder = fjOrderDeque(winnerVals);

	std::vector<size_t> main;
	std::vector<size_t> partnerPos;
	main.push_back(losersIdx[subOrder[0]]);
	for (size_t p = 0; p < subOrder.size(); p++)
	{
		partnerPos.push_back(main.size());
		main.push_back(winnersIdx[subOrder[p]]);
	}

	size_t pendCount = 0;
	if (subOrder.size() > 0)
		pendCount = subOrder.size() - 1;
	std::vector<size_t> order = jacobsthalOrder(pendCount);
	for (size_t k = 0; k < order.size(); k++)
	{
		size_t p = order[k] + 1;
		size_t idx = losersIdx[subOrder[p]];
		int val = a[idx].second;
		size_t lo = 0, hi = partnerPos[p];
		while (lo < hi)
		{
			size_t mid = (lo + hi) / 2;
			if (a[main[mid]].second < val)
				lo = mid + 1;
			else
				hi = mid;
		}
		main.insert(main.begin() + lo, idx);
		for (size_t t = 0; t < partnerPos.size(); t++)
			if (partnerPos[t] >= lo)
				partnerPos[t]++;
	}

	if (odd)
	{
		int val = a[stragglerIdx].second;
		size_t lo = 0, hi = main.size();
		while (lo < hi)
		{
			size_t mid = (lo + hi) / 2;
			if (a[main[mid]].second < val)
				lo = mid + 1;
			else
				hi = mid;
		}
		main.insert(main.begin() + lo, stragglerIdx);
	}

	return main;
}

void PmergeMe::sortDeque(std::deque<int> & arr)
{
	if (arr.size() < 2)
		return;

	bool odd = (arr.size() % 2 == 1);
	int straggler = 0;
	if (odd)
		straggler = arr.back();

	std::deque<std::pair<int, int> > pairs;
	size_t limit = arr.size();
	if (odd)
		limit = arr.size() - 1;
	for (size_t i = 0; i < limit; i += 2)
	{
		int lo = arr[i], hi = arr[i + 1];
		if (lo > hi)
			std::swap(lo, hi);
		pairs.push_back(std::make_pair(lo, hi));
	}

	std::vector<size_t> order = fjOrderDeque(pairs);

	std::deque<int> main;
	std::vector<size_t> partnerPos;
	main.push_back(pairs[order[0]].first);
	for (size_t p = 0; p < order.size(); p++)
	{
		partnerPos.push_back(main.size());
		main.push_back(pairs[order[p]].second);
	}

	size_t pendCount = 0;
	if (order.size() > 0)
		pendCount = order.size() - 1;
	std::vector<size_t> ins = jacobsthalOrder(pendCount);
	for (size_t k = 0; k < ins.size(); k++)
	{
		size_t p = ins[k] + 1;
		int val = pairs[order[p]].first;
		size_t lo = 0, hi = partnerPos[p];
		while (lo < hi)
		{
			size_t mid = (lo + hi) / 2;
			if (main[mid] < val)
				lo = mid + 1;
			else
				hi = mid;
		}
		main.insert(main.begin() + lo, val);
		for (size_t t = 0; t < partnerPos.size(); t++)
			if (partnerPos[t] >= lo)
				partnerPos[t]++;
	}

	if (odd)
	{
		size_t lo = 0, hi = main.size();
		while (lo < hi)
		{
			size_t mid = (lo + hi) / 2;
			if (main[mid] < straggler)
				lo = mid + 1;
			else
				hi = mid;
		}
		main.insert(main.begin() + lo, straggler);
	}
	arr.swap(main);
}

void PmergeMe::execute()
{
	std::cout << "Before:";
	for (size_t i = 0; i < _input.size(); i++)
		std::cout << " " << _input[i];
	std::cout << std::endl;

	std::vector<int> v;
	std::deque<int> d;
	struct timeval s1, e1, s2, e2;

	gettimeofday(&s1, NULL);
	v.assign(_input.begin(), _input.end());
	sortVector(v);
	gettimeofday(&e1, NULL);

	gettimeofday(&s2, NULL);
	d.assign(_input.begin(), _input.end());
	sortDeque(d);
	gettimeofday(&e2, NULL);

	std::cout << "After:";
	for (size_t i = 0; i < v.size(); i++)
		std::cout << " " << v[i];
	std::cout << std::endl;

	double t1 = (e1.tv_sec - s1.tv_sec) * 1e6 + (e1.tv_usec - s1.tv_usec);
	double t2 = (e2.tv_sec - s2.tv_sec) * 1e6 + (e2.tv_usec - s2.tv_usec);

	std::cout << std::fixed << std::setprecision(5);
	std::cout << "Time to process a range of " << _input.size()
		<< " elements with std::vector : " << t1 << " us" << std::endl;
	std::cout << "Time to process a range of " << _input.size()
		<< " elements with std::deque : " << t2 << " us" << std::endl;
}
