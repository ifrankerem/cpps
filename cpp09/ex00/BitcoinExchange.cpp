#include "BitcoinExchange.hpp"
#include <fstream>
#include <map>
#include <cstdlib>
#include <cctype>
#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <string>

BitcoinExchange::BitcoinExchange()
{
	std::ifstream database("data.csv");
	if(!database.is_open())
		throw std::runtime_error("Error: could not open database data.csv.");
	std::string line;
	while(std::getline(database,line))
	{
		std::string left;
		std::string right;
		if(splitLine(line, ",", left, right))
		{
			if(isValidDate(left))
			{
				double out;
				if(toDouble(right, out))
					_database[left] = out;
			}
		}
	}
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange& other)
{
    *this = other;
}

BitcoinExchange& BitcoinExchange::operator=(const BitcoinExchange& other)
{
    if (this != &other)
    {
        _database = other._database;
    }

    return *this;
}

BitcoinExchange::~BitcoinExchange()
{
}

const char* BitcoinExchange::FileOpenException::what() const throw()
{
	return "Error: could not open file.";
}

bool BitcoinExchange::splitLine(const std::string& line, const std::string& sep,
	std::string& left, std::string& right)
{
	std::string::size_type pos = line.find(sep);
	if (pos == std::string::npos)
		return false;
	left = line.substr(0, pos);
	right = line.substr(pos + sep.size());
	return true;
}

bool BitcoinExchange::isValidDate(const std::string& date)
{
	if (date.size() != 10 || date[4] != '-' || date[7] != '-')
		return false;
	for (std::string::size_type i = 0; i < date.size(); ++i)
		if (i != 4 && i != 7 && !std::isdigit(static_cast<unsigned char>(date[i])))
			return false;
	int year = std::atoi(date.substr(0, 4).c_str());
	int month = std::atoi(date.substr(5, 2).c_str());
	int day = std::atoi(date.substr(8, 2).c_str());
	if (month < 1 || month > 12 || day < 1)
		return false;
	const int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	bool leap = (year % 4 == 0 && year % 100 != 0) || year % 400 == 0;
	if (month == 2 && leap)
		return day <= 29;
	return day <= daysInMonth[month - 1];
}

bool BitcoinExchange::toDouble(const std::string& str, double& out)
{
	std::string::size_type i = 0;
	if (i < str.size() && (str[i] == '+' || str[i] == '-'))
		++i;
	bool hasDigit = false;
	bool hasDot = false;
	for (; i < str.size(); ++i)
	{
		if (std::isdigit(static_cast<unsigned char>(str[i])))
			hasDigit = true;
		else if (str[i] == '.' && !hasDot)
			hasDot = true;
		else
			return false;
	}
	if (!hasDigit)
		return false;
	out = std::strtod(str.c_str(), NULL);
	return true;
}

void BitcoinExchange::print_datas(const std::string& file_name)
{
	std::ifstream input_txt(file_name.c_str());
	if(!input_txt.is_open())
		throw FileOpenException();
	std::string line;
	int i = 0;
	while(std::getline(input_txt,line))
	{
		if(line == "date | value" && i == 0)
		{
			i++;
			continue;
		}
		std::string right;
		std::string left;
		if(splitLine(line, " | ", left, right))
		{
			if(isValidDate(left))
			{
				double out;
				if(toDouble(right, out))
				{
					if(out < 0)
						std::cout << "Error: not a positive number." << std::endl;
					else if(out > 1000)
						std::cout << "Error: too large a number." << std::endl;
					else
					{
						std::map<std::string, double>::const_iterator it = _database.upper_bound(left);
						if(it == _database.begin())
						{
							std::cout << "Error: bad input => " << left << std::endl;
							continue;
						}
						--it;
						// 15 anlamlı basamak: büyük sonuçlar bilimsel gösterime geçmesin, 0.3*3 yine "0.9" çıksın
						std::cout << left << " => " << right << " = " << std::setprecision(15) << out * it->second << std::endl;
					}
				}
				else
					std::cout << "Error: bad input => " << right << std::endl;
			}
			else
				std::cout << "Error: bad input => " << left << std::endl;
		}
		else
			std::cout << "Error: bad input => " << line << std::endl;
		i++;
	}
}
