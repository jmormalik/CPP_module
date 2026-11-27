#pragma once

#include <vector>
#include <deque>
#include <utility>
#include <string>
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <stdexcept>
#include <exception>
#include <cstdlib>
#include <cctype>
#include <climits>
#include <sys/time.h>

class PmergeMe
{
	private:
		std::vector<int> _input;

		static std::vector<size_t> jacobsthalOrder(size_t m);
		static std::vector<size_t> fjOrderVector(const std::vector<std::pair<int, int> > & a);
		static void sortVector(std::vector<int> & arr);
		static std::vector<size_t> fjOrderDeque(const std::deque<std::pair<int, int> > & a);
		static void sortDeque(std::deque<int> & arr);
	public:
		PmergeMe();
		~PmergeMe();
		PmergeMe(const PmergeMe & obj);
		PmergeMe & operator=(const PmergeMe & obj);

		void parse(int ac, char **av);
		void execute();
};
