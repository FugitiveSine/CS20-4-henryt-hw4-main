#include "CalcProgram.hpp"
#include "SequentialDictionary.hpp"
using namespace std;

CalcProgram::CalcProgram(const vector<FunctionDefinition*> &functions) {
    call_graph = nullptr;
    function_map = new SequentialDictionary<string, FunctionDefinition*>(functions.size());
    function_names.reserve(functions.size());
    for (unsigned i = 0; i < functions.size(); i++) {
        function_names.push_back(functions[i]->name);
        function_map->insert(functions[i]->name, functions[i]);
    }
}

CalcProgram::~CalcProgram() {
    for (auto name : function_names) {
        delete function_map->find(name);
    }
    delete function_map;
    delete call_graph;
}

const vector<string>& CalcProgram::getMainArgs() const {
    return function_map->find("main")->variable_names;
}

double CalcProgram::runMain(Dictionary<std::string, double> *variables) const {
    return function_map->find("main")->function_body->evaluate(*variables, *function_map);
}

void CalcProgram::createCallGraph() {
    // Make an empty call graph, with one vertex per function in the cs20c program
    call_graph = new CallGraph(function_names);
    for (unsigned i = 0; i < function_names.size(); i++) { // for each function in the cs20c program
        // get the expression for that function body, and recursively build the outgoing edges from its vertex
        function_map->find(function_names[i])->function_body->buildCallGraph(function_names[i], *call_graph);
    }
}

const CallGraph* CalcProgram::getCallGraph() {
    // if we haven't already computed a CallGraph object
    if (call_graph == nullptr) {
        // first do so (Part 2)
        createCallGraph();
        // while we're at it, do the analysis to find out which functions are transitively called from main (Part 3)
        call_graph->findReachable();
    }
    return call_graph;
}
