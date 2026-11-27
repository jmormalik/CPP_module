#include "Array.hpp"
#include "Array.tpp"
#include <iostream>

using std::endl;
using std::cout;

int	main()
{
	Array<int> a(5);
	a[0] = 42;
	cout << "a[0]: " << a[0] << endl;

	Array<int> b = a;
	cout << "b[0]: " << b[0] << endl;
	a[0] = 24;

	cout << "a[0]: " << a[0] << endl;
	cout << "b[0]: " << b[0] << endl;

	try
	{
		a[a.size()] = 1;
	}
	catch(const std::exception& e)
	{
		std::cerr << e.what() << '\n';
	}
	
	return 0;
}