#pragma once

#include "Dictionary.hpp"
#include "Graph.hpp"
#include <string>
#include <vector>

class CallGraph {
private:
    // Lets us go from vertex number to function name
    std::vector<std::string> function_names;

    // Lets us go from function name to vertex number
    Dictionary<std::string, int> *function_indices;

    // The underlying (directed) graph, specifying which function calls which functions
    Graph *graph;

    // Keeps track of which functions (using the same indices as function_names/function_indices)
    // are reachable via a path from main in the underlying graph
    std::vector<bool> mainReachable;

public:
    // Construct a call graph with one vertex per function name
    // Also, build the vector/dictionary that let us convert between indices and function names
    CallGraph(const std::vector<std::string> &fNames);

    ~CallGraph();

    // In a cs20c program like `main x : circle x`,
    // "main" is the caller, and "circle" is a called function.
    // Given strings representing function names, makes sure the underlying graph
    // has an edge from caller to called.
    void setCall(const std::string &caller, const std::string &called);

    // Output the underlying graph object
    void print() const;

    // Perform a graph traversal starting at the vertex for "main" and store the results in `mainReachable`,
    // where `mainReachable[i] == true` if and only if the function at vertex i
    // has a path in the call graph from the vertex for "main"
    void findReachable();

    // Print a description of the results from findReachable()
    void printUnreachable() const;
};
