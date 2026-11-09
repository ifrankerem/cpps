#include "BitcoinExchange.hpp"
#include <iostream>
#include <stdexcept>

int main(int argc, char *argv[]){

	try 
	{
		if(argc != 2)
			throw std::invalid_argument("usage ./btc input.txt");
		BitcoinExchange a;
		a.get_datas(argv[1]);
	}
	catch (const std::exception& e) 
	{
		std::cout << e.what() << std::endl;
	}
	
}
