#include "PmergeMe.hpp"

// =============================================================================
// Orthodox Canonical Form
// =============================================================================

PmergeMe::PmergeMe() : _vectorTime(0), _dequeTime(0) {}

PmergeMe::PmergeMe(const PmergeMe& other) {
	*this = other;
}

PmergeMe& PmergeMe::operator=(const PmergeMe& other) {
	if (this != &other) {
		_vectorData = other._vectorData;
		_dequeData = other._dequeData;
		_vectorTime = other._vectorTime;
		_dequeTime = other._dequeTime;
	}
	return *this;
}

PmergeMe::~PmergeMe() {}

const char* PmergeMe::ErrorException::what() const throw() {
	return "Error";
}

// =============================================================================
// Helper Functions
// =============================================================================

// Generates Jacobsthal numbers: 0, 1, 1, 3, 5, 11, 21, ...
// Used to determine the optimal insertion order.
std::vector<int> PmergeMe::_generateJacobsthal(int n) {
	std::vector<int> jacobsthal;
	jacobsthal.push_back(0);
	jacobsthal.push_back(1);
	int i = 2;
	while (true) {
		int next = jacobsthal[i - 1] + 2 * jacobsthal[i - 2];
		jacobsthal.push_back(next);
		if (next >= n) break;
		i++;
	}
	return jacobsthal;
}

// =============================================================================
// Vector Implementation
// =============================================================================

