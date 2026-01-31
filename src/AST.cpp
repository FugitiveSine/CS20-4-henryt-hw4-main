#include "AST.hpp"
#include "SequentialDictionary.hpp"
using namespace std;

/**
 * Constructors and Destructors
 */

FunctionDefinition::FunctionDefinition(std::string fName, const std::vector<std::string> &args) {
    name = fName;
    variable_names = args;
    function_body = nullptr;
}

FunctionDefinition::~FunctionDefinition() {
    delete function_body;
}

BooleanNode::~BooleanNode() {
    delete left;
    delete right;
}

FunctionCallNode::~FunctionCallNode() {
    for (unsigned i = 0; i < args.size(); i++) {
        delete args[i];
    }
}

IfThenElseNode::~IfThenElseNode() {
    delete condition;
    delete then_expression;
    delete else_expression;
}

MathNode::~MathNode() {
    delete left;
    delete right;
}

NumberNode::~NumberNode() {
    // no dynamic memory to deallocate
}

VariableNode::~VariableNode() {
    // no dynamic memory to deallocate
}

/**
 * Recursive methods to evaluate a cs20c Tree (Part 1)
 */

bool BooleanNode::evaluate(const Dictionary<string, double> &variable_values,
        const Dictionary<string, FunctionDefinition*> &function_map) const {
    // TODO Part 1
    // need to check children then rec call
    double left_val = left->evaluate(variable_values, function_map);
    double right_val = right->evaluate(variable_values, function_map);

    if(op == Comparison::LESS_THAN){
        // if left < right then return true, else false
        return left_val < right_val;
    }else{
        // if left > right then return true, else false
        return  left_val > right_val ? true : false;
    }
}

double FunctionCallNode::evaluate(
        const Dictionary<string, double> &variable_values,
        const Dictionary<string, FunctionDefinition*> &function_map) const {
    // TODO Part 1

    // Evaluate args into a vector
    vector<double> arg_vals(args.size());
    for(int i = 0; i < args.size(); i++){
        arg_vals[i] = (args[i]->evaluate(variable_values, function_map));
    }
   
    // find the correct FunctionDefinition
    FunctionDefinition *f = function_map.find(name);

    //create new dictionary of variables
    SequentialDictionary<string, double> variableDict(args.size());
    for(int i = 0; i < f->variable_names.size(); i++){
        variableDict.insert(f->variable_names[i], arg_vals[i]);
    }
    
    // then evaluate new dictionary
    return f->function_body->evaluate(variableDict, function_map);


}

double IfThenElseNode::evaluate(
        const Dictionary<string, double> &variable_values,
        const Dictionary<string, FunctionDefinition*> &function_map) const {
    // TODO Part 1

    bool cond_val = condition->evaluate(variable_values, function_map);

    if(cond_val){
        return then_expression->evaluate(variable_values, function_map);
    }else{
        return else_expression->evaluate(variable_values, function_map);
    }
}

double MathNode::evaluate(const Dictionary<string, double> &variable_values,
        const Dictionary<string, FunctionDefinition*> &function_map) const {
    // TODO Part 1
    double left_val = left->evaluate(variable_values, function_map);
    double right_val = right->evaluate(variable_values, function_map);

    if(op == MathOP::PLUS){
        return left_val + right_val;
    }else if(op == MathOP::MINUS){
        return left_val - right_val;
    }else if(op == MathOP::TIMES){
        return left_val * right_val;
    }else if(op == MathOP::DIVIDED_BY){
        return (left_val / right_val);
    }
}

double NumberNode::evaluate(const Dictionary<string, double> &variable_values,
        const Dictionary<string, FunctionDefinition*> &function_map) const {
    // TODO Part 1
    // just return the value of the number node
    return value;
}

double VariableNode::evaluate(const Dictionary<string, double> &variable_values,
        const Dictionary<string, FunctionDefinition*> &function_map) const {
    // TODO Part 1
    // finds the variable in dictionary and returns the value
    return variable_values.find(variable_name);
}

/**
 * Recursive methods to build a call graph from a cs20c Tree (Part 2)
 */

void BooleanNode::buildCallGraph(const std::string &caller, CallGraph &cg) const {
    // TODO Part 2

    if(left != nullptr){
        left->buildCallGraph(caller, cg);
    }

    if(right != nullptr){
        right->buildCallGraph(caller, cg);
    }


}

void FunctionCallNode::buildCallGraph(const std::string &caller, CallGraph &cg) const {
    // TODO Part 2

    cg.setCall(caller, name);

    
    // get each argument from the functionCall
    for(auto &argument : args){
        argument->buildCallGraph(caller, cg);
    }
}

void IfThenElseNode::buildCallGraph(const std::string &caller, CallGraph &cg) const {
    // TODO Part 2
    if(condition != nullptr){ // if condition is not null add it to callgraph
        condition->buildCallGraph(caller, cg);
    }

    if(then_expression){ // if theres a then_expression add it to callgraph
        then_expression->buildCallGraph(caller, cg);
    }

    if(else_expression){ // if theres a else_expression add it to callgraph
        else_expression->buildCallGraph(caller, cg);
    }

}

void MathNode::buildCallGraph(const std::string &caller, CallGraph &cg) const {
    // TODO Part 2
     if(left != nullptr){
        left->buildCallGraph(caller, cg);
    }

    if(right != nullptr){
        right->buildCallGraph(caller, cg);
    }
}

void NumberNode::buildCallGraph(const std::string &caller, CallGraph &cg) const {
    // This is always a leaf node, and it doesn't call a function,
    // so it has nothing to do.
    return;
}

void VariableNode::buildCallGraph(const std::string &caller, CallGraph &cg) const {
    // This is always a leaf node, and it doesn't call a function,
    // so it has nothing to do.
    return;
}
