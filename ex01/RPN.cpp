/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RPN.cpp                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bmelo <bmelo@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 07:19:28 by bmelo             #+#    #+#             */
/*   Updated: 2026/12/07 16:50:49 by bmelo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RPN.hpp"
#include <iostream>

RPN::RPN() {}

RPN::RPN(const RPN &other) : _stack(other._stack) {}

RPN &RPN::operator=(const RPN &other)
{
    if (this != &other)
        _stack = other._stack;
    return *this;
}

RPN::RPN(const std::string &expression)
{
    evaluateExpression(expression);
}

void RPN::processToken(const std::string &token)
{
    if (token == "+" || token == "-" || token == "*" || token == "/")
        performOperation(token[0]);
    else
        _stack.push(std::atoi(token.c_str()));
}

void RPN::performOperation(char op)
{
    if (_stack.size() < 2)
    {
        std::cerr << "Error: Not enough operands for operatipon " << op << std::endl;
        return;
    }
    if (op == '/' && _stack.top() == 0)
    {
        std::cerr << "Error: Division by zero" << std::endl;
        return;
    }
    if (op == '+')
    {
        int b = _stack.top();_stack.pop();
        int a = _stack.top();_stack.pop();
        _stack.push(a + b);
    }
    else if (op == '-')
    {
        int b = _stack.top();_stack.pop();
        int a = _stack.top();_stack.pop();
        _stack.push(a - b);
    }
    else if (op == '*')
    {
        int b = _stack.top();_stack.pop();
        int a = _stack.top();_stack.pop();
        _stack.push(a * b);
    }
    else if (op == '/')
    {
        int b = _stack.top();_stack.pop();
        int a = _stack.top();_stack.pop();
        _stack.push(a / b);
    }
}

void RPN::evaluateExpression(const std::string &expression)
{
    std::istringstream iss(expression);
    std::string token;
    while (iss >> token)
    {
        isValidToken(token);
        processToken(token);
    }
}

void RPN::isValidToken(const std::string &token) const
{
    if (token != "+" && token != "-" && token != "*" && token != "/" && (token.length() != 1 || !std::isdigit(token[0])))
    {
        std::cerr << "Error: Invalid token: " << token << std::endl;
        return;
    }
}

void RPN::printResult() const
{
    if (_stack.size() != 1)
    {
        std::cerr << "Error: Invalid expression" << std::endl;
        return;
    }
    printf("%d\n", _stack.top());
}

RPN::~RPN() {}
