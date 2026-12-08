/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   PmergeMe.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: bmelo <bmelo@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 18:17:47 by bmelo             #+#    #+#             */
/*   Updated: 2026/12/08 20:44:42 by bmelo            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "PmergeMe.hpp"
#include <iostream>
#include <sys/time.h>
#include <algorithm>
#include <stdexcept>
#include <cstdlib>
#include <climits>
#include <cerrno>

PmergeMe::PmergeMe() : _vecTimeUs(0), _deqTimeUs(0){}

PmergeMe::PmergeMe(const std::vector<int> &vec) : _vec(vec), _vecTimeUs(0), _deqTimeUs(0) {}

PmergeMe::PmergeMe(const std::deque<int> &deq) : _deq(deq), _vecTimeUs(0), _deqTimeUs(0) {}

PmergeMe::PmergeMe(const PmergeMe &other) : _vec(other._vec), _deq(other._deq), _vecTimeUs(other._vecTimeUs), _deqTimeUs(other._deqTimeUs){}

PmergeMe &PmergeMe::operator=(const PmergeMe &other)
{
    if (this != &other)
    {
        _vec = other._vec;
        _deq = other._deq;
        _vecTimeUs = other._vecTimeUs;
        _deqTimeUs = other._deqTimeUs;
    }
    return (*this);
}

void PmergeMe::sort()
{
    _vecTimeUs = 0;
    _deqTimeUs = 0;

    if (!_vec.empty())
    {
        struct timeval start, end;
        gettimeofday(&start, NULL);
        mergeInsertSort(_vec, 0, static_cast<int>(_vec.size()) - 1);
        gettimeofday(&end, NULL);
        _vecTimeUs = (end.tv_sec - start.tv_sec) * 1e6 + (end.tv_usec - start.tv_usec);
    }

    if (!_deq.empty())
    {
        struct timeval start, end;
        gettimeofday(&start, NULL);
        mergeInsertSort(_deq, 0, static_cast<int>(_deq.size()) - 1);
        gettimeofday(&end, NULL);
        _deqTimeUs = (end.tv_sec - start.tv_sec) * 1e6 + (end.tv_usec - start.tv_usec);
    }
}

void PmergeMe::sort(const std::vector<int> &vec)
{
    _vec = vec;
    _vecTimeUs = 0;
    if (_vec.empty())
        return;

    struct timeval start, end;
    gettimeofday(&start, NULL);
    mergeInsertSort(_vec, 0, static_cast<int>(_vec.size()) - 1);
    gettimeofday(&end, NULL);
    _vecTimeUs = (end.tv_sec - start.tv_sec) * 1e6 + (end.tv_usec - start.tv_usec);
}

void PmergeMe::sort(const std::deque<int> &deq)
{
    _deq = deq;
    _deqTimeUs = 0;
    if (_deq.empty())
        return;

    struct timeval start, end;
    gettimeofday(&start, NULL);
    mergeInsertSort(_deq, 0, static_cast<int>(_deq.size()) - 1);
    gettimeofday(&end, NULL);
    _deqTimeUs = (end.tv_sec - start.tv_sec) * 1e6 + (end.tv_usec - start.tv_usec);
}

void PmergeMe::printVector() const
{
    for (size_t i=0;i<_vec.size();++i)
    {
        std::cout << _vec[i] << " ";
    }
    std::cout << std::endl;
}

void PmergeMe::printDeque() const
{
    for (size_t i=0;i<_deq.size();++i)
    {
        std::cout << _deq[i] << " ";
    }
    std::cout << std::endl;
}

void PmergeMe::mergeInsertSort(std::vector<int> &vec, int left, int right)
{
    if (left < right)
    {
        if (static_cast<long>(right) - static_cast<long>(left) <= 10)
        {
            std::sort(vec.begin() + left, vec.begin() + right + 1);
        }
        else
        {
            int mid = left + (right - left) / 2;
            mergeInsertSort(vec, left, mid);
            mergeInsertSort(vec, mid + 1, right);
            std::inplace_merge(vec.begin() + left, vec.begin() + mid + 1, vec.begin() + right + 1);
        }
    }
}

void PmergeMe::mergeInsertSort(std::deque<int> &deq, int left, int right)
{
    if (left < right)
    {
        if (static_cast<long>(right) - static_cast<long>(left) <= 10)
        {
            std::sort(deq.begin() + left, deq.begin() + right + 1);
        }
        else
        {
            int mid = left + (right - left) / 2;
            mergeInsertSort(deq, left, mid);
            mergeInsertSort(deq, mid + 1, right);
            std::inplace_merge(deq.begin() + left, deq.begin() + mid + 1, deq.begin() + right + 1);
        }
    }
}
void PmergeMe::printTimeTaken() const
{
    std::cout << "Time to process a range of " << _vec.size()
              << " elements with std::vector : " << _vecTimeUs << " us" << std::endl;
    std::cout << "Time to process a range of " << _deq.size()
              << " elements with std::deque : " << _deqTimeUs << " us" << std::endl;
}

void PmergeMe::processInput(int ac, char **av)
{
    std::vector<int> vec;
    std::deque<int> deq;
    
    for (int i = 1; i < ac; ++i)
    {
        try
        {
            if (av[1][0] == '\0')
            {
                throw std::invalid_argument("Empty argument");
            }
            errno = 0;
            char *endptr = NULL;
            long val = std::strtol(av[i], &endptr, 10);
            if (errno == ERANGE || val > INT_MAX)
            {
                throw std::out_of_range("Out of range");
            }
            if (endptr == av[i] || *endptr != '\0' || val < 0 )
            {
                throw std::invalid_argument("Invalid argument");
            }
            int num = static_cast<int>(val);
            vec.push_back(num);
            deq.push_back(num);
        }
        catch (const std::invalid_argument &e)
        {
            std::cerr << "Error: Invalid argument '" << av[i] << "'." << std::endl;
            exit(1);
        }
        catch (const std::out_of_range &e)
        {
            std::cerr << "Error: Argument '" << av[i] << "' is out of range." << std::endl;
            exit(1);
        }
    }
    _vec = vec;
    _deq = deq;
}

PmergeMe::~PmergeMe() {}

