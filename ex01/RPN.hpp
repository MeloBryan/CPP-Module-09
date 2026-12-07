/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.hpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bmelo <bmelo@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 07:08:09 by bmelo             #+#    #+#             */
/*   Updated: 2026/12/07 16:50:46 by bmelo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RPN_HPP
#define RPN_HPP

#include <stack>
#include <sstream>
#include <cstdlib>
#include <cstdio>

class RPN
{
    private :
        std::stack<int> _stack;
        void processToken(const std::string &token);
        void isValidToken(const std::string &token) const;
        void evaluateExpression(const std::string &expression);
        void performOperation(char op);
    public :
        RPN();
        RPN(const std::string &expression);
        RPN(const RPN &other);
        RPN &operator=(const RPN &other);
        ~RPN();

        void printResult() const;
};

#endif