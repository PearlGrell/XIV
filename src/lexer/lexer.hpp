#ifndef LEXER_HPP
#define LEXER_HPP

#include <string>
#include <vector>

static const std::vector<std::string> KEYWORDS = {
    "object", "func", "let", "return", "if", "else", "for", "switch",
    "case", "default", "break", "throw", "is", "int", "string", "char",
    "float", "bool", "nullable", "throws", "array"};

enum TokenType
{
    TOK_KEYWORD,
    TOK_IDENTIFIER,
    TOK_NUMBER,
    TOK_STRING,
    TOK_LT,
    TOK_GT,
    TOK_GTE,
    TOK_LTE,
    TOK_LPAREN,
    TOK_RPAREN,
    TOK_ASSIGN,
    TOK_PLUS_ASSIGN,
    TOK_MINUS_ASSIGN,
    TOK_MULT_ASSIGN,
    TOK_DIV_ASSIGN,
    TOK_INCREMENT,
    TOK_DECREMENT,
    TOK_NULLCOALESCE,
    TOK_OPTIONAL_DOT,
    TOK_BANG,
    TOK_SEMICOLON,
    TOK_BOPERATOR,
    TOK_UOPERATOR,
    TOK_LBRACE,
    TOK_RBRACE,
    TOK_LBRACKET,
    TOK_RBRACKET,
    TOK_COMMA,
    TOK_DOT,
    TOK_AT,
    TOK_QUESTION,
    TOK_COLON,
    TOK_EOF
};

struct Token
{
    TokenType type;
    std::string value;
};

class Lexer
{
public:
    Lexer(std::string input) : src(input) {};

    void tokenize();
    std::vector<Token> get_tokens()
    {
        return tokens;
    }

private:
    std::string src;
    size_t pos = 0;
    std::vector<Token> tokens;

    bool end();
    char peek();
    char advance();

    std::string readIdentifier();
    std::string readNumber();
    std::string readString();

    Token readOperator(char c);
    bool unary(char c);

    Token makeIdentifier(const std::string &word);
    bool keyword(const std::string &id);
};

#endif