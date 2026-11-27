#pragma once

#include <stack>
#include <iterator>
#include <deque>

template <typename T>
class MutantStack : public std::stack<T>
{
	public:
		MutantStack() {}
		~MutantStack() {}
		MutantStack(const MutantStack& obj) : std::stack<T>(obj) {}
		MutantStack& operator=(const MutantStack& obj)
		{
			std::stack<T>::operator=(obj);
			return *this;
		}
		typedef typename std::stack<T>::container_type::iterator iterator;
		iterator begin() { return this->c.begin(); }
		iterator end() { return this->c.end(); }
};
