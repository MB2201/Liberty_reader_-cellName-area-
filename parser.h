#ifndef PARSER_H
#define PARSER_H

#include "lexer.h"
#include <vector>
#include <string>

using namespace std;

// Cell information structure
struct Cell {
    string name;
    double area;
};

class Parser {
private:
    vector<Token> tokens;
    int pos;
    int tokenCount;

public:
    Parser(vector<Token> t);
    
    Token peek();
    Token peek(int offset);
    Token advance();
    bool match(string type);
    bool expect(string type);
    
    void parseLibrary();
    void parseCell();
    
    vector<Cell> getCells();
    
private:
    vector<Cell> cells;
};

#endif
