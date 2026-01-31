#include "CalcParser.hpp"
#include <algorithm>
#include <fstream>
#include <sstream>
using namespace std;

CalcParser::CalcParser() {
    reset();
}

void CalcParser::checkNames() {
    // make sure they declared a function named "main"
    if (!declared_functions.count("main")) {
        throw string("error: no function named \"main\"");
    }

    // make sure none of the variables share a name with any of the functions
    for (string v : variable_names) {
        if (declared_functions.count(v)) {
            throw string("error: function/variable name collision: " + v);
        }
    }
}

void CalcParser::reset() {
    lines.clear();
    declared_functions.clear();
    variable_names.clear();
    functions.clear(); // note this does not deallocate the dynamic objects in this list
}

void CalcParser::parseFunctionBody(int index) {
    stringstream ss(lines[index]);
    functions[index]->function_body = parseExpression(index, ss);
    if (!ss.eof()) {
        throw string("error: extra tokens on line " + to_string(index + 1));
    }
}

ExpressionNode* CalcParser::parseExpression(int index, istream &tokens) {
    string token;
    FunctionDefinition *fdef = functions[index];
    if (tokens.eof()) {
        throw string("Error: expected more tokens on line " + to_string(index + 1));
    }
    tokens >> token;
    if (token.length() == 1 && (token == "+" || token == "-" || token == "*" || token == "/")) {
        return parseMath(index, token[0], tokens);
    } else if (token == "ite") {
        return parseIfThenElse(index, tokens);
    } else if (declared_functions.count(token)) {
        return parseFunctionCall(index, token, tokens);
    } else if (find(fdef->variable_names.begin(), fdef->variable_names.end(), token) != fdef->variable_names.end()) {
        VariableNode *v = new VariableNode;
        v->variable_name = token;
        return v;
    } else {
        NumberNode *n = new NumberNode;
        try {
            n->value = stod(token);
        } catch (...) {
            throw string("unexpected token \"" + token + "\" on line " + to_string(index + 1));
        }
        return n;
    }
}

MathNode* CalcParser::parseMath(int index, char op, istream &tokens) {
    MathNode *ret = new MathNode; // XXX memory leak if the recursive calls throw exceptions
    switch (op) {
    case '+':
        ret->op = MathNode::MathOP::PLUS;
        break;
    case '-':
        ret->op = MathNode::MathOP::MINUS;
        break;
    case '*':
        ret->op = MathNode::MathOP::TIMES;
        break;
    case '/':
        ret->op = MathNode::MathOP::DIVIDED_BY;
        break;
    }
    ret->left = parseExpression(index, tokens);
    ret->right = parseExpression(index, tokens);
    return ret;
}

IfThenElseNode* CalcParser::parseIfThenElse(int index, istream &tokens) {
    IfThenElseNode *ret = new IfThenElseNode; // XXX memory leak if the recursive calls throw exceptions
    ret->condition = parseBoolean(index, tokens);
    ret->then_expression = parseExpression(index, tokens);
    ret->else_expression = parseExpression(index, tokens);
    return ret;
}

BooleanNode* CalcParser::parseBoolean(int index, istream &tokens) {
    BooleanNode *ret = new BooleanNode; // XXX memory leak if the recursive calls throw exceptions
    string token;
    if (tokens.eof()) {
        throw string("Error: expected more tokens on line " + to_string(index + 1));
    }
    tokens >> token;
    if (token == "<") {
        ret->op = BooleanNode::Comparison::LESS_THAN;
    } else if (token == ">") {
        ret->op = BooleanNode::Comparison::GREATER_THAN;
    } else {
        throw string("Error: expected '<' or '>' but found " + token + " on line " + to_string(index + 1));
    }
    ret->left = parseExpression(index, tokens);
    ret->right = parseExpression(index, tokens);
    return ret;
}

FunctionCallNode* CalcParser::parseFunctionCall(int index, string name, istream &tokens) {
    FunctionCallNode *ret = new FunctionCallNode; // XXX memory leak if the recursive calls throw exceptions
    ret->name = name;
    int num_args = -1;
    // find the number of arguments needed for the function that's being called
    for (unsigned i = 0; i < functions.size(); i++) {
        if (functions[i]->name == name) {
            num_args = functions[i]->variable_names.size();
            break;
        }
    }
    // parse that many expressions and make those the arguments
    for (int i = 0; i < num_args; i++) {
        ret->args.push_back(parseExpression(index, tokens));
    }
    return ret;
}

void CalcParser::parseLines() {
    // XXX there's a memory leak if something here throws an exception
    // (from an invalid program that won't be able to parsed correctly)
    // because this->functions will have our only handle on some dynamic memory
    // (Your instructor isn't perfect and didn't have time to fix this)

    // look at each line to collect information about the function name, the variables declared, etc
    for (unsigned i = 0; i < lines.size(); i++) {
        preProcess(i);
    }

    // make sure functions and variables have distinct names, etc
    checkNames();

    // for each line / declared function, turn it into a tree
    for (unsigned i = 0; i < lines.size(); i++) {
        parseFunctionBody(i);
    }
}

void CalcParser::preProcess(unsigned line_index) {
    stringstream ss(lines[line_index]);
    vector<string> args;
    string name, temp;
    ss >> name;
    ss >> temp;
    while (temp != ":") {
        if (ss.eof()) {
            throw string("Invalid input on line " + to_string(line_index + 1));
        }
        args.push_back(temp);
        variable_names.insert(temp);
        ss >> temp;
    }

    // check if we already have a function of that name
    if (declared_functions.count(name)) {
        throw string("Duplicate function name: " + name);
    } else {
        declared_functions.insert(name);
    }

    // create the FunctionDefinition object
    // (we'll make the function body later, after we're done preprocessing)
    functions.push_back(new FunctionDefinition(name, args));

    // update the line we're storing to only have the function body
    getline(ss, lines[line_index]);
}

CalcProgram* CalcParser::readFromFile(const string &filename) {
    ifstream f;
    string line;

    reset();

    f.open(filename, ios::in);
    if (!f.is_open()) {
        throw string("Error opening file " + filename);
    }

    // read each line of the file (ignoring newlines)
    // and store it in our vector
    while (!f.eof()) {
        getline(f, line);
        // remove the carriage return, if present (windows/linux issue)
        if (line.size() > 0 && line[line.size() - 1] == '\r')
            line.erase(line.size() - 1);
        if (line == "")
            continue;
        lines.push_back(line);
    }

    f.close();

    // look at all of the lines, do name analysis, and turn them into AST objects
    parseLines();

    return new CalcProgram(functions);
}
