#ifndef BITCOINEXCHANE_HPP
#define BITCOINEXCHANE_HPP

#include <exception>
#include <map>
#include <string>


class BitcoinExchange
{
private:

	 std::map<std::string,double> _database;
	std::map<std::string, double> _input;
    static bool splitLine(const std::string& line, const std::string& sep, std::string& left, std::string& right);
    static bool isValidDate(const std::string& date);
    static bool toDouble(const std::string& str, double& out);

    

public:
    BitcoinExchange();
    BitcoinExchange(const BitcoinExchange& other);
    BitcoinExchange& operator=(const BitcoinExchange& other);
    ~BitcoinExchange();
    void get_datas(const std::string& file_name);



    class FileOpenException : public std::exception
    {
    public:
        const char* what() const throw();
    };
};

#endif
