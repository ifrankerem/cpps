#include "ScalarConverter.hpp"
#include <iostream>
#include <cctype>
#include <climits>
#include <cfloat>
#include <cstdlib>
#include <iomanip>

enum e_type
{
	CHAR,
	INT,
	FLOAT,
	DOUBLE,
	PSEUDO_NAN,
	PSEUDO_INF,
	INVALID
};

ScalarConverter::ScalarConverter() {}

ScalarConverter::ScalarConverter(const ScalarConverter& other)
{
	(void)other;
}

ScalarConverter& ScalarConverter::operator=(const ScalarConverter& other)
{
	(void)other;
	return *this;
}

ScalarConverter::~ScalarConverter() {}

static bool isIntLiteral(const std::string& literal)
{
	if (literal.empty())
		return false;

	size_t i = 0;
	if (literal[0] == '+' || literal[0] == '-')
		i = 1;

	if (i == literal.length())
		return false;

	for (; i < literal.length(); ++i)
	{
		if (!isdigit(literal[i]))
			return false;
	}
	return true;
}

static bool hasOneDot(const std::string& literal)
{
	size_t dotCount = 0;
	size_t dotPos = std::string::npos;

	for (size_t i = 0; i < literal.length(); ++i)
	{
		if (literal[i] == '.')
		{
			dotCount++;
			dotPos = i;
		}
	}

	if (dotCount != 1)
		return false;
	if (dotPos == 0 || dotPos >= literal.length() - 1)
		return false;
	return true;
}

static bool isDoubleLiteral(const std::string& literal)
{
	if (literal.empty())
		return false;
	if (!hasOneDot(literal))
		return false;

	for (size_t i = 0; i < literal.length(); ++i)
	{
		char c = literal[i];
		if (!isdigit(c) && c != '+' && c != '-' && c != '.')
			return false;
		if ((c == '+' || c == '-') && i != 0)
			return false;
	}
	return true;
}

static bool isFloatLiteral(const std::string& literal)
{
	if (literal.empty() || literal[literal.length() - 1] != 'f')
		return false;
	return isDoubleLiteral(literal.substr(0, literal.length() - 1));
}

static e_type detectType(const std::string& literal)
{
	if (literal == "nan" || literal == "nanf")
		return PSEUDO_NAN;
	if (literal == "inf" || literal == "inff"
		|| literal == "+inf" || literal == "+inff"
		|| literal == "-inf" || literal == "-inff")
		return PSEUDO_INF;
	if (literal.length() == 1 && !isdigit(literal[0]))
		return CHAR;
	if (literal.length() == 3 && literal[0] == '\'' && literal[2] == '\'')
		return CHAR;
	if (isIntLiteral(literal))
		return INT;
	if (isFloatLiteral(literal))
		return FLOAT;
	if (isDoubleLiteral(literal))
		return DOUBLE;
	return INVALID;
}

static void printChar(double value)
{
	if (value < 0 || value > 127)
		std::cout << "char: impossible" << std::endl;
	else if (value < 32 || value > 126)
		std::cout << "char: Non displayable" << std::endl;
	else
		std::cout << "char: '" << static_cast<char>(value) << "'" << std::endl;
}

static void printInt(double value)
{
	if (value < INT_MIN || value > INT_MAX)
		std::cout << "int: impossible" << std::endl;
	else
		std::cout << "int: " << static_cast<int>(value) << std::endl;
}

static void printFloat(double value)
{
	if (value < -FLT_MAX || value > FLT_MAX)
		std::cout << "float: impossible" << std::endl;
	else
		std::cout << "float: " << std::fixed << std::setprecision(1) << static_cast<float>(value) << "f" << std::endl;
}

static void printDouble(double value)
{
	std::cout << "double: " << std::fixed << std::setprecision(1) << value << std::endl;
}

static void printImpossible()
{
	std::cout << "char: impossible" << std::endl;
	std::cout << "int: impossible" << std::endl;
	std::cout << "float: impossible" << std::endl;
	std::cout << "double: impossible" << std::endl;
}

void ScalarConverter::convert(const std::string& literal)
{
	e_type type = detectType(literal);

	switch (type)
	{
		case PSEUDO_NAN:
			std::cout << "char: impossible" << std::endl;
			std::cout << "int: impossible" << std::endl;
			std::cout << "float: nanf" << std::endl;
			std::cout << "double: nan" << std::endl;
			break;

		case PSEUDO_INF:
			std::cout << "char: impossible" << std::endl;
			std::cout << "int: impossible" << std::endl;
			if (literal[0] == '-')
			{
				std::cout << "float: -inff" << std::endl;
				std::cout << "double: -inf" << std::endl;
			}
			else
			{
				std::cout << "float: +inff" << std::endl;
				std::cout << "double: +inf" << std::endl;
			}
			break;

		case CHAR:
		{
			char c = literal[0];
			if (literal.length() == 3)
				c = literal[1];
			double value = static_cast<double>(c);
			printChar(value);
			printInt(value);
			printFloat(value);
			printDouble(value);
			break;
		}

		case INT:
		{
			double value = std::strtod(literal.c_str(), NULL);
			printChar(value);
			printInt(value);
			printFloat(value);
			printDouble(value);
			break;
		}
		case FLOAT:
		{
			double d = std::strtod(literal.c_str(), NULL);
			double value = d;
			if (d >= -FLT_MAX && d <= FLT_MAX)
				value = static_cast<double>(static_cast<float>(d));
			printChar(value);
			printInt(value);
			printFloat(value);
			printDouble(value);
			break;
		}
		case DOUBLE:
		{
			double d = std::strtod(literal.c_str(), NULL);
			printChar(d);
			printInt(d);
			printFloat(d);
			printDouble(d);
			break;
		}

		case INVALID:
		default:
			printImpossible();
			break;
	}
}
