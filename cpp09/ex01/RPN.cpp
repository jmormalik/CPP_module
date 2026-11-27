#include "RPN.hpp"

RPN::RPN() {}

RPN::~RPN() {}

int RPN::evalute(const std::string & expr)
{
	std::stack<int> _st;

	for (size_t i = 0; i < expr.size(); i++)
	{
		if (i % 2 == 1 && !std::isspace(expr[i]))
				throw std::runtime_error("Error");
		if (i % 2 == 0)
		{
			if (std::isdigit(expr[i]))
			{
				_st.push(expr[i] - '0');
			}
			else if (expr[i] == '/' || expr[i] == '+' || expr[i] == '-' || expr[i] == '*')
			{
				if (_st.size() < 2)
					throw std::runtime_error("Error");
				int tmp2 = _st.top();
				_st.pop();
				int tmp1 = _st.top();
				_st.pop();
				if (expr[i] == '+')
					_st.push(tmp1 + tmp2);
				else if (expr[i] == '-')
					_st.push(tmp1 - tmp2);
				else if (expr[i] == '/' && tmp2 != 0)
					_st.push(tmp1 / tmp2);
				else if (expr[i] == '*')
					_st.push(tmp1 * tmp2);
				else
					throw std::runtime_error("Error");
			}
			else
				throw std::runtime_error("Error");
		}
	}
	if (_st.size() != 1)
		throw std::runtime_error("Error");
	return _st.top();
}

