#include "parser.h"
#include <iostream>
#include <stdexcept>

using namespace std;

Parser::Parser(vector<Token> t) : tokens(t), pos(0), tokenCount(t.size()) {}

Token Parser::peek() {
    if (pos >= tokenCount) {
        return tokens[tokenCount - 1]; // Return EOF token
    }
    return tokens[pos];
}

Token Parser::peek(int offset) {
    if (pos + offset >= tokenCount) {
        return tokens[tokenCount - 1]; // Return EOF token
    }
    return tokens[pos + offset];
}

Token Parser::advance() {
    if (pos >= tokenCount) return tokens[tokenCount - 1];
    return tokens[pos++];
}

bool Parser::match(string type) {
    if (peek().type == type) {
        advance();
        return true;
    }
    return false;
}

bool Parser::expect(string type) {
    if (peek().type == type) {
        advance();
        return true;
    }
    cerr << "ERROR: Expected " << type << " but got " << peek().type 
         << " at line " << peek().line << endl;
    return false;
}

void Parser::parseLibrary() {
    // Expect: library ( name ) {
    if (!expect("KEYWORD_LIBRARY")) return;
    if (!expect("LPAREN")) return;
    
    // Skip library name
    if (!expect("IDENTIFIER")) return;
    
    if (!expect("RPAREN")) return;
    if (!expect("LBRACE")) return;
    
    cout << "\nParsing library..." << endl;
    
    // Parse cells - more robust approach
    // Instead of looking for closing RBRACE of library,
    // scan through all tokens looking for cells
    int cellsFound = 0;
    int braceDepth = 1; // We're inside one brace (the library brace)
    
    while (peek().type != "EOF_TOKEN" && braceDepth > 0) {
        if (peek().type == "LBRACE") {
            braceDepth++;
            advance();
        } else if (peek().type == "RBRACE") {
            braceDepth--;
            advance();
        } else if (peek().type == "KEYWORD_CELL") {
            cellsFound++;
            cout << "  Cell #" << cellsFound << " found" << endl;
            parseCell();
        } else {
            advance();
        }
    }
    
    cout << "  Total cells found: " << cellsFound << endl;
    cout << "Library parsed successfully!" << endl;
}

void Parser::parseCell() {
    int startPos = pos;
    
    // Expect: cell ( name ) {
    if (!expect("KEYWORD_CELL")) {
        cout << "    Cell parsing failed at token #" << startPos << ": Expected KEYWORD_CELL" << endl;
        return;
    }
    if (!expect("LPAREN")) {
        cout << "    Cell parsing failed at token #" << startPos << ": Expected LPAREN after cell" << endl;
        return;
    }
    
    // Get cell name
    Cell cell;
    cell.area = 0.0; // Default area
    
    if (peek().type == "IDENTIFIER") {
        cell.name = peek().value;
        advance();
    } else {
        cout << "    Cell parsing failed at token #" << startPos << ": Expected IDENTIFIER for cell name" << endl;
        return;
    }
    
    if (!expect("RPAREN")) {
        cout << "    Cell parsing failed at token #" << startPos << ": Expected RPAREN after cell name" << endl;
        return;
    }
    if (!expect("LBRACE")) {
        cout << "    Cell parsing failed at token #" << startPos << ": Expected LBRACE after cell" << endl;
        return;
    }
    
    // Parse cell attributes until closing brace
    int braceDepth = 1;
    bool foundArea = false;
    
    while (peek().type != "EOF_TOKEN" && braceDepth > 0) {
        if (peek().type == "LBRACE") {
            braceDepth++;
            advance();
        } else if (peek().type == "RBRACE") {
            braceDepth--;
            advance();
        } else if (peek().type == "KEYWORD_AREA" && braceDepth == 1) {
            // This is our area attribute
            advance(); // skip "area"
            if (expect("COLON")) {
                // Get the area value
                if (peek().type == "NUMBER") {
                    try {
                        cell.area = stod(peek().value); // Convert string to double
                        foundArea = true;
                        advance();
                    } catch (...) {
                        cerr << "ERROR: Cannot convert area value to double" << endl;
                        cell.area = 0.0;
                        advance();
                    }
                }
                expect("SEMICOLON"); // skip ;
            }
        } else {
            advance();
        }
    }
    
    // Store cell if it has a name and valid structure
    if (!cell.name.empty()) {
        cells.push_back(cell);
        cout << "    ✓ Cell: " << cell.name << " | Area: " << cell.area << " (at token #" << startPos << ")" << endl;
    } else {
        cout << "    Cell parsing failed at token #" << startPos << ": No valid cell name" << endl;
    }
}

vector<Cell> Parser::getCells() {
    return cells;
}
