/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   BitcoinExchange.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bmelo <bmelo@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 22:05:12 by bmelo             #+#    #+#             */
/*   Updated: 2026/12/06 01:34:32 by bmelo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BITCOINEXCHANGE_HPP
#define BITCOINEXCHANGE_HPP

#include <map>
#include <string>

class BitcoinExchange
{
    private :
        std::map<std::string, double> _db;
        bool isValidDate(const std::string &date) const;
        bool isValidValue(const std::string &std, double &outValue) const;
        bool isLineEmpty(const std::string &line) const;
    public :
        BitcoinExchange();
        BitcoinExchange(const BitcoinExchange &other);
        BitcoinExchange &operator=(const BitcoinExchange &copy);
        ~BitcoinExchange();

        void loadDatabase(const std::string &dbFilename);
        void processInputFile(const std::string &filename) const;
};

#endif