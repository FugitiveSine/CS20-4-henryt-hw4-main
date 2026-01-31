#include "CallGraph.hpp"
#include "GraphMatrix.hpp"
#include "SequentialDictionary.hpp"
#include <iostream>
#include <queue>
using namespace std;

CallGraph::CallGraph(const vector<string> &fNames) {
    // keep track of the function names
    // (the function at vertex i has the name function_names[i])
    function_names = fNames;

    // build a Dictionary that lets us go from a function name to its index in `function_names`
    // (and thus the index of the vertex in the graph)
    function_indices = new SequentialDictionary<string, int>(fNames.size());
    for (unsigned i = 0; i < fNames.size(); i++) {
        function_indices->insert(fNames[i], i);
    }

    // create the (empty) directed graph with the right number of vertices
    graph = new GraphMatrix(fNames.size(), Graph::GType::DIRECTED);

    //cout << "Graph Initialized with size: " << graph->numVertices() << endl;

    // the place where we store the results of the graph traversal;
    // findReachable() will assign the right values to this
    mainReachable.resize(graph->numVertices());

    //cout << "mainReachable Initialized with size: " << mainReachable.size() << endl;
}

CallGraph::~CallGraph() {
    delete function_indices;
    delete graph;
}

// In a cs20c program like `main x : circle x`,
// "main" is the caller, and "circle" is a called function.
// Given strings representing function names, makes sure the underlying graph
// has an edge from caller to called.
void CallGraph::setCall(const string &caller, const string &called) {
    // TODO Part 2
    int callerIndex = function_indices->find(caller);
    int calledIndex = function_indices->find(called);

    // if not an edge make it one
    if(!graph->isEdge(callerIndex, calledIndex)){
        graph->toggleEdge(callerIndex, calledIndex);
    }
}

void CallGraph::print() const {
    // print the graph
    cout << "call graph:\n" << *graph << endl;

    // print labels describing which vertex numbers are which functions
    cout << "key:" << endl;
    for (unsigned i = 0; i < function_names.size(); i++) {
        cout << " " << i << "=" << function_names[i];
    }
    cout << endl;
}

// Perform a graph traversal starting at the vertex for "main" and store the results in `mainReachable`,
// where `mainReachable[i] == true` if and only if the function at vertex i
// has a path in the call graph from the vertex for "main"
void CallGraph::findReachable() {
    // TODO Part 3

    queue<int> myQ;
    int index = -1;

   // mainReachable is made the correct size in the constructor; start by setting everything to false
   for (unsigned i = 0; i < mainReachable.size(); i++) {
       mainReachable[i] = false;
   }

    // find "main"'s index
   index = function_indices->find("main");
   

   myQ.push(index);
   mainReachable[index] = true;
   //cout << "HERE" << endl;
   while(!myQ.empty()){
        int current = myQ.front();
        myQ.pop();

        for(int neighbor = 0; neighbor < graph->numVertices(); neighbor++){
            //if there is an edge between curr and neighbor and not already true, make it true
            if(graph->isEdge(current, neighbor) && !mainReachable[neighbor]){
                mainReachable[neighbor] = true;
                myQ.push(neighbor);
            }
        }
   }


}

void CallGraph::printUnreachable() const {
    // Find out if any of the functions are unused
    int count = 0;
    for (unsigned i = 0; i < mainReachable.size(); i++) {
        if (!mainReachable[i]) {
            count++;
            break; // we only need to see one, actually
        }
    }

    if (count > 0) {
        // If some functions are unused, print their names
        cout << "Warning: the following functions are unused (why did you write them?)" << endl;
        for (unsigned i = 0; i < mainReachable.size(); i++) {
            if (!mainReachable[i]) {
                cout << " " << function_names[i];
            }
        }
        cout << endl;
    } else {
        // If all the functions are used...
        cout << "No unused functions :)" << endl;
    }
}
