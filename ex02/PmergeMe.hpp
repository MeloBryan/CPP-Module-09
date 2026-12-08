/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bmelo <bmelo@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 18:05:35 by bmelo             #+#    #+#             */
/*   Updated: 2026/12/07 19:02:13 by bmelo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PMERGEME_HPP
#define PMERGEME_HPP

#include <vector>
#include <deque>

class PmergeMe
{
    private :
        std::vector<int> _vec;
        std::deque<int> _deq;
        double _vecTimeUs;
        double _deqTimeUs;
        void mergeInsertSort(std::vector<int> &vec, int left, int right);
        void mergeInsertSort(std::deque<int> &deq, int left, int right);
    public :
        PmergeMe();
        PmergeMe(const std::vector<int> &vec);
        PmergeMe(const std::deque<int> &deq);
        PmergeMe(const PmergeMe &other);
        PmergeMe &operator=(const PmergeMe &other);
        ~PmergeMe();

        void sort();
        void sort(const std::vector<int> &vec);
        void sort(const std::deque<int> &deq);
        void printVector() const;
        void printDeque() const;
        void printTimeTaken() const;
        void processInput(int ac, char **av);
};

#endif