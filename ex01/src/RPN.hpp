#ifndef RPN_HPP
# define RPN_HPP

# include <string>
# include <stack>
# include <iostream>
# include <sstream>
# include <exception>

class RPN {
	private:
		// ex01の要件: STLコンテナを少なくとも1つ使用する。
		// ex00でstd::mapを使用したため、ここではstd::stackを使用する。
		// std::stackはデフォルトでstd::dequeを内部コンテナとして使用する。
		std::stack<int> _stack;

		// Helper functions
		bool	_isOperator(const std::string& token);
		void	_performOp(const std::string& op);

	public:
		// Orthodox Canonical Form
		RPN();
		RPN(const RPN& other);
		RPN& operator=(const RPN& other);
		~RPN();

		// Main functionality
		void	calculate(const std::string& expression);

		// Exception classes
		class ErrorException : public std::exception {
			public:
				virtual const char* what() const throw();
		};
};

#endif
