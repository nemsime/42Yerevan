#include "BitcoinExchange.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>

BitcoinExchange::BitcoinExchange() {
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange& other) : data(other.data) {
}

BitcoinExchange& BitcoinExchange::operator=(const BitcoinExchange& other) {
    data = other.data;
    return *this;
}

BitcoinExchange::~BitcoinExchange() {
}

void BitcoinExchange::loadData(const std::string& filename) {
    std::ifstream file(filename.c_str());
    if (!file.is_open()) {
        throw std::runtime_error("Error: could not open database");
    }

    std::string line;
    if (!std::getline(file, line) ||
        (line != "date,exchange_rate" && line != "date,exchange_rate\r")) {
        throw std::runtime_error("Error: invalid database header");
    }

    std::map<std::string, double> rates;
    while (std::getline(file, line)) {
        std::istringstream ss(line);
        std::string date;
        double rate;
        std::string extra;

        if (!std::getline(ss, date, ',') || date.empty() || !(ss >> rate) || (ss >> extra)) {
            throw std::runtime_error("Error: bad database row => " + line);
        }

        rates[date] = rate;
    }
    if (file.bad() || rates.empty()) {
        throw std::runtime_error("Error: could not read database");
    }
    data.swap(rates);
}

double BitcoinExchange::getRate(const std::string& date){
    std::map<std::string,double>::const_iterator it = data.upper_bound(date);
    if(it == data.begin())
        throw std::runtime_error("Error: bad input => " + date);
    --it;
    return it->second;
}
