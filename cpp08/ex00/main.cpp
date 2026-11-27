#include "easyfind.hpp"
#include <vector>
#include <list>
#include <deque>
#include <iostream>
#include <iterator>

using std::cout;
using std::vector;
using std::endl;
using std::list;

int main()
{
	{
		cout << "====<vector>====" << endl;
		vector<int> v(5);
		v.push_back(10);
		v.push_back(20);
		for (vector<int>::iterator it = v.begin(); it != v.end(); ++it)
			cout << *it << " ";
		cout << endl;
		v[1] = 30;
		v.insert(v.begin() + 2, 40);
		for (vector<int>::iterator it = v.begin(); it != v.end(); ++it)
			cout << *it << " ";
		cout << endl;		
		try
		{
			vector<int>::iterator it = easyfind(v, 10);
			cout << "Found: " << *it << endl;
		}
		catch(const std::exception& e)
		{
			std::cerr << e.what() << '\n';
		}
		try
		{
			vector<int>::iterator it = easyfind(v, 1);
			cout << "Found: " << *it << endl;
		}
		catch(const std::exception& e)
		{
			std::cerr << e.what() << '\n';
		}
		cout << endl;
	}
	{
		cout << "====<list>====" << endl;
		list<int> l(5);
		l.push_back(1);
		l.push_front(9);
		for (list<int>::iterator it = l.begin(); it != l.end(); ++it)
			cout << *it << " ";
		cout << endl;
		list<int>::iterator it = l.begin();
		std::advance(it, 2);
		l.insert(it, 99);
		for (list<int>::iterator it = l.begin(); it != l.end(); ++it)
			cout << *it << " ";
		cout << endl;
		try
		{
			list<int>::iterator it = easyfind(l, 9);
			cout << "Found: " << *it << endl;
		}
		catch(const std::exception& e)
		{
			std::cerr << e.what() << '\n';
		}
		try
		{
			list<int>::iterator it = easyfind(l, 8);
			cout << "Found: " << *it << endl;
		}
		catch(const std::exception& e)
		{
			std::cerr << e.what() << '\n';
		}
		cout << endl;
	}
	return 0;
}