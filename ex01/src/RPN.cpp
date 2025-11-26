#include "RPN.hpp"
#include <cctype>

// Orthodox Canonical Form
RPN::RPN() {}

RPN::RPN(const RPN& other) : _stack(other._stack) {}

RPN& RPN::operator=(const RPN& other) {
	if (this != &other) {
		this->_stack = other._stack;
	}
	return *this;
}

RPN::~RPN() {}

const char* RPN::ErrorException::what() const throw() {
	return "Error";
}

bool RPN::_isOperator(const std::string& token) {
	return (token == "+" || token == "-" || token == "*" || token == "/");
}

void RPN::_performOp(const std::string& op) {
	// 演算子が来た時点でスタックに2つ以上の数値がなければエラー
	if (_stack.size() < 2) {
		throw ErrorException();
	}

	int b = _stack.top();
	_stack.pop();
	int a = _stack.top();
	_stack.pop();

	if (op == "+") {
		// オーバーフローチェックはsubject要件には厳密にはないが、
		// intでの計算という指定なので通常の演算を行う。
		_stack.push(a + b);
	} else if (op == "-") {
		_stack.push(a - b);
	} else if (op == "*") {
		_stack.push(a * b);
	} else if (op == "/") {
		// 0除算チェック
		if (b == 0) {
			throw ErrorException();
		}
		_stack.push(a / b);
	}
}

void RPN::calculate(const std::string& expression) {
	std::stringstream ss(expression);
	std::string token;

	// スタックをクリア（再利用の場合に備えて）
	while (!_stack.empty()) {
		_stack.pop();
	}

	while (ss >> token) {
		// トークンが演算子の場合
		if (_isOperator(token)) {
			_performOp(token);
		}
		// トークンが数値の場合 (0-9の一桁のみ)
		else {
			// 長さが1で、かつ数字であることを確認
			// 負の数はsubjectの例にはないが、数値トークンは "0-9" と指定されているため、
			// 負号付きの数字（例: -1）はトークンとして認められない可能性が高い。
			// ここでは厳密に 0-9 の一桁のみを許可する。
			if (token.length() != 1 || !std::isdigit(static_cast<unsigned char>(token[0]))){
				throw ErrorException();
			}
			
			// 文字列から数値へ変換
			int value = token[0] - '0';
			_stack.push(value);
		}
	}

	// 全ての処理が終わった後、スタックには結果が1つだけ残っているはず
	if (_stack.size() != 1) {
		throw ErrorException();
	}

	std::cout << _stack.top() << std::endl;
}
