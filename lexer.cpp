#include "lexer.h"

using namespace std;

// Keyword map initialization
map<string, string> keywords = {
    {"library", "KEYWORD_LIBRARY"},
    {"cell", "KEYWORD_CELL"},
    {"area", "KEYWORD_AREA"},
    {"pin", "KEYWORD_PIN"},
    {"direction", "KEYWORD_DIRECTION"},
    {"input", "KEYWORD_INPUT"},
    {"output", "KEYWORD_OUTPUT"}
};

// Lexer constructor
Lexer::Lexer(string filename) : pos(0), line(1), column(1) {
        ifstream file(filename);
        if (!file.is_open()) {
            cerr << "Error opening file: " << filename << endl;
            exit(1);
        }
        input.assign((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
        file.close();
    }

char Lexer::peek() {
    if (pos >= input.size()) return '\0'; // EOF
    return input[pos];
}

char Lexer::peek(int offset) {
    if (pos + offset >= input.size()) return '\0'; // EOF
    return input[pos + offset];
}

char Lexer::advance() {
        if (pos >= input.size()) return '\0'; // EOF
        char c = input[pos];
        pos++;
        // Update line/column tracking
        if (c == '\n') {
            line++;
            column = 1;
        } else {
            column++;
        }
        return c;
    }

void Lexer::skipWhitespace() {
    while (isspace(peek())) 
        {
            advance();
        }
        
    }

void Lexer::skipComment() {
        if (peek() == '/' && peek(1) == '/') {
            // Skip // comment
            while (peek() != '\n' && peek() != '\0') {
                advance();
            }
        }   else if (peek() == '/' && peek(1) == '*') {
            // Skip /* */ comment
            advance(); // skip '/'
            advance(); // skip '*'
            while (!(peek() == '*' && peek(1) == '/') && peek() != '\0') {
                advance();
            }
            if (peek() == '*' && peek(1) == '/') {
                advance(); // skip '*'
                advance(); // skip '/'
            }
        }
    }

Token Lexer::readNumber() {
        Token token;
        token.type = "NUMBER";
        token.line = line;  
        token.column = column;

        while (isdigit(peek()))
        {
            token.value += advance();
        }
        
        if (peek() == '.') {
            token.value += advance(); // add decimal point
            while (isdigit(peek())) {
                token.value += advance();
            }
        }
        
        if (peek() == 'e' || peek() == 'E') {
            token.value += advance(); // add exponent
            if (peek() == '+' || peek() == '-') {
                token.value += advance(); // add exponent sign
            }
            while (isdigit(peek())) {
                token.value += advance();
            }
        }
        // TO DO: Return NUMBER token
        return token;
    }

Token Lexer::readIdentifier() {
        Token token;
        token.type = "IDENTIFIER";
        token.line = line;
        token.column = column;

        while (isalnum(peek()) || peek() == '_') {
            token.value += advance();
        }

        // Check if it's a keyword
        if (keywords.find(token.value) != keywords.end()) {
            token.type = keywords[token.value]; // Set to specific keyword type
        }       
        // TO DO: Return KEYWORD or IDENTIFIER token
        return token;   
    }

Token Lexer::readString() {
        Token token;
        token.type = "STRING";
        token.line = line;
        token.column = column;  

        // skip opening quote
        advance();  
    
        // Read closing quote
        while (peek() != '"' && peek() != '\0') {
            if (peek() == '\\') { // Handle escape sequences
                token.value += advance(); // add backslash
                if (peek() != '\0') {
                    token.value += advance(); // add escaped character
                }
            } else {
                token.value += advance();
            }
        }

        if (peek() == '"') {
            advance(); // skip closing quote
        }
        // TO DO: Return STRING token
        return token;
    }

vector<Token> Lexer::tokenize() {  
        vector<Token> tokens;

        while (peek() != '\0') {
            skipWhitespace();
            skipComment();

            if (isdigit(peek())) {
                tokens.push_back(readNumber());
            } else if (isalpha(peek()) || peek() == '_') {
                tokens.push_back(readIdentifier());
            } else if (peek() == '"' || peek() == '\'') {  // ADDED single quote
                tokens.push_back(readString());
            } else {
                // Handle single character tokens
                Token token;
                token.line = line;
                token.column = column;

                switch (peek()) {
                    case '(': token.type = "LPAREN"; break;
                    case ')': token.type = "RPAREN"; break;
                    case '{': token.type = "LBRACE"; break;
                    case '}': token.type = "RBRACE"; break;
                    case ':': token.type = "COLON"; break;
                    case ';': token.type = "SEMICOLON"; break;
                    case ',': token.type = "COMMA"; break;
                    default:
                        cerr << "Unknown character: " << peek() << " at line " << line << ", column " << column << endl;
                        advance();
                        continue;
                }
                token.value += advance();
                tokens.push_back(token);
            }
       }

        //  ADD EOF TOKEN
       Token eof;
       eof.type = "EOF_TOKEN";
       eof.value = "";
       eof.line = line;
       eof.column = column;
       tokens.push_back(eof);

        //  RETURN TOKENS
    return tokens;
}

