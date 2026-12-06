/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.cpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bmelo <bmelo@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 01:23:09 by bmelo             #+#    #+#             */
/*   Updated: 2026/12/06 01:40:11 by bmelo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "BitcoinExchange.hpp"
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <cctype>

BitcoinExchange::BitcoinExchange() {}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &other) : _db(other._db) {}

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &other)
{
    if (this != &other)
        _db = other._db;
    return (*this);
}

BitcoinExchange::~BitcoinExchange() {}

void BitcoinExchange::loadDatabase(const std::string &dbFilename)
{
    std::ifstream file(dbFilename.c_str());
    if (!file.is_open())
    {
        std::cerr << "Error: could not open file." << std::endl;
        return;
    }
    std::string line;
    std::getline(file, line);
    while (std::getline(file, line))
    {
        size_t comma = line.find(',');
        if (comma == std::string::npos)
            continue;
        std::string date = line.substr(0, comma);
        double rate = std::strtod(line.substr(comma + 1).c_str(), NULL);
        _db[date] = rate;
    }
}

bool BitcoinExchange::isValidDate(const std::string &date) const
{
    if (date.length() != 10 || date[4] != '-' || date[7] != '-')
        return false;
    for (size_t i=0;i<date.length();i++)
    {
        if (i == 4 || i == 7)
            continue;
        if (!std::isdigit(static_cast<unsigned char>(date[i])))
            return false;
    }
    int year = std::atoi(date.substr(0, 4).c_str());
    int month = std::atoi(date.substr(5, 2).c_str());
    int day = std::atoi(date.substr(8, 2).c_str());
    if (month < 1 || month > 12 || day < 1 || day > 31)
        return false;
    int daysInMonth[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool isLeap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
    if (isLeap)
        daysInMonth[1] = 29;
    return day <= daysInMonth[month - 1];
}

bool BitcoinExchange::isValidValue(const std::string &str, double &outValue) const
{
    if (str.empty())
    {
        std::cerr << "Error: bad input => " << str << std::endl;
        return false;
    }
    for (size_t i=0;i<str.length();++i)
    {
        if (std::isspace(static_cast<unsigned char>(str[i])))
        {
            std::cerr << "Error: bad input => " << str << std::endl;
            return false;
        }
    }
    char *endPtr = NULL;
    outValue = std::strtod(str.c_str(), &endPtr);
    if (*endPtr != '\0' || endPtr == str.c_str() ||
        str == "." || str == "+" || str == "-" || str == "+." || str == "-.")
    {
        std::cerr << "Error: bad input => " << str << std::endl;
        return false;
    }
    if (outValue < 0.0)
    {
        std::cerr << "Error: not a positive number." << std::endl;
        return false;
    }
    if (outValue > 1000.0)
    {
        std::cerr << "Error: too large a number." << std::endl;
        return false;
    }
    return true;
}

bool BitcoinExchange::isLineEmpty(const std::string &line) const
{
    for (size_t i=0;i<line.length();i++)
    {
        if (!std::isspace(static_cast<unsigned char>(line[i])))
            return false;
    }
    return true;
}

void BitcoinExchange::processInputFile(const std::string &filename) const
{
    if (_db.empty())
    {
        std::cerr << "Error: database is empty." << std::endl;
        return;
    }
    std::ifstream file(filename.c_str());
    if (!file.is_open())
    {
        std::cerr << "Error: could not open file." << std::endl;
        return;
    }
    std::string line;
    bool isFirstLine = true;
    bool hasContent = false;
    while (std::getline(file, line))
    {
        if (isLineEmpty(line))
            continue;
        if (isFirstLine)
        {
            isFirstLine = false;
            if (line == "date | value")
                continue;
        }
        hasContent = true;
        size_t sep = line.find(" | ");
        if (sep == std::string::npos)
        {
            std::cerr << "Error: bad input => " << line << std::endl;
            continue;
        }
        std::string date = line.substr(0, sep);
        std::string valStr = line.substr(sep + 3);
        if (!isValidDate(date))
        {
                std::cerr << "Error: bad input => " << date << std::endl;
                continue;
        }
        double value = 0.0;
        if (!isValidValue(valStr, value))
                continue;
        std::map<std::string, double>::const_iterator it = _db.lower_bound(date);
        if (it == _db.end() || it->first != date)
        {
            if (it == _db.begin())
            {
                std::cerr << "Error: date too early => " << date << std::endl;
                continue;
            }
            --it;
        }
        std::cout << date << " => " << value << " = " << (value * it->second) << std::endl;
    }
    if (!hasContent)
        std::cerr << "Error: file is empty." << std::endl;
}