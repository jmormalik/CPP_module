#include "PmergeMe.hpp"

int main(int ac, char **av)
{
	if (ac < 2)
	{
		std::cerr << "Error" << "\n";
		return 1;
	}
	try
	{
		PmergeMe pm;
		pm.parse(ac, av);
		pm.execute();
	}
	catch(const std::exception& e)
	{
		std::cerr << e.what() << '\n';
		return 1;
	}
	return 0;
}