// Recursive Ford-Johnson Sort for Vector
void PmergeMe::_sortVector(std::vector<int>& arr) {
	if (arr.size() <= 1) return;

	// Step 1: Pair elements and compare
	std::vector<std::pair<int, int> > pairs;
	std::vector<int> largerElements;
	int straggler = -1; // Element left over if size is odd
	bool hasStraggler = (arr.size() % 2 != 0);

	if (hasStraggler) {
		straggler = arr.back();
	}

	for (size_t i = 0; i < arr.size() - (hasStraggler ? 1 : 0); i += 2) {
		int first = arr[i];
		int second = arr[i + 1];
		if (first > second) {
			pairs.push_back(std::make_pair(first, second));
			largerElements.push_back(first);
		} else {
			pairs.push_back(std::make_pair(second, first));
			largerElements.push_back(second);
		}
	}

	// Step 2: Recursively sort the larger elements
	_sortVector(largerElements);

	// Step 3: Insert the smaller elements into the sorted main chain
	// The 'largerElements' is now our sorted main chain (S).
	// We need to insert the 'second' elements from pairs (pending elements) into S.
	
	// Reconstruct the main chain and pending elements based on the sorted larger elements
	std::vector<int> mainChain = largerElements;
	std::vector<int> pending;
	
	// We need to map which pending element belongs to which larger element.
	// Since 'pairs' is not sorted, but we know the values.
	// Optimization: In a full implementation, we would track indices.
	// Here, for simplicity and correctness with duplicates, we can search in pairs.
	// However, searching is O(N). To keep O(N log N), we should have tracked the pairing better.
	// A common way is to store iterators or indices.
	// Given the constraints and the nature of "positive integers", let's assume we can find the pair.
	// BUT, duplicate values make simple value search ambiguous.
	// Correct approach: The recursive call sorts the values. We need to know the original pairing.
	// Let's refine:
	// We passed 'largerElements' by value (copy) to recursion? No, we need the sorted result.
	// 'largerElements' is sorted after the call.
	// We need to retrieve the corresponding 'small' for each 'large' in the sorted 'largerElements'.
	
	// To handle this correctly without complex index tracking classes:
	// We can iterate through the sorted 'mainChain'. For each element, find it in 'pairs' and get its partner.
	// To handle duplicates, we can mark pairs as "used".
	
	// Create a temporary list of pending elements ordered by their partner's position in mainChain is NOT correct.
	// The pending elements are: b1, b2, b3... where pair i is (ai, bi).
	// After recursion, we have a sorted sequence of a's: a_pi(1), a_pi(2)...
	// We insert b_pi(1) first (it's guaranteed to be smaller than a_pi(1)).
	// Then we insert the rest using Jacobsthal groups.

	// Let's rebuild 'pending' array such that pending[i] is the pair of mainChain[i].
	// Note: The first element of mainChain (smallest large) has a partner that is smaller than it.
	// Actually, in standard FJ:
	// S = {b1, a1, a2, ...} (b1 is inserted immediately as it's < a1)
	// Then we insert b3, then b2. Then b5, b4.
	
	// Let's match up the pairs again.
	std::vector<int> reorderedPending;
	std::vector<bool> pairUsed(pairs.size(), false);
	
	for (size_t i = 0; i < mainChain.size(); ++i) {
		int largeVal = mainChain[i];
		for (size_t j = 0; j < pairs.size(); ++j) {
			if (!pairUsed[j] && pairs[j].first == largeVal) {
				reorderedPending.push_back(pairs[j].second);
				pairUsed[j] = true;
				break;
			}
		}
	}

	// Now 'mainChain' is sorted: a1, a2, a3...
	// 'reorderedPending' corresponds to: b1, b2, b3... (where bi paired with ai)
	
	// Insert b1 at the start (it is < a1, and a1 is the smallest of a's).
	// Actually, we insert into the main chain.
	// We can insert b1 at the very beginning immediately.
	mainChain.insert(mainChain.begin(), reorderedPending[0]);
	
	// Now we have S = {b1, a1, a2, ...}
	// The remaining pending elements are b2, b3...
	// We insert them in Jacobsthal order.
	// Jacobsthal diffs: 2, 2, 6, 10, 22...
	// Groups: 3, then (5, 4), then (11..6), etc.
	// Note: indices in reorderedPending are 0-based. b1 is at index 0.
	// We already inserted index 0. We need to insert indices 1..size-1.
	
	std::vector<int> jacob = _generateJacobsthal(reorderedPending.size());
	
	// We process groups based on Jacobsthal numbers.
	// The sequence of indices to insert:
	// J(3)=3. Insert b3, then b2.
	// J(4)=5. Insert b5, b4.
	// J(5)=11. Insert b11...b6.
	
	// 'jacob' contains: 0, 1, 1, 3, 5, 11...
	// We start using J(3) which is 3.
	// But we only have pending elements up to size-1.
	
	size_t pendingCount = reorderedPending.size();
	size_t k = 3; // Start from J(3)
	size_t lastInsertedIndex = 0; // We already inserted b1 (index 0)

	while (lastInsertedIndex < pendingCount - 1) {
		size_t currentJacob = jacob[k];
		// Limit to actual size
		if (currentJacob >= pendingCount) {
			currentJacob = pendingCount; // One past the last index effectively? No, index is size-1.
			// If pendingCount is 5 (indices 0..4), and J is 5. We want to insert b5? No, b4.
			// Let's treat currentJacob as the 1-based index limit.
		}
		
		// We want to insert from currentJacob-1 down to lastInsertedIndex + 1
		// Example: lastInserted=0. J=3. We insert indices 2, then 1. (b3, b2)
		
		size_t limit = currentJacob;
		if (limit > pendingCount) limit = pendingCount;
		
		for (size_t i = limit - 1; i > lastInsertedIndex; --i) {
			int valToInsert = reorderedPending[i];
			
			// We binary search in mainChain.
			// The upper bound for search is determined by the position of the corresponding 'a'.
			// The partner 'a' is mainChain[???].
			// Wait, mainChain is growing.
			// The partner 'a' was originally at index 'i' in the 'largerElements' array.
			// In the current 'mainChain', 'a' is somewhere.
			// But we know 'b_i' < 'a_i'.
			// So we can search up to the current position of 'a_i'.
			// Finding 'a_i' in mainChain is slow O(N).
			// Optimization: We know that 'a_i' is larger than all 'a_j' for j < i.
			// And we have inserted some 'b's.
			// Actually, we can just binary search the *entire* valid range of mainChain up to 'a_i'.
			// But since we don't track 'a_i' index efficiently, and we know 'b_i' < 'a_i', 
			// and 'a_i' is definitely in the chain...
			// Let's just use std::upper_bound on the whole chain?
			// No, that's inefficient if we search too far, but correct.
			// To be strictly FJ, we search up to a_i.
			// Let's find a_i.
			// Since we are doing this for "perfect implementation", let's try to find a_i efficiently?
			// Without complex structures, finding a_i is O(N).
			// However, we know that a_i is at index `i + (number of b's inserted before it)`.
			// But the b's inserted before it are not necessarily before it in the chain.
			// Let's just find the iterator to a_i.
			
			// Find partner 'a' (which is largerElements[i]) in mainChain.
			// Note: largerElements[i] is the value.
			// Since values can be duplicate, we must be careful.
			// But we are inserting b_i which corresponds to a specific instance of a_i.
			// If we just search for value a_i, we might find the wrong one (e.g. a_j where j < i).
			// But a_j <= a_i since largerElements is sorted.
			// If a_j == a_i, it doesn't matter much which one we pick as bound, as long as b_i < a_i.
			// So finding the *first* occurrence of largerElements[i] is safe?
			// Or the last?
			// b_i < a_i. So we can search up to a_i.
			
			int partnerA = largerElements[i];
			std::vector<int>::iterator itA = std::lower_bound(mainChain.begin(), mainChain.end(), partnerA);
			// itA points to the first element >= partnerA.
			// Since b_i < partnerA, the insertion point must be before itA.
			
			std::vector<int>::iterator pos = std::upper_bound(mainChain.begin(), itA, valToInsert);
			mainChain.insert(pos, valToInsert);
		}
		
		lastInsertedIndex = limit - 1;
		k++;
	}

	// Finally, if there was a straggler, insert it.
	if (hasStraggler) {
		std::vector<int>::iterator pos = std::upper_bound(mainChain.begin(), mainChain.end(), straggler);
		mainChain.insert(pos, straggler);
	}

	arr = mainChain;
}

