#ifndef PMERGEME_HPP
# define PMERGEME_HPP

# include <vector>
# include <deque>
# include <string>
# include <iostream>
# include <ctime>
# include <algorithm>
# include <climits>
# include <cstdlib>
# include <sstream>
# include <iomanip>
# include <cctype>
# include <exception>

// Ford-Johnson (Merge-Insertion Sort) Implementation
// 
// This class implements the Ford-Johnson algorithm to sort a sequence of positive integers.
// It uses two different STL containers: std::vector and std::deque.
// The goal is to compare the performance of the same algorithm on different containers.
//
// Algorithm Steps:
// 1. Pair elements and compare them to find larger (a) and smaller (b) elements.
// 2. Recursively sort the larger elements (main chain).
// 3. Insert the smaller elements into the main chain using binary search.
//    The insertion order is determined by Jacobsthal numbers to minimize comparisons.

class PmergeMe {
	private:
		// Containers for sorting
		std::vector<int>	_vectorData;
		std::deque<int>		_dequeData;

		// Timing results
		double				_vectorTime;
		double				_dequeTime;

		// Helper functions for Vector
		void	_sortVector(std::vector<int>& arr);
		
		// Helper functions for Deque
		void	_sortDeque(std::deque<int>& arr);

		// Shared helpers
		// Generates Jacobsthal sequence up to n
		std::vector<int> _generateJacobsthal(int n);

	public:
		// Orthodox Canonical Form
		PmergeMe();
		PmergeMe(const PmergeMe& other);
		PmergeMe& operator=(const PmergeMe& other);
		~PmergeMe();

		// Main execution method
		// Parses arguments, runs both sorts, and prints results.
		void	run(int argc, char** argv);
		
		// Exception class
		class ErrorException : public std::exception {
			public:
				virtual const char* what() const throw();
		};
};

#endif
