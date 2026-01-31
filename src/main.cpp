#include "CalcProgram.hpp"
#include "CalcParser.hpp"
#include "SequentialDictionary.hpp"
#include <iostream>
#include <vector>
using namespace std;

int main(int argc, char *argv[]) {
    string pathPrefix = ".";
    if (argc > 1)
        pathPrefix = argv[1];

    CalcParser parser;
    CalcProgram *program = nullptr;
    Dictionary<string, double> *variableValues = nullptr;
    double temp;
    int choice;
    string fileName;

    do {
        cout << "1 - Load a program" << endl;
        cout << "2 - Run the program" << endl;
        cout << "3 - Analyze the program" << endl;
        cout << "4 - exit" << endl;
        cout << "Enter a number: ";
        cin >> choice;

        switch (choice) {

        case 1: // Load a program
            cout << "Enter the name of a file in the " << pathPrefix << " directory: ";
            cin >> fileName;
            // Clean up the memory of the old program, if there already was one
            delete program;
            program = nullptr;
            try {
                program = parser.readFromFile(pathPrefix + "/" + fileName);
            } catch (string e) {
                // If something is wrong about the file, output the error message
                cout << e << endl;
            }
            break;

        case 2: // Run the program
            if (program == nullptr) {
                cout << "Error: no program loaded" << endl;
                break;
            }

            // If the main function has variables, we'll need a Dictionary of the values for each variable
            variableValues = new SequentialDictionary<string, double>(program->getMainArgs().size());
            if (program->getMainArgs().size() > 0) {
                // Prompt for the values, showing each variable name
                cout << "Enter parameters for main";
                for (string x : program->getMainArgs()) {
                    cout << " " << x;
                }
                cout << ": ";
                // Input a value for each and store them in the dictionary
                for (string x : program->getMainArgs()) {
                    cin >> temp;
                    variableValues->insert(x, temp);
                }
            } else {
                cout << "Running main..." << endl;
            }

            // Run the main function with the specified inputs and output the result
            cout << "result: " <<  program->runMain(variableValues) << endl;
            delete variableValues;
            break;

        case 3: // Analyze the program
            if (program == nullptr) {
                cout << "Error: no program loaded" << endl;
                break;
            }
            // print the call graph
            program->getCallGraph()->print();
            // output a message about which functions (if any) aren't called from main
            program->getCallGraph()->printUnreachable();
            break;

        case 4:
            break;

        default:
            cout << "Invalid choice" << endl;
        }
        cout << endl;
    } while (choice != 4);

    delete program;
    return 0;
}
