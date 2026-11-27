#include "BitcoinExchange.hpp"

BitcoinExchange::BitcoinExchange() {}

BitcoinExchange::~BitcoinExchange() {}

BitcoinExchange::BitcoinExchange(const BitcoinExchange & obj) : _db(obj._db){}

BitcoinExchange & BitcoinExchange::operator=(const BitcoinExchange & obj)
{
	if (this != &obj)
		_db = obj._db;
	return *this;
}

void BitcoinExchange::loadDatabase(const std::string & filename)
{
	std::ifstream ifs;
	ifs.open(filename.c_str());
	if (!ifs.is_open())
		throw std::runtime_error("open failed!");
	std::string line;
	std::getline(ifs, line);
	while (std::getline(ifs, line))
	{
		size_t pos = line.find(',');
		if (pos == std::string::npos)
			continue ;
		std::string date = line.substr(0, pos);
		std::string value = line.substr(pos + 1);
		std::istringstream iss(value);
		double num;
		if(iss >> num)
			_db[date] = num;
	}
	
}

void BitcoinExchange::processInput(const std::string & filename)
{
	std::ifstream ifs;
	ifs.open(filename.c_str());
	if (!ifs.is_open())
		throw std::runtime_error("open failed!");
	std::string line;
	std::getline(ifs, line);
	while (std::getline(ifs, line))
	{
		size_t pos = line.find('|');
		if (pos == std::string::npos)
		{
			std::cout << "Error: bad input => " << line << std::endl;
			continue;
		}
		std::string date = line.substr(0, pos);
		std::string value = line.substr(pos + 1);
		date = trim(date);
		if (!isValiDate(date))
		{
			std::cout << "Error: bad input => " << line << std::endl;
			continue;
		}
		std::istringstream iss(date);
		int y, m, d;
		char dash1, dash2;
		iss >> y >> dash1 >> m >> dash2 >> d;
		try
		{
			Date obj(y, m, d);
		}
		catch(const std::exception& e)
		{
			std::cout << "Error: bad input => " << line << std::endl;
			continue;
		}
		value = trim(value);
		std::istringstream vss(value);
		double num;
		if (!(vss >> num) || !vss.eof())
		{
			std::cout << "Error: bad input => " << line << std::endl;
			continue;
		}
		if (num < 0)
		{
			std::cout << "Error: not a positive number." << std::endl;
			continue;
		}
		if (num > 1000)
		{
			std::cout << "Error: too large a number." << std::endl;
			continue;
		}
		try
		{
			double result = num * getRate(date);
			std::cout << date << " => " << num << " = " << result << std::endl;
		}
		catch(const std::exception& e)
		{
			std::cout << "Error: bad input => " << line << std::endl;
		}
		
	}
	
}

std::string BitcoinExchange::trim(const std::string & s)
{
	size_t first = s.find_first_not_of(" \t");
	if (first == std::string::npos)
		return "";
	size_t last = s.find_last_not_of(" \t");
	return s.substr(first, last - first + 1);
}

bool BitcoinExchange::isValiDate(const std::string & date)
{
	if (date.length() != 10)
		return false;
	else if (date[4] != '-' || date[7] != '-')
		return false;
	for (int i = 0; i < 10; i++)
	{
		if (i == 4 || i == 7)
		continue;
		if (!isdigit(date[i]))
		return false;
	}
	return true;
}

double BitcoinExchange::getRate(const std::string & date) const
{
	std::map<std::string, double>::const_iterator it = _db.lower_bound(date);
	if (it != _db.end() && it->first == date)
		return it->second;
	else if (it == _db.begin())
		throw std::runtime_error("date not match!");
	else 
	{
		--it;
		return it->second;
	}
}

void Date::isValiYear()
{
	if (_year < 0)
		throw std::runtime_error("Unvalid Year Format");
}

void Date::isValiDay()
{
	if (_day < 1)
		throw std::runtime_error("Unvalid Day Format");
	int to[7] = {1, 3, 5, 7, 8, 10, 12};
	int tz[3] = {6, 9, 11};
	for (int i = 0; i < 7; i++)
	{
		if (_month == to[i])
		{
			if (_day > 31)
				throw std::runtime_error("Unvalid Day Format");
		}
	}
	for (int i = 0; i < 3; i++)
	{
		if (_month == tz[i])
		{
			if (_day > 30)
				throw std::runtime_error("Unvalid Day Format");
		}
	}
	if (_month == 2)
	{
		if (_day > 28)
			throw std::runtime_error("Unvalid Day Format");
	}
}

void Date::isValiMonth()
{
	if (_month < 1 || _month > 12)
		throw std::runtime_error("Unvalid Month Format");
}

Date::Date() :_year(1999), _month(01), _day(01){}

Date::Date(int year, int month, int day) : _year(year), _month(month), _day(day)
{
	isValiYear();
	isValiMonth();
	isValiDay();
}

Date::Date(const Date & obj) : _year(obj._year), _month(obj._month), _day(obj._day){}

Date & Date::operator=(const Date & obj)
{
	if (this != & obj)
	{
		_year = obj._year;
		_month = obj._month;
		_day = obj._day;
	}
	return *this;
}

Date::~Date() {}


