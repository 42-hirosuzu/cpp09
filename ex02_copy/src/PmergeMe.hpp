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

// Ford-Johnson (Merge-Insertion Sort) 実装クラス
// 
// このクラスは、正の整数列をソートするために Ford-Johnson アルゴリズム（merge-insertion sort）を実装します。
// 2つの異なる STL コンテナ（std::vector と std::deque）を使用し、それぞれのパフォーマンスを比較することを目的としています。
//
// アルゴリズムの手順:
// 1. 要素をペアにし、比較して大きい要素（a）と小さい要素（b）に分けます。
// 2. 大きい要素（メインチェーン）を再帰的にソートします。
// 3. 小さい要素を、Jacobsthal 数列に基づいた順序で、二分探索を用いてメインチェーンに挿入します。
//    これにより、比較回数を理論的な最小値に近づけます。

class PmergeMe {
	private:
		// ソートに使用するコンテナ
		std::vector<int>	_vectorData;
		std::deque<int>		_dequeData;

		// 計測時間（マイクロ秒）
		double				_vectorTime;
		double				_dequeTime;

		// Vector 用のヘルパー関数
		void	_sortVector(std::vector<int>& arr);
		
		// Deque 用のヘルパー関数
		void	_sortDeque(std::deque<int>& arr);

		// 共通のヘルパー関数
		// n までの Jacobsthal 数列を生成します（挿入順序の決定に使用）
		std::vector<int> _generateJacobsthal(int n);

	public:
		// Orthodox Canonical Form (OCF)
		PmergeMe();
		PmergeMe(const PmergeMe& other);
		PmergeMe& operator=(const PmergeMe& other);
		~PmergeMe();

		// メイン実行メソッド
		// 引数をパースし、両方のコンテナでソートを実行し、結果を出力します。
		void	run(int argc, char** argv);
		
		// 例外クラス
		class ErrorException : public std::exception {
			public:
				virtual const char* what() const throw();
		};
};

#endif
