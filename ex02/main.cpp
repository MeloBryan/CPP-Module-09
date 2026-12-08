/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bmelo <bmelo@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 18:34:52 by bmelo             #+#    #+#             */
/*   Updated: 2026/12/07 19:03:12 by bmelo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"
#include <iostream>

int main(int ac, char **av)
{
    if (ac < 2)
    {
        std::cerr << "Error: No arguments provided." << std::endl;
        return (1);
    }
    PmergeMe sorter;
    sorter.processInput(ac, av);
    std::cout << "Before: ";
    sorter.printVector();
    sorter.sort();
    std::cout << "After: ";
    sorter.printVector();
    sorter.printTimeTaken();
    return (0);
}