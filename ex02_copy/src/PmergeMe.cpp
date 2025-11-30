#include "PmergeMe.hpp"

// === デバッグ用: 比較回数カウント ===
// 提出時はこの変数の使用箇所をコメントアウトすること
static size_t g_cmp_count = 0;

static bool lessCount(int a, int b) {
	++g_cmp_count;
	return a < b;
}

// deque 用の比較関数（ロジックは同じ）
static bool lessCountDeque(int a, int b) {
	// deque でも比較回数をカウントしたい場合はここも有効化する
	// ++g_cmp_count; 
	return a < b;
}

// =============================================================================
// Orthodox Canonical Form (OCF)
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
// ヘルパー関数
// =============================================================================

// Jacobsthal 数列を生成: 0, 1, 1, 3, 5, 11, 21, ...
// これを使って、ペンディングチェーン（min群）からメインチェーンへの最適な挿入順序を決定する。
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
// Vector 実装
// =============================================================================

// Vector 用の再帰的 Ford-Johnson ソート
void PmergeMe::_sortVector(std::vector<int>& arr) {
	// ベースケース: 要素が1つ以下ならソート済み
	if (arr.size() <= 1) return;

	// Step 1: 要素をペアにして比較する
	// (a1, b1), (a2, b2), ... ここで a > b となるように swap する
	std::vector<std::pair<int, int> > pairs;
	std::vector<int> largerElements; // メインチェーンの候補 (a群)
	int straggler = -1; // 要素数が奇数の場合の余り
	bool hasStraggler = (arr.size() % 2 != 0);

	if (hasStraggler) {
		straggler = arr.back();
	}

	// ペアを作って比較
	for (size_t i = 0; i < arr.size() - (hasStraggler ? 1 : 0); i += 2) {
		int first = arr[i];
		int second = arr[i + 1];
		// 比較回数カウント付きの比較
		if (lessCount(second, first)) { // second < first -> first is larger
			pairs.push_back(std::make_pair(first, second));
			largerElements.push_back(first);
		} else {
			pairs.push_back(std::make_pair(second, first));
			largerElements.push_back(second);
		}
	}

	// Step 2: 大きい要素（a群）を再帰的にソートする
	// これによりメインチェーン S が作られる
	_sortVector(largerElements);

	// Step 3: 小さい要素（b群）をメインチェーンに挿入する
	// largerElements はソート済みのメインチェーンになっている
	
	std::vector<int> mainChain = largerElements;
	std::vector<int> pending; // b群
	
	// ペア情報を使って、ソートされた mainChain に対応する b を復元する
	// mainChain[i] は、あるペアの大きい方 (a)
	// そのペアの小さい方 (b) を pending に入れる
	// ただし、最初の要素 b0 は比較なしで挿入できるため特別扱いするが、
	// ここでは一旦すべて pending に集めてから処理する実装にする。
	
	// mainChain の各要素に対応する pending 要素を見つける
	// 注意: mainChain はソートされているため、元の pairs の順序とは異なる
	// 効率のため、値で検索する（値はユニークとは限らないが、ペアの関係は維持する）
	// ※重複値がある場合でも、ペアの対応付けさえ間違わなければソートは成立する
	
	// pairs の使用済みフラグ
	std::vector<bool> pairUsed(pairs.size(), false);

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

	// 3.1: 最初の要素 b0 を挿入
	// b0 は a0 より小さいことがわかっており、a0 は現在 mainChain の先頭にある。
	// したがって b0 は mainChain の先頭に挿入される（比較不要）。
	if (!pending.empty()) {
		mainChain.insert(mainChain.begin(), pending[0]);
	}

	// 3.4: Generate Jacobsthal insertion order
	size_t pendingCount = pending.size();

	// 安全策: pending が 1個以下なら b0 以外に挿入するものはない
	if (pendingCount <= 1) {
		if (hasStraggler) {
			std::vector<int>::iterator pos = std::upper_bound(mainChain.begin(), mainChain.end(), straggler, lessCount);
			mainChain.insert(pos, straggler);
		}
		arr = mainChain;
		return;
	}

	std::vector<int> jacob = _generateJacobsthal(pendingCount);
	
	size_t k = 3; // Jacobsthal index starts at 3 -> value 3
	size_t lastInsertedIndex = 0; // index 0 (b0) is done

	while (lastInsertedIndex + 1 < pendingCount) {
		// 次のブロックの終わりを決める
		size_t currentJacob = jacob[k];
		
		// 範囲外チェック
		size_t limit = currentJacob;
		if (limit > pendingCount) limit = pendingCount;
		
		// limit-1 から lastInsertedIndex+1 まで逆順に挿入
		for (size_t i = limit - 1; i > lastInsertedIndex; --i) {
			int valToInsert = pending[i];
			
			// 挿入位置を二分探索で探す
			// 詳細なロジック（探索範囲の計算など）については explanation.txt を参照。
			
			// 簡易実装:
			// 探索範囲の終端イテレータを決定する。
			// 探索範囲の長さは、理論上 `i + 挿入済み数` になるはず。
			// ここでは `mainChain.begin() + (i + 挿入済み数)` を終端とする。
			// 挿入済み数 = 1 (b0) + lastInsertedIndex (前のブロックまで) + (limit - 1 - i) (今のブロックの自分より後ろ)
			// これで計算できる。
			
			size_t insertedCount = 1 + lastInsertedIndex + (limit - 1 - i);
			size_t rangeLen = i + insertedCount;
			
			// 安全策: 範囲外アクセス防止
			if (rangeLen > mainChain.size()) rangeLen = mainChain.size();
			
			std::vector<int>::iterator itEnd = mainChain.begin() + rangeLen;
			
			// 二分探索で挿入位置を決定
			std::vector<int>::iterator pos = std::upper_bound(mainChain.begin(), itEnd, valToInsert, lessCount);
			
			mainChain.insert(pos, valToInsert);
		}
		
		lastInsertedIndex = limit - 1;
		k++;
	}

	// 余り（straggler）の挿入
	if (hasStraggler) {
		// 全体を探索範囲として挿入
		std::vector<int>::iterator pos = std::upper_bound(mainChain.begin(), mainChain.end(), straggler, lessCount);
		mainChain.insert(pos, straggler);
	}

	arr = mainChain;
}

