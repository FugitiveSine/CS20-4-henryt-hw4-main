#pragma once

#include "AST.hpp"
#include "CalcProgram.hpp"
#include <istream>
#include <string>
#include <unordered_set>
#include <vector>

/**
 * When we're parsing a cs20c function like `circle radius : * PI * radius radius`
 * and see that there's this `PI`, we need to be able to tell whether that's a variable
 * or a function to be called.
 * 
 * Accordingly, parsing a cs20c program happens in two steps:
 * 1) We read every line and find out the names of all the functions and the variables they declare.
 * 2) We look at each line again; this time, we're able to tell whether identifiers are functions or variables
 * 
 * There's some other checks that happen ("name analysis") to make sure the program is well-formed:
 * - we ensure that the names of variables and the names of functions are completely distinct,
 *   so that there's never ambiguity about whether a name refers to a variable or a function call
 * - we make sure that if a variable name shows up in a function's definition, then it was actually
 *   declared left of the ':' for that function
 */
class CalcParser {
private:
    // The lines of code in the input file
    std::vector<std::string> lines;

    // Keep track of the names of functions and variables in the file
    std::unordered_set<std::string> declared_functions;
    std::unordered_set<std::string> variable_names;

    // The code objects, as we're building them
    std::vector<FunctionDefinition *> functions;

    void checkNames();
    void parseLines();
    void preProcess(unsigned line_index);

    // clear the member variables so that we're ready to parse a new program
    void reset();

    void parseFunctionBody(int index);
    ExpressionNode* parseExpression(int index, std::istream &tokens);
    MathNode* parseMath(int index, char op, std::istream &tokens);
    IfThenElseNode* parseIfThenElse(int index, std::istream &tokens);
    BooleanNode* parseBoolean(int index, std::istream &tokens);
    FunctionCallNode* parseFunctionCall(int index, std::string name, std::istream &tokens);
public:
    CalcParser();

    CalcProgram* readFromFile(const std::string &filename);
};
