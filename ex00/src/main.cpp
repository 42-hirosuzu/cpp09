#include "BitcoinExchange.hpp"
#include <iostream>

int main(int argc, char **argv) {
	if (argc != 2) {
		std::cerr << "Error: bad arguments." << std::endl;
		std::cerr << "Usage: ./btc <input_file>" << std::endl;
		return 1;
	}

	BitcoinExchange btc;
	
	// Assuming data.csv is in the current directory as per subject implication
	// "a database in csv format which will represent bitcoin price over time"
	btc.loadDatabase("data.csv");
	btc.processInput(argv[1]);

	return 0;
}
