#ifndef VERILOG_PARSER_H
#define VERILOG_PARSER_H

#include <iostream>
#include <vector>
#include <string>
#include <map>
#include "lexer.h"

using namespace std;

// Cell instance structure
struct CellInstance {
    string cellType;        // NAND2, NOR2, OR2, INV_X1, etc.
    string instanceName;    // u_nand1, i_1_41, etc.
};

// Verilog Parser class
class VerilogParser {
private:
    vector<Token> tokens;
    int pos;
    int tokenCount;
    vector<CellInstance> cellInstances;  // Store all cell instances
    map<string, int> cellCounts;         // Count of each cell type
    
    // Helper methods
    Token peek();
    Token peek(int offset);
    Token advance();
    bool match(string type);
    bool expect(string type);

public:
    // Constructor: takes token stream from lexer
    VerilogParser(vector<Token> tokens);

    // Main parsing function: extract all cells and count them
    void parse();

    // Get all cell instances found
    vector<CellInstance> getCellInstances();

    // Get cell count map (cellType -> count)
    map<string, int> getCellCounts();

    // Get total number of cell instances
    int getTotalCellCount();

    // Get count of specific cell type
    int getCountByType(string cellType);
};

#endif // VERILOG_PARSER_H