// =============================================================================
// Deque 実装
// =============================================================================

// Deque 用の再帰的 Ford-Johnson ソート
// ロジックは Vector と全く同じ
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
		if (first > second) { // deque は比較回数カウント必須ではないが、ロジック統一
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

	if (!pending.empty()) {
		mainChain.insert(mainChain.begin(), pending[0]);
	}
	
	size_t pendingCount = pending.size();

	// 安全策: pending が 1個以下なら b0 以外に挿入するものはない
	if (pendingCount <= 1) {
		if (hasStraggler) {
			std::deque<int>::iterator pos = std::upper_bound(mainChain.begin(), mainChain.end(), straggler, lessCountDeque);
			mainChain.insert(pos, straggler);
		}
		arr = mainChain;
		return;
	}

	std::vector<int> jacob = _generateJacobsthal(pendingCount);
	
	size_t k = 3;
	size_t lastInsertedIndex = 0;

	while (lastInsertedIndex + 1 < pendingCount) {
		size_t currentJacob = jacob[k];
		if (currentJacob >= pendingCount) currentJacob = pendingCount;
		
		size_t limit = currentJacob;
		if (limit > pendingCount) limit = pendingCount;
		
		for (size_t i = limit - 1; i > lastInsertedIndex; --i) {
			int valToInsert = pending[i];
			
			size_t insertedCount = 1 + lastInsertedIndex + (limit - 1 - i);
			size_t rangeLen = i + insertedCount;
			if (rangeLen > mainChain.size()) rangeLen = mainChain.size();
			
			std::deque<int>::iterator itEnd = mainChain.begin() + rangeLen;
			
			// deque 用の比較関数を使用（カウントなし）
			std::deque<int>::iterator pos = std::upper_bound(mainChain.begin(), itEnd, valToInsert, lessCountDeque);
			
			mainChain.insert(pos, valToInsert);
		}
		
		lastInsertedIndex = limit - 1;
		k++;
	}

	if (hasStraggler) {
		std::deque<int>::iterator pos = std::upper_bound(mainChain.begin(), mainChain.end(), straggler, lessCountDeque);
		mainChain.insert(pos, straggler);
	}

	arr = mainChain;
}

// =============================================================================
// メインロジック
// =============================================================================

void PmergeMe::run(int argc, char** argv) {
	// 1. 入力パース
	for (int i = 1; i < argc; ++i) {
		std::string arg = argv[i];
		// 空文字列チェック
		if (arg.empty()) throw ErrorException();
		
		// 非数字チェック（正の整数のみ、符号なし、+記号なし）
		// 課題要件: 正の整数列。0や負数は不可。
		for (size_t j = 0; j < arg.length(); ++j) {
			if (!isdigit(arg[j])) throw ErrorException();
		}

		// 変換とオーバーフローチェック
		long val;
		std::stringstream ss(arg);
		ss >> val;
		if (ss.fail() || !ss.eof()) throw ErrorException();
		
		// 正の整数のみ (val > 0) かつ int の範囲内
		if (val <= 0 || val > INT_MAX) throw ErrorException();

		_vectorData.push_back(static_cast<int>(val));
		_dequeData.push_back(static_cast<int>(val));
	}

	if (_vectorData.empty()) throw ErrorException();

	// 2. Before 出力
	std::cout << "Before: ";
	for (size_t i = 0; i < _vectorData.size(); ++i) {
		std::cout << _vectorData[i] << (i == _vectorData.size() - 1 ? "" : " ");
	}
	std::cout << std::endl;

	// 3. Vector ソート & 時間計測
	g_cmp_count = 0;
	clock_t startV = clock();
	_sortVector(_vectorData);
	clock_t endV = clock();
	_vectorTime = static_cast<double>(endV - startV) / CLOCKS_PER_SEC * 1000000; // マイクロ秒
	
	// デバッグ用: ベクタ版で行った比較回数を表示する。提出時はコメントアウトすること。
	// std::cout << "Vector comparisons: " << g_cmp_count << std::endl;

	// 4. Deque ソート & 時間計測
	clock_t startD = clock();
	_sortDeque(_dequeData);
	clock_t endD = clock();
	_dequeTime = static_cast<double>(endD - startD) / CLOCKS_PER_SEC * 1000000; // マイクロ秒

	// 5. After 出力
	std::cout << "After:  ";
	for (size_t i = 0; i < _vectorData.size(); ++i) {
		std::cout << _vectorData[i] << (i == _vectorData.size() - 1 ? "" : " ");
	}
	std::cout << std::endl;

	// 6. ソート結果の検証（デバッグ用）
	// for (size_t i = 0; i < _vectorData.size() - 1; ++i) {
	// 	if (_vectorData[i] > _vectorData[i+1]) std::cerr << "SORT ERROR!" << std::endl;
	// }

	// 7. 時間出力
	std::cout << "Time to process a range of " << _vectorData.size() 
			  << " elements with std::vector : " << std::fixed << std::setprecision(5) << _vectorTime << " us" << std::endl;
	std::cout << "Time to process a range of " << _dequeData.size() 
			  << " elements with std::deque  : " << std::fixed << std::setprecision(5) << _dequeTime << " us" << std::endl;
}
