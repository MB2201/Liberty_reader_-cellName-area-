#include "verilog_parser.h"

using namespace std;

VerilogParser::VerilogParser(vector<Token> t) : tokens(t), pos(0), tokenCount(t.size()) {}

Token VerilogParser::peek() {
    if (pos >= tokenCount) return tokens[tokenCount - 1];
    return tokens[pos];
}

Token VerilogParser::peek(int offset) {
    if (pos + offset >= tokenCount) return tokens[tokenCount - 1];
    return tokens[pos + offset];
}

Token VerilogParser::advance() {
    if (pos >= tokenCount) return tokens[tokenCount - 1];
    return tokens[pos++];
}

bool VerilogParser::match(string type) {
    if (peek().type == type) {
        advance();
        return true;
    }
    return false;
}

bool VerilogParser::expect(string type) {
    if (peek().type == type) {
        advance();
        return true;
    }
    cerr << "ERROR: Expected " << type << " but got " << peek().type << endl;
    return false;
}

void VerilogParser::parse() {
    cout << "\nParsing Verilog netlist..." << endl;
    
    // Scan through all tokens looking for cell instantiations
    // Format: CELL_TYPE INSTANCE_NAME (...)
    // Example: INV_X1 i_1_41 (.A(rst), .ZN(n_1_27));
    
    int cellCount = 0;
    
    while (peek().type != "EOF_TOKEN") {
        // Check if current token is an IDENTIFIER
        if (peek().type == "IDENTIFIER") {
            string potentialCellType = peek().value;
            advance();
            
            // Check if next token is also an IDENTIFIER (instance name)
            if (peek().type == "IDENTIFIER") {
                string instanceName = peek().value;
                advance();
                
                // Check if followed by LPAREN (port list)
                if (peek().type == "LPAREN") {
                    // This is a valid cell instance!
                    CellInstance cell;
                    cell.cellType = potentialCellType;
                    cell.instanceName = instanceName;
                    
                    cellInstances.push_back(cell);
                    cellCounts[potentialCellType]++;
                    cellCount++;
                    
                    if (cellCount <= 20) {
                        cout << "  Found: " << potentialCellType << " " << instanceName << endl;
                    }
                }
            }
        } else {
            advance();
        }
    }
    
    cout << "\nTotal cells found: " << cellCount << endl;
    cout << "Unique cell types: " << cellCounts.size() << endl;
}

vector<CellInstance> VerilogParser::getCellInstances() {
    return cellInstances;
}

map<string, int> VerilogParser::getCellCounts() {
    return cellCounts;
}

int VerilogParser::getTotalCellCount() {
    return cellInstances.size();
}

int VerilogParser::getCountByType(string cellType) {
    if (cellCounts.find(cellType) != cellCounts.end()) {
        return cellCounts[cellType];
    }
    return 0;
}
