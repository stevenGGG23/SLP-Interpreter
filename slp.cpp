// slp.cpp 
// Steven Gobran 
// Interpreter implementation for the SLP language.
// Handles statements, expressions, and expression lists
// using a symbol table (hash map) for variable storage.

#include <algorithm>
#include "slp.h"

using namespace std;

// Run both statements in order
void CompoundStm::interp( SymbolTable& symbols )
{
	stm1->interp(symbols);
	stm2->interp(symbols);
}

// Evaluate the expression and store the result under the variable name
void AssignStm::interp( SymbolTable& symbols )
{
	symbols[id] = exp->interp(symbols);
}

// Evaluate and print each expression in the list, space-separated
void PrintStm::interp( SymbolTable& symbols )
{
	exps->interp(symbols);
	std::cout << std::endl;
}

// Look up the variable in the symbol table and return its value
int IdExp::interp( SymbolTable& symbols )
{
	return symbols[id];
}

// Just return the literal integer value
int NumExp::interp( SymbolTable& symbols )
{
	return num;
}

// Evaluate left and right, then apply the operator
int OpExp::interp( SymbolTable& symbols )
{
	int l = left->interp(symbols);
	int r = right->interp(symbols);

	switch (oper) {
		case PLUS:  return l + r;
		case MINUS: return l - r;
		case TIMES: return l * r;
		case DIV:   return l / r;
	}
	return 0;
}

// Run the statement for its side effects, then return the expression value
int EseqExp::interp( SymbolTable& symbols )
{
	stm->interp(symbols);
	return exp->interp(symbols);
}

// Print head value, then continue with the rest of the list
void PairExpList::interp( SymbolTable& symbols )
{
	std::cout << head->interp(symbols) << " ";
	tail->interp(symbols);
}

// Print the last expression in the list (no trailing space)
void LastExpList::interp( SymbolTable& symbols )
{
	std::cout << head->interp(symbols);
}