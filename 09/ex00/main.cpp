#include "BitcoinExchange.hpp"
#include <cstdlib>
#include <exception>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

static bool isValidDate(const std::string& date){
    if(date.size() != 10 || date[4] != '-' || date[7] != '-')
        return false;

    for(std::string::size_type i = 0; i < date.size(); ++i){
        if(i == 4 || i == 7)
            continue;
        if(date[i] < '0' || date[i] > '9')
            return false;
    }

    const int year = std::atoi(date.substr(0, 4).c_str());
    const int month = std::atoi(date.substr(5, 2).c_str());
    const int day = std::atoi(date.substr(8, 2).c_str());
    if(year == 0 || month < 1 || month > 12)
        return false;

    const int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    const bool leapYear = year % 400 == 0 || (year % 4 == 0 && year % 100 != 0);
    int maxDay = daysInMonth[month - 1];
    if(month == 2 && leapYear)
        maxDay = 29;
    return day >= 1 && day <= maxDay;
}

int main(int argc, char** argv){
    if(argc != 2){
        std::cout << "Error: could not open file." << std::endl;
        return 1;
    }
    std::ifstream file(argv[1]);
    if(!file.is_open()){
        std::cout << "Error: could not open file." << std::endl;
        return 1;
    }
    std::string line;
    if(!std::getline(file, line) ||
       (line != "date | value" && line != "date | value\r")){
        std::cout << "Error: could not read file" << std::endl;
        return 1;
    }
    BitcoinExchange exchange;
    try {
        exchange.loadData("data.csv");
    } catch(const std::exception& error){
        std::cout << error.what() << std::endl;
        return 1;
    }
    while(std::getline(file, line)){
        std::string date;
        char delimiter;
        double value;
        std::string extra;
        std::istringstream ss(line);
        if(!(ss >> date >> delimiter >> value) || delimiter != '|' || (ss >> extra) || !isValidDate(date)){
            std::cout << "Error: bad input => " << line << std::endl;
            continue;
        }
        if(value < 0){
            std::cout << "Error: not a positive number." << std::endl;
            continue;
        }
        if(value > 1000){
            std::cout << "Error: too large a number." << std::endl;
            continue;
        }
        try {
            const double result = exchange.getRate(date) * value;
            std::cout << date << " => " << value << " = " << result << std::endl;
        } catch(const std::exception& error){
            std::cout << error.what() << std::endl;
        }
    }
    if(file.bad()){
        std::cout << "Error: could not read file" << std::endl;
        return 1;
    }
    return 0;
}
