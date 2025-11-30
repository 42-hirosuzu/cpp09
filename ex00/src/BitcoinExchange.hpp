#ifndef BITCOINEXCHANGE_HPP
# define BITCOINEXCHANGE_HPP

# include <map>
# include <string>
# include <iostream>
# include <fstream>
# include <sstream>
# include <cstdlib>


class BitcoinExchange {
	private:
		std::map<std::string, float> _database;

		// Helper functions
		std::string	_trim(const std::string& str);
		bool		_isValidDate(const std::string& date);
		bool		_isValidValue(const std::string& valueStr, float& value);

	public:
		BitcoinExchange();
		BitcoinExchange(const BitcoinExchange& other);
		BitcoinExchange& operator=(const BitcoinExchange& other);
		~BitcoinExchange();

		void	loadDatabase(const std::string& filename);
		void	processInput(const std::string& filename);
};

#endif
