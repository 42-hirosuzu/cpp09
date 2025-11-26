#include "BitcoinExchange.hpp"

BitcoinExchange::BitcoinExchange() {}

BitcoinExchange::BitcoinExchange(const BitcoinExchange& other) {
	*this = other;
}

BitcoinExchange& BitcoinExchange::operator=(const BitcoinExchange& other) {
	if (this != &other) {
		this->_database = other._database;
	}
	return *this;
}

BitcoinExchange::~BitcoinExchange() {}

std::string BitcoinExchange::_trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\r");
    if (std::string::npos == first)
        return str;
    size_t last = str.find_last_not_of(" \t\r");
    return str.substr(first, (last - first + 1));
}

bool BitcoinExchange::_isValidDate(const std::string& date) {
	if (date.length() != 10) return false;
	if (date[4] != '-' || date[7] != '-') return false;

	int year, month, day;
	char dash1, dash2;
	std::stringstream ss(date);
	
	if (!(ss >> year >> dash1 >> month >> dash2 >> day)) return false;

	if (year < 0 || month < 1 || month > 12 || day < 1 || day > 31) return false;

	// Simple check for days in month
	if (month == 2) {
		bool isLeap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
		if (day > (isLeap ? 29 : 28)) return false;
	} else if (month == 4 || month == 6 || month == 9 || month == 11) {
		if (day > 30) return false;
	}
	return true;
}

bool BitcoinExchange::_isValidValue(const std::string& valueStr, float& value) {
	std::stringstream ss(valueStr);
	ss >> value;

	// 数字が1文字も読めてない or 余計なゴミが残ってるならNG
	if (ss.fail())
		return false;
	char leftover;
	if (ss >> leftover)
		return false;
	return true;
}

void BitcoinExchange::loadDatabase(const std::string& filename) {
	std::ifstream file(filename.c_str());
	if (!file.is_open()) {
		std::cerr << "Error: could not open database file." << std::endl;
		std::exit(1); // Or throw exception, but subject implies simple error handling
	}

	std::string line;
	std::getline(file, line); // Skip header "date,exchange_rate"

	while (std::getline(file, line)) {
		if (line.empty()) continue;
		size_t commaPos = line.find(',');
		if (commaPos == std::string::npos) continue;

		std::string date = _trim(line.substr(0, commaPos));
		std::string rateStr = _trim(line.substr(commaPos + 1));
		
		float rate = std::atof(rateStr.c_str());
		_database[date] = rate;
	}
	file.close();
}

void BitcoinExchange::processInput(const std::string& filename) {
	std::ifstream file(filename.c_str());
	if (!file.is_open()) {
		std::cerr << "Error: could not open file." << std::endl;
		std::exit(1);
	}

	std::string line;
	while (std::getline(file, line)) {
		std::string trimmedLine = _trim(line);
		if (trimmedLine == "date | value" || trimmedLine.empty())
			continue;

		size_t pipePos = trimmedLine.find('|');
		if (pipePos == std::string::npos) {
			std::cerr << "Error: bad input => " << line << std::endl;
			continue;
		}

		std::string date = _trim(trimmedLine.substr(0, pipePos));
		std::string valueStr = _trim(trimmedLine.substr(pipePos + 1));

		if (!_isValidDate(date)) {
			std::cerr << "Error: bad input => " << line << std::endl;
			continue;
		}

		float value;
		if (!_isValidValue(valueStr, value)) {
			std::cerr << "Error: bad input => " << line << std::endl;
			continue;
		}

		if (value <= 0) {
			std::cerr << "Error: not a positive number." << std::endl;
			continue;
		}
		if (value > 1000) {
			std::cerr << "Error: too large a number." << std::endl;
			continue;
		}

		std::map<std::string, float>::iterator it = _database.lower_bound(date);
		if (it == _database.end()) {
			if (_database.empty()) {
				std::cerr << "Error: no data in database." << std::endl;
				continue;
			}
			--it;
		} else if (it->first != date) {
			if (it == _database.begin()) {
				std::cerr << "Error: bad input => " << line << std::endl;
				continue;
			}
			--it;
		}

		std::cout << date << " => " << value << " = " << (value * it->second) << std::endl;
	}
}
