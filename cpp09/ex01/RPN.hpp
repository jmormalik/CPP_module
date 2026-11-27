#pragma once

#include <stack>
#include <string>
#include <iostream>
#include <cctype>

class RPN
{
	public:
		RPN();
		~RPN();
		static int evalute(const std::string & expr);
};
	