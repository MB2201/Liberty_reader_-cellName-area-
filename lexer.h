#ifndef LEXER_H
#define LEXER_H

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cctype>
#include <map>

using namespace std;

// Token structure
struct Token {
    string type;   // KEYWORD, IDENTIFIER, NUMBER, LPAREN, RPAREN, LBRACE, RBRACE, COLON, SEMICOLON, EOF_TOKEN
    string value;  // actual content
    int line;
    int column;
};

// Keyword map
extern map<string, string> keywords;

class Lexer {
private:
    string input;
    int pos;
    int line;
    int column;

public:
    Lexer(string filename);
    
    char peek();
    char peek(int offset);
    char advance();
    
    void skipWhitespace();
    void skipComment();
    
    Token readNumber();
    Token readIdentifier();
    Token readString();
    
    vector<Token> tokenize();
};

#endif
