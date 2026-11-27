#ifndef BITCOINEXCHANGE_HPP
# define BITCOINEXCHANGE_HPP

#include <string>
#include <map>
#include <fstream>
#include <stdexcept>
#include <sstream>
#include <iostream>
#include <cctype>
#include <cstdlib>
#include <exception>

class Date
{
	private:
		int	_year;
		int _month;
		int _day;

		void isValiYear();
		void isValiDay();
		void isValiMonth();
	public:
		Date();
		Date(int year, int month, int day);
		Date(const Date & obj);
		Date & operator=(const Date & obj);
		~Date();

};

class BitcoinExchange
{
	private:
		std::map<std::string, double> _db;
	public:
		BitcoinExchange();
		~BitcoinExchange();
		BitcoinExchange(const BitcoinExchange & obj);
		BitcoinExchange & operator=(const BitcoinExchange & obj);

		void loadDatabase(const std::string &filename);
		void processInput(const std::string &filename);
		static std::string trim(const std::string &s);
		static bool isValiDate(const std::string & date);
		double getRate(const std::string & date) const;
};

#endif