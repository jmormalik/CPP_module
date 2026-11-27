#include "Span.hpp"

Span::Span() :_N(0), _V(){}
Span::~Span() {}
Span::Span(unsigned int n) : _N(n) {}

Span::Span(const Span & obj) :_N(obj._N), _V(obj._V){}

Span & Span::operator=(const Span & obj)
{
	if (this != &obj)
	{
		this->_N = obj._N;
		this->_V = obj._V;
	}
	return *this;
	
}
void Span::addNumber(int n)
{
	if (_V.size() >= _N)
		throw std::runtime_error("Span is Full");
	_V.push_back(n);
}

void Span::addRange(std::vector<int>::iterator begin, std::vector<int>::iterator end)
{
	if (_V.size() + std::distance(begin, end) > _N)
		throw std::runtime_error("Span is Full");
	_V.insert(_V.end(), begin, end);
}

unsigned int Span::shortestSpan()
{
	if (_V.size() < 2)
		throw std::runtime_error("Not Enough Number");
	std::vector<int> tmp(_V);
	std::sort(tmp.begin(), tmp.end());
	int s = tmp[1] - tmp[0];
	for (size_t i = 1; i + 1 < tmp.size(); i++)
		s = std::min(s, tmp[i + 1] - tmp[i]);
	return s;
}

unsigned int Span::longestSpan()
{
	if (_V.size() < 2)
		throw std::runtime_error("Not Enough Number");
	std::vector<int> tmp(_V);
	std::sort(tmp.begin(), tmp.end());
	return tmp[tmp.size() - 1] - tmp[0];
}