// =============================================================================
// Deque Implementation
// =============================================================================

// Recursive Ford-Johnson Sort for Deque
// Logic is identical to Vector, just using Deque iterators and methods.
void PmergeMe::_sortDeque(std::deque<int>& arr) {
	if (arr.size() <= 1) return;

	std::deque<std::pair<int, int> > pairs;
	std::deque<int> largerElements;
	int straggler = -1;
	bool hasStraggler = (arr.size() % 2 != 0);

	if (hasStraggler) {
		straggler = arr.back();
	}

	for (size_t i = 0; i < arr.size() - (hasStraggler ? 1 : 0); i += 2) {
		int first = arr[i];
		int second = arr[i + 1];
		if (first > second) {
			pairs.push_back(std::make_pair(first, second));
			largerElements.push_back(first);
		} else {
			pairs.push_back(std::make_pair(second, first));
			largerElements.push_back(second);
		}
	}

	_sortDeque(largerElements);

	std::deque<int> mainChain = largerElements;
	std::deque<int> pending;
	std::deque<bool> pairUsed(pairs.size(), false);
	
	for (size_t i = 0; i < mainChain.size(); ++i) {
		int largeVal = mainChain[i];
		for (size_t j = 0; j < pairs.size(); ++j) {
			if (!pairUsed[j] && pairs[j].first == largeVal) {
				pending.push_back(pairs[j].second);
				pairUsed[j] = true;
				break;
			}
		}
	}

	mainChain.insert(mainChain.begin(), pending[0]);
	
	std::vector<int> jacob = _generateJacobsthal(pending.size());
	
	size_t pendingCount = pending.size();
	size_t k = 3;
	size_t lastInsertedIndex = 0;

	while (lastInsertedIndex < pendingCount - 1) {
		size_t currentJacob = jacob[k];
		if (currentJacob >= pendingCount) {
			currentJacob = pendingCount;
		}
		
		size_t limit = currentJacob;
		if (limit > pendingCount) limit = pendingCount;
		
		for (size_t i = limit - 1; i > lastInsertedIndex; --i) {
			int valToInsert = pending[i];
			int partnerA = largerElements[i];
			
			// Deque iterators are random access, so lower_bound works efficiently?
			// std::lower_bound works with forward iterators, but is O(log N) comparisons.
			// However, for non-random-access iterators, it does linear steps.
			// std::deque iterators ARE random access. So it is O(log N).
			
			std::deque<int>::iterator itA = std::lower_bound(mainChain.begin(), mainChain.end(), partnerA);
			std::deque<int>::iterator pos = std::upper_bound(mainChain.begin(), itA, valToInsert);
			mainChain.insert(pos, valToInsert);
		}
		
		lastInsertedIndex = limit - 1;
		k++;
	}

	if (hasStraggler) {
		std::deque<int>::iterator pos = std::upper_bound(mainChain.begin(), mainChain.end(), straggler);
		mainChain.insert(pos, straggler);
	}

	arr = mainChain;
}

