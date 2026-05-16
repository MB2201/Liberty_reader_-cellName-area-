#include "lexer.h"
#include "parser.h"
#include <iostream>
#include <algorithm>

using namespace std;

int main() {
    cout << "===== LEXER & PARSER TEST =====" << endl << endl;
    
    // Step 1: Tokenize the Liberty file
    cout << "Step 1: Tokenizing Liberty.lib..." << endl;
    Lexer lexer("Liberty.lib");
    vector<Token> tokens = lexer.tokenize();
    cout << "Total tokens: " << tokens.size() << endl << endl;
    
    // Debug: Show tokens around position 119
    cout << "\nTokens around position 115-125:" << endl;
    for (int i = 115; i < min(125, (int)tokens.size()); i++) {
        cout << "  Token #" << i << ": [" << tokens[i].type << "] \"" << tokens[i].value << "\"" << endl;
    }
    cout << "Searching for KEYWORD_CELL tokens..." << endl;
    int cellCount = 0;
    for (int i = 0; i < tokens.size(); i++) {
        if (tokens[i].type == "KEYWORD_CELL") {
            cellCount++;
            if (cellCount <= 10) {
                cout << "  Found KEYWORD_CELL #" << cellCount << " at token #" << i << endl;
                // Show next few tokens
                if (i+2 < tokens.size()) {
                    cout << "    Next tokens: [" << tokens[i+1].type << "] " << tokens[i+1].value 
                         << ", [" << tokens[i+2].type << "] " << tokens[i+2].value << endl;
                }
            }
        }
    }
    cout << "Total KEYWORD_CELL occurrences: " << cellCount << endl << endl;
    
    // Step 2: Parse the tokens to extract cell information
    cout << "Step 2: Parsing tokens to extract cells..." << endl;
    Parser parser(tokens);
    parser.parseLibrary();
    
    // Step 3: Get and display cell information
    cout << "\n===== EXTRACTED CELLS =====" << endl;
    vector<Cell> cells = parser.getCells();
    
    if (cells.empty()) {
        cout << "No cells found in the library" << endl;
    } else {
        cout << "\nTotal cells found: " << cells.size() << endl << endl;
        cout << "Cell Name                     | Area" << endl;
        cout << "--|---|--" << endl;
        
        for (const auto& cell : cells) {
            cout << cell.name << " | " << cell.area << endl;
        }
    }

    return 0;
}
