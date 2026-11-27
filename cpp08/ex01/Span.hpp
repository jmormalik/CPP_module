#pragma once

#include <algorithm>
#include <stdexcept>
#include <vector>
#include <iterator>

class Span
{
	private:
		unsigned int _N;
		std::vector<int> _V;
	public:
		Span();
		~Span();
		Span(const unsigned int n);
		Span(const Span& obj);
		Span& operator=(const Span& obj);
		void addNumber(int n);
		void addRange(std::vector<int>::iterator begin, std::vector<int>::iterator end);
		unsigned int shortestSpan();
		unsigned int longestSpan();
};
