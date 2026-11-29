#include "ScalarConverter.hpp"
#include <iostream>
#include <cctype>
#include <climits>
#include <cfloat>
#include <cstdlib>
#include <cerrno>
#include <iomanip>
#include <cmath>
#include <limits>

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

// Tam sayı değerleri "42.0" diye, diğerlerini tipin hassasiyetiyle yazar.
static void printReal(double value, int digits)
{
	if (value == std::floor(value))
		std::cout << std::fixed << std::setprecision(1) << value;
	else
	{
		std::cout.unsetf(std::ios::fixed);
		std::cout << std::setprecision(digits) << value;
	}
}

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

static bool hasOneDot(const std::string& literal, bool endsWithF)
{
	size_t len = literal.length();
	size_t lastIndex = endsWithF ? len - 2 : len - 1;

	size_t dotCount = 0;
	size_t dotPos = std::string::npos;

	for (size_t i = 0; i < len; ++i)
	{
		if (literal[i] == '.')
		{
			dotCount++;
			dotPos = i;
		}
	}

	if (dotCount != 1)
		return false;
	if (dotPos == 0 || dotPos >= lastIndex)
		return false;
	return true;
}

static bool isFloatLiteral(const std::string& literal)
{
	if (literal.empty() || literal[literal.length() - 1] != 'f')
		return false;
	if (literal.find('f') != literal.length() - 1)
		return false;
	if (!hasOneDot(literal, true))
		return false;

	for (size_t i = 0; i < literal.length() - 1; ++i)
	{
		char c = literal[i];
		if (!isdigit(c) && c != '+' && c != '-' && c != '.')
			return false;
	}
	return true;
}

static bool isDoubleLiteral(const std::string& literal)
{
	if (literal.empty())
		return false;
	if (!hasOneDot(literal, false))
		return false;

	for (size_t i = 0; i < literal.length(); ++i)
	{
		char c = literal[i];
		if (!isdigit(c) && c != '+' && c != '-' && c != '.')
			return false;
	}
	return true;
}

static e_type detectType(const std::string& literal)
{
	if (literal == "nan" || literal == "nanf")
		return PSEUDO_NAN;
	if (literal == "+inf" || literal == "+inff"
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
	{
		std::cout << "float: ";
		printReal(static_cast<float>(value), std::numeric_limits<float>::digits10);
		std::cout << "f" << std::endl;
	}
}

static void printDouble(double value)
{
	std::cout << "double: ";
	printReal(value, std::numeric_limits<double>::digits10);
	std::cout << std::endl;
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
		{
			std::string sign;
			if (literal[0] == '-')
				sign = "-";
			else
				sign = "+";
			std::cout << "char: impossible" << std::endl;
			std::cout << "int: impossible" << std::endl;
			std::cout << "float: " << sign << "inff" << std::endl;
			std::cout << "double: " << sign << "inf" << std::endl;
			break;
		}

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
			char* end;
			errno = 0;
			long x = std::strtol(literal.c_str(), &end, 10);
			if (*end != '\0')
			{
				printImpossible();
				break;
			}

			bool intOverflow = (errno == ERANGE || x > INT_MAX || x < INT_MIN);
			double value = std::strtod(literal.c_str(), &end);
			if (*end != '\0')
			{
				printImpossible();
				break;
			}

			printChar(value);
			if (intOverflow)
				std::cout << "int: impossible" << std::endl;
			else
				std::cout << "int: " << static_cast<int>(x) << std::endl;
			printFloat(value);
			printDouble(value);
			break;
		}

		case FLOAT:
		{
			char* end;
			double d = std::strtod(literal.c_str(), &end);
			if (*end != '\0' && !(*end == 'f' && *(end + 1) == '\0'))
			{
				printImpossible();
				break;
			}
			// float aralığı dışındaki bir double'ı float'a cast etmek UB; o durumda printFloat "impossible" basar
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
			char* end;
			double d = std::strtod(literal.c_str(), &end);
			if (*end != '\0')
			{
				printImpossible();
				break;
			}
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
