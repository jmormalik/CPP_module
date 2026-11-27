#include "Span.hpp"
#include <iostream>

using std::vector;
using std::cout;
using std::endl;

int main()
{
	Span sp(5);
	sp.addNumber(4);
	sp.addNumber(17);
	sp.addNumber(54);
	sp.addNumber(61);
	sp.addNumber(1);

	cout << "shortest: " << sp.shortestSpan() << endl;
	cout << "longtest: " << sp.longestSpan() << endl;

	std::vector<int> number;
	for (int i = 0; i < 10000; ++i)
		number.push_back(i);
	
	Span big(10000);
	big.addRange(number.begin(), number.end());
	cout << "shortest: " << big.shortestSpan() << endl;
	cout << "longtest: " << big.longestSpan() << endl;

	try
	{
		Span full(2);
		full.addNumber(1);
		full.addNumber(2);
		full.addNumber(3);
	}
	catch(const std::exception& e)
	{
		std::cerr << e.what() << '\n';
	}
	return 0;
}