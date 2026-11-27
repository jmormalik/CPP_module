#include "iter.hpp"
#include <iostream>
#include <string>

template <typename T>
void print(const T& val)
{
	std::cout << val << std::endl;
}

int main()
{
	int int_arr[] = {1, 2, 3, 4, 5};
	iter(int_arr, 5, print<int>);

	double double_arr[] = {1.1, 2.2, 3.3};
	iter(double_arr, 3, print<double>);

	std::string str_arr[] = {"hello", "world", "42"};
	iter(str_arr, 3, print<std::string>);

	const int const_arr[] = {10, 20, 30};
	iter(const_arr, 3, print<int>);

	return 0;
}