// =============================================================================
// Main Logic
// =============================================================================

void PmergeMe::run(int argc, char** argv) {
	// 1. Parse Input
	for (int i = 1; i < argc; ++i) {
		std::string arg = argv[i];
		// Check for empty string
		if (arg.empty()) throw ErrorException();
		
		// Check for non-digits (allow only positive integers, no sign or + sign)
		// Subject says "positive integer sequence". 
		// We reject 0, negative numbers, and explicit signs like +1.
		for (size_t j = 0; j < arg.length(); ++j) {
			if (!isdigit(arg[j])) throw ErrorException();
		}

		// Convert and check overflow
		long val;
		std::stringstream ss(arg);
		ss >> val;
		if (ss.fail() || !ss.eof()) throw ErrorException(); // Should parse fully
		
		// Must be strictly positive (> 0) and within int range
		if (val <= 0 || val > INT_MAX) throw ErrorException();

		_vectorData.push_back(static_cast<int>(val));
		_dequeData.push_back(static_cast<int>(val));
	}

	if (_vectorData.empty()) throw ErrorException();

	// 2. Print Before
	std::cout << "Before: ";
	for (size_t i = 0; i < _vectorData.size(); ++i) {
		std::cout << _vectorData[i] << (i == _vectorData.size() - 1 ? "" : " ");
	}
	std::cout << std::endl;

	// 3. Sort Vector & Measure Time
	clock_t startV = clock();
	_sortVector(_vectorData);
	clock_t endV = clock();
	_vectorTime = static_cast<double>(endV - startV) / CLOCKS_PER_SEC * 1000000; // microseconds

	// 4. Sort Deque & Measure Time
	clock_t startD = clock();
	_sortDeque(_dequeData);
	clock_t endD = clock();
	_dequeTime = static_cast<double>(endD - startD) / CLOCKS_PER_SEC * 1000000; // microseconds

	// 5. Print After
	std::cout << "After:  ";
	for (size_t i = 0; i < _vectorData.size(); ++i) {
		std::cout << _vectorData[i] << (i == _vectorData.size() - 1 ? "" : " ");
	}
	std::cout << std::endl;

	// 6. Verify sorted (Optional check for correctness, silent in production unless debugging)
	// for (size_t i = 0; i < _vectorData.size() - 1; ++i) {
	// 	if (_vectorData[i] > _vectorData[i+1]) std::cerr << "SORT ERROR!" << std::endl;
	// }

	// 7. Print Times
	std::cout << "Time to process a range of " << _vectorData.size() 
			  << " elements with std::vector : " << std::fixed << std::setprecision(5) << _vectorTime << " us" << std::endl;
	std::cout << "Time to process a range of " << _dequeData.size() 
			  << " elements with std::deque  : " << std::fixed << std::setprecision(5) << _dequeTime << " us" << std::endl;
}
