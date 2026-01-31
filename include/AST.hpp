#pragma once

#include "CallGraph.hpp"
#include "Dictionary.hpp"
#include <string>
#include <vector>

/**
 * This file contains the many different kinds of Tree nodes
 * needed to represent a cs20c program.
 * Some of them have two children (like a BinaryTree),
 * but some have 0, 1, or 3.
 */

// Forward declarations (some of these are mutually recursive)
class ExpressionNode;
class BooleanNode;

// Each declared function has a name, some number of variables, and a function body
class FunctionDefinition {
public:
    // The name of the function, as a string
    std::string name;

    // A list of the input variables to the function, in order
    std::vector<std::string> variable_names;

    // A single child Node representing the root of the expression
    ExpressionNode *function_body;

    FunctionDefinition(std::string fName, const std::vector<std::string> &args);
    ~FunctionDefinition();
};

// An abstract base class for all of the Tree Nodes in a cs20c program
template<typename T>
class ASTNode {
public:
    // virtual destructor: each subclass needs to deallocate its children, recursively
    virtual ~ASTNode() {}

    // recursively evaluate the program.
    // - variable_values specifies the numbers that should be substituted for each variable.
    //   This is needed when evaluating a VariableNode
    // - function_map gives you the FunctionDefinition object for a function,
    //   which in turn lets you access its function body.
    //   This is needed when evaluating a FunctionCallNode
    virtual T evaluate(const Dictionary<std::string, double> &variable_values,
            const Dictionary<std::string, FunctionDefinition*> &function_map) const = 0;

    // recursively build the CallGraph of a cs20c tree.
    // It operates within a single cs20c function at a time.
    // - caller specifies the string name of the calling function
    //   (the source of an edge in the graph)
    // - cg is a reference to the call graph being built;
    //   it is what should be modified whenever you find a FunctionCallNode
    virtual void buildCallGraph(const std::string &caller, CallGraph &cg) const = 0;
};

// Another abstract base class, this one specialized
// for all the Tree nodes that return a double when evaluated
// (which is all of them except for `BooleanNode`)
class ExpressionNode: public ASTNode<double> {};

// A node for the Boolean conditions that show up in if-then-else expressions.
// The only forms allowed are:
//   < LEFT RIGHT
//   > LEFT RIGHT
class BooleanNode: public ASTNode<bool> {
public:
    enum class Comparison {
        LESS_THAN, GREATER_THAN
    };

    // Specifies whether the comparison to perform is < or >
    Comparison op;

    // The subtree on the left side of the comparison operator
    ExpressionNode *left;

    // The subtree on the right side of the comparison operator
    ExpressionNode *right;

    virtual ~BooleanNode();

    bool evaluate(const Dictionary<std::string, double> &variable_values,
            const Dictionary<std::string, FunctionDefinition*> &function_map) const
                    override;

    void buildCallGraph(const std::string &caller, CallGraph &cg) const override;
};

// A node for calling functions.
// This kind of node has one child subtree per parameter of the function
class FunctionCallNode: public ExpressionNode {
public:
    // The name of the function, as a string
    std::string name;

    // A list of the subtree expressions, one per parameter
    std::vector<ExpressionNode*> args;

    virtual ~FunctionCallNode();

    double evaluate(const Dictionary<std::string, double> &variable_values,
            const Dictionary<std::string, FunctionDefinition*> &function_map) const
                    override;

    void buildCallGraph(const std::string &caller, CallGraph &cg) const override;
};

// A node for if-then-else expressions.
// This kind of node has three children.
class IfThenElseNode: public ExpressionNode {
public:
    // The subtree to be evaluated for the if-condition
    BooleanNode *condition;

    // The subtree to execute when the condition is true
    ExpressionNode *then_expression;

    // The subtree to execute when the condition is false
    ExpressionNode *else_expression;

    virtual ~IfThenElseNode();

    double evaluate(const Dictionary<std::string, double> &variable_values,
            const Dictionary<std::string, FunctionDefinition*> &function_map) const
                    override;

    void buildCallGraph(const std::string &caller, CallGraph &cg) const override;
};

// A node for normal mathematical expressions.
// The only forms allowed are
//   + LEFT RIGHT
//   - LEFT RIGHT
//   * LEFT RIGHT
//   / LEFT RIGHT
class MathNode: public ExpressionNode {
public:
    enum class MathOP {
        PLUS, MINUS, TIMES, DIVIDED_BY
    };

    // specifies which kind of operation the node performs
    MathOP op;

    // The subtree on the left side of the operation
    ExpressionNode *left;

    // The subtree on the right side of the operation
    ExpressionNode *right;

    virtual ~MathNode();

    double evaluate(const Dictionary<std::string, double> &variable_values,
            const Dictionary<std::string, FunctionDefinition*> &function_map) const
                    override;

    void buildCallGraph(const std::string &caller, CallGraph &cg) const override;
};

// This node represents a single number.
// It is always a leaf of the program tree (and thus has 0 children)
class NumberNode: public ExpressionNode {
public:
    // The number this node represents
    double value;

    virtual ~NumberNode();

    double evaluate(const Dictionary<std::string, double> &variable_values,
            const Dictionary<std::string, FunctionDefinition*> &function_map) const
                    override;

    void buildCallGraph(const std::string &caller, CallGraph &cg) const override;
};

// This node represents a variable being used in the program.
// It is always a leaf of the program tree (and thus has 0 children)
class VariableNode: public ExpressionNode {
public:
    // The name of the variable, as a string
    std::string variable_name;

    virtual ~VariableNode();

    double evaluate(const Dictionary<std::string, double> &variable_values,
            const Dictionary<std::string, FunctionDefinition*> &function_map) const
                    override;

    void buildCallGraph(const std::string &caller, CallGraph &cg) const override;
};
