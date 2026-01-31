#pragma once

#include "AST.hpp"
#include "CallGraph.hpp"
#include "Dictionary.hpp"
#include <string>
#include <vector>

class CalcProgram {
private:
    // Keys are strings representing the function names
    // Values are pointers to the FunctionDefinition objects (see AST.hpp),
    Dictionary<std::string, FunctionDefinition*> *function_map;

    // A list of the names of the function declared in the
    std::vector<std::string> function_names;

    CallGraph *call_graph;

    // Used by getCallGraph to compute the call graph for the program
    void createCallGraph();

public:
    CalcProgram(const std::vector<FunctionDefinition*> &functions);
    ~CalcProgram();

    // Returns a (possibly empty) list of the input variables to the main function
    const std::vector<std::string>& getMainArgs() const;

    // Runs the main function, using the provided dictionary to substitute values for each of the variables.
    // Make sure you have a key for each input variable
    double runMain(Dictionary<std::string, double> *variables) const;

    // Access the call graph (see CallGraph.hpp) for the program
    // (by first building it, if that hasn't been do so already)
    const CallGraph* getCallGraph();
};
