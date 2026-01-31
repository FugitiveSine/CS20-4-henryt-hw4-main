[![Review Assignment Due Date](https://classroom.github.com/assets/deadline-readme-button-22041afd0340ce965d47ae6ef1cefeee28c7c493a6346c4f15d667ab976d596c.svg)](https://classroom.github.com/a/D9VyUiGd)
# Homework 4

In this homework, you will be using Recursion, Trees, and Graphs
to implement an interpreter for a
custom programming language called `cs20c` (CS 20 Calculator).

In a previous lab, you used a stack to implement a postfix calculator;
in this assignment, you will use the techniques above
to evaluate (recursive!) functions written as prefix expressions.

## Overview

First: what is a `cs20c` program?
Then: bullet points of what you need to do, followed by more detailed descriptions.

### cs20c Examples

#### Area of a circle

`cs20c` programs are a list of functions,
where one function must be called `main`.
Functions take 0 or more `double` arguments
and are defined as a single prefix expression that evaluates as a `double`.
For example, consider the sample program `scripts/circle.cs20c`:

```
circle radius : * PI * radius radius
PI : 3.14159
main : circle 2
```

The C++ equivalent would be something like:

```C++
double circle(double radius);
double PI();
int main();

double circle(double radius) {
    return PI() * radius * radius;
}
double PI() {
    return 3.14159;
}
int main() {
    cout << circle(2) << endl;
    return 0;
}
```

#### Sum the numbers 0 to N

`cs20c` programs can also:

* call functions recursively
* use if-then-else expressions (where `ite [COND] [THEN] [ELSE]`
  is the equivalent of C++'s `(COND ? THEN : ELSE)`,
  which returns `THEN` when `COND` is true, and `ELSE` otherwise.)
  
Consider `scripts/sum.cs20c`:

```
sum n : ite > n 0 + n sum - n 1 0
main x : sum x
```

It sums the numbers 0 to n recursively.
When running the program, the user is prompted
to enter the number `x` that will be evaluated.
In C++, we could have written nearly the same thing as follows:

```C++
double sum(double n) {
    if (n > 0) {
        return n + sum(n - 1)
    } else {
        return 0;
    }
}
int main() {
    double x;
    cin >> x;
    cout << sum(x) << endl;
    return 0;
}
```

### What You Need To Do

Code is provided for you that reads `cs20c` programs
from input files (in the `scripts/` directory)
and turns each function into a Tree.
The trees are made out of the classes in AST.hpp,
but there's no way to *run* the programs/trees yet.
Also, programmers make mistakes,
so you will implement a feature to help them that
checks if they defined functions that were never used.

1. You will implement the `evaluate` methods in AST.cpp
   that recursively evaluate the functions in a `cs20c` program.
2. You will build a "Call Graph" (CallGraph.hpp) of the `cs20c` program from the Trees.
3. You will implement a graph traversal algorithm (BFS or DFS)
   and use it on your call graph.
   This will determine which functions will never get called,
   and you can warn the user about them.

More details are provided in the sections below.
Note that Part 1 is not required for Parts 2&3, nor vice-versa,
so you can start either with Part 1 or Part 2.

Make sure, also, to check the Grading Criteria section at the end.

### Makefile

This project is set up to use a (fancy) Makefile.
Relevant commands:
* `make all` - build everything (if needed)
* `make run` - build everything (if needed) and run the main program
* `make clean` - delete all the built files (*.out, *.o, etc)

When you've first downloaded the project,
make sure `make run` compiles everything
(though there will be some warnings, at first)
and you can recreate the following output:

```
1 - Load a program
2 - Run the program
3 - Analyze the program
4 - exit
Enter a number: 1
Enter the name of a file in the scripts/ directory: always9.cs20c

1 - Load a program
2 - Run the program
3 - Analyze the program
4 - exit
Enter a number: 4
```

(**In particular**, make sure the program isn't outputting
an error message after you try to load the `always9.cs20c` file.)

## Part 1: Running Programs

### Directions

Each function in a `cs20c` program gets turned into a Tree made out of the node classes in AST.hpp/cpp.
(You can look at the code that does this in CalcParser.hpp/cpp if you're curious!--but I wrote it very hastily,
so it has some problems and isn't commented very well.)
The whole program is stored in a `CalcProgram` object (CalcProgram.hpp/cpp),
which you will **not** need to work with directly.

You need to implement the recursive `evaluate` methods in AST.cpp:
there are 6 `TODOs`.
This will allow your C++ program to "run" the `cs20c` program.
In general, a node is evaluated by:
1. Evaluating its children, if it has any
2. Returning the result of the operation the node is supposed to do (which relies on the results of its children)

Here is an illustration of the Tree-Node-representation of `scripts/sum.cs20c`.
Unlike a Binary Tree, some of the nodes have different numbers of children!

<img src="imgs/AST-ex.jpg" />

Also unlike a Binary Tree, not all of the nodes are of the same type!
Below is an illustration annotating which kinds of nodes in the `cs20c` program
correspond to which classes in AST.hpp/cpp

<img src="imgs/AST-names.jpg" />

Once you've implemented each of the `evaluate` methods,
the whole program can be run by evaluating the "main" `cs20c` function.
(This is handled for you in main.cpp and CalcProgram.hpp/cpp)

### Notes

* Each `evaluate` method takes two `Dictionary` arguments:
    * `variable_values` tells you what number to use when you encounter a `VariableNode`;
      this is sort of like an Activation Record for the current function
    * `function_map` tells you what the definition of a function is, for when you evaluate a `FunctionCallNode`
    * These have to be passed around in your recursive calls
* You can assume that if a node has pointers to subtrees,
  those pointers will never be `nullptr`.
    * The leaves of cs20c program trees are always nodes that have
      no child/subtree variables. Neat!
* `FunctionCallNode` is by far the most complex to `evaluate`. You should start with the simpler ones, in order:
    * least complex: `NumberNode` and `VariableNode`
    * medium: `MathNode`, `IfThenElseNode`, and `BooleanNode`
    * most: `FunctionCallNode`
* To evaluate a `FunctionCallNode`, you need to:
    * evaluate each of the input arguments (`args`) for the function call
    * use the `function_map` `Dictionary` to find the appropriate
      `FunctionDefinition *f`
    * build a `Dictionary` that maps each variable in `f->variable_names` to the values you evaluated
    (again, this is sort of like making an Activation Record)
    * recursively evaluate `f->function_body`, passing it
      the `Dictionary` you built
* `CalcProgram::runMain` (implemented for you) handles making the primary `evaluate` call
  on the "main" function body.

### Sample Output

Since `FunctionCallNode::evaluate` is both the most complex and is needed for *any* program where `main` calls another function,
there are some simpler examples you can test along the way:
* `always9.cs20c` always computes 9; uses `MathNode` and `NumberNode`
* `rectangle.cs20c` multiplies two numbers together; uses `MathNode` and `VariableNode`
* `abs.cs20c` returns an absolute value; uses everything **except** `FunctionCallNode`

```
1 - Load a program
2 - Run the program
3 - Analyze the program
4 - exit
Enter a number: 1
Enter the name of a file in the scripts/ directory: sum.cs20c

1 - Load a program
2 - Run the program
3 - Analyze the program
4 - exit
Enter a number: 2
Enter parameters for main x: 3
result: 6

[MENU]
Enter a number: 2
Enter parameters for main x: 5
result: 15

[MENU]
Enter a number: 1
Enter the name of a file in the scripts/ directory: binary.cs20c

[MENU]
Enter a number: 2
Enter parameters for main x: 26
result: 11010

[MENU]
Enter a number: 4
```

## Part 2: Building A Call Graph

### Directions

A "Call Graph" for a program is a graph that represents which functions
call which other functions.
Each function in the program corresponds to one vertex in the graph.
A directed edge $(v_1, v_2)$ in the graph means
function 1 directly calls function 2.
You will implement code that derives a `CallGraph` object
from a `CalcProgram` object.

1. You will need to provide a working GraphMatrix.cpp implementation.
2. Implement the `setCall` function in CallGraph.cpp
3. Implement the recursive `buildCallGraph` functions in AST.cpp.
   Each takes a reference to a `CallGraph` object:
   to build the call graph, use the `CallGraph::setCall` method.

### Notes

* Because functions can call themselves, your graph may have edges from one vertex to itself.
* `FunctionCallNode` is the only one that should actually modify the graph;
  the rest should continue the traversal through the tree.
* `CalcProgram::createCallGraph` (implemented for you) handles making the primary `buildCallGraph` call
  for each function in the `cs20c` program.
* When you run the option to "Analyze the program" (choice 3), it will always report
  that all the functions are unused until you implement Part 3.

### Sample Output

```
[MENU]
Enter a number: 1
Enter the name of a file in the scripts/ directory: geometry.cs20c

[MENU]
Enter a number: 3
call graph:
    0 1 2 3 
-----------
0 | 0 0 0 0 
1 | 0 0 0 0 
2 | 1 1 0 0 
3 | 0 0 1 0 

key:
 0=rectangle 1=ellipse 2=difference 3=main
No unused functions :)

[MENU]
Enter a number: 1
Enter the name of a file in the scripts/ directory: sum.cs20c

[MENU]
Enter a number: 3
call graph:
    0 1 
-------
0 | 1 0 
1 | 1 0 

key:
 0=sum 1=main
No unused functions :)

[MENU]
Enter a number: 4
```

## Part 3: Program Analysis

### Directions

Once you have completed Part 2, you will add more functionality to the `CallGraph` class.
You will implement a graph traversal algorithm of your choice (either BFS or DFS);
starting from the vertex for "main," you will find which functions are reachable
from "main" in the call graph.

You will implement `CallGraph::findReachable`, which needs to set
the each element in the `vector` `CallGraph::mainReachable` to true/false
according to whether your traversal from "main" visits each function.

Code is provided for you that reads those results (`CallGraph::printUnreachable`).
It assumes that you assign the values to `mainReachable` correctly.

### Notes

* If you implement DFS, you will need either recursion or a Stack.
* If you implement BFS, you will need a Queue.
* In either case, you may copy an ADT/implementation from a previous lab, or you may use `std::stack`, etc.

### Sample Output

```
[MENU]
Enter a number: 1
Enter the name of a file in the scripts/ directory: foo.cs20c

[MENU]
Enter a number: 3
call graph:
    0 1 2 3 4 5 6 7 
-------------------
0 | 0 1 0 0 0 0 0 0 
1 | 1 0 0 0 0 0 0 0 
2 | 0 0 0 0 0 0 0 0 
3 | 0 0 0 0 0 0 0 0 
4 | 0 0 0 0 0 0 0 0 
5 | 0 0 1 1 1 0 0 0 
6 | 1 0 0 0 0 0 0 0 
7 | 0 0 0 0 0 0 1 0 

key:
 0=foo 1=bar 2=f_A 3=f_B 4=f_C 5=f_huh 6=even 7=main
Warning: the following functions are unused (why did you write them?)
 f_A f_B f_C f_huh

[MENU]
Enter a number: 4
```

## Grading Criteria

### Earning *Completed*

* Implement the features from all three parts of this homework, as described.
* Your code compiles and runs without errors.
  * I may test it on some cs20c scripts besides those present in this repository.
* I can read your code without finding obvious memory errors or other major issues.
* You've written helpful comments, where applicable.
  * Hint: `FunctionCallNode::evaluate` and `CallGraph::findReachable`
    deserve some comments.

### Earning *Distinguished*

Write a `cs20c` program that does something interesting and complex.
Include a text file (or edit this README) where you describe what the program does.
(`cs20c` programs can't have comments in them.)
* "something interesting and complex": something like computing the $n$-th fibonacci number is too simple; something like binary.cs20c would be sufficient
* suggestions: any sort of "numerical method" from mathematics;
  for example, finding the approximate square root of a number
  by trial division

And/or do you have an idea of your own? Ask me about it!