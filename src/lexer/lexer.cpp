#include "lexer.hpp"

void Lexer::tokenize()
{
    while (!end())
    {
        char c = advance();
        if (isspace(c))
            continue;
        else if (isalpha(c) || c == '_')
        {
            pos--;
            std::string identifier = readIdentifier();
            tokens.push_back(makeIdentifier(identifier));
        }
        else if (isdigit(c))
        {
            pos--;
            std::string number = readNumber();
            tokens.push_back({TokenType::TOK_NUMBER, number});
        }
        else if (c == '"')
        {
            pos--;
            std::string str = readString();
            tokens.push_back({TokenType::TOK_STRING, str});
        }
        else if (c == '(')
        {
            tokens.push_back({TokenType::TOK_LPAREN, "("});
        }
        else if (c == ')')
        {
            tokens.push_back({TOK_RPAREN, ")"});
        }
        else if (c == ';')
        {
            tokens.push_back({TokenType::TOK_SEMICOLON, ";"});
        }
        else if (c == '{')
        {
            tokens.push_back({TokenType::TOK_LBRACE, "{"});
        }
        else if (c == '}')
        {
            tokens.push_back({TokenType::TOK_RBRACE, "}"});
        }
        else if (c == '[')
        {
            tokens.push_back({TokenType::TOK_LBRACKET, "["});
        }
        else if (c == ']')
        {
            tokens.push_back({TokenType::TOK_RBRACKET, "]"});
        }
        else if (c == ',')
        {
            tokens.push_back({TokenType::TOK_COMMA, ","});
        }
        else if (c == '.')
        {
            tokens.push_back({TokenType::TOK_DOT, "."});
        }
        else if (c == '@')
        {
            tokens.push_back({TokenType::TOK_AT, "@"});
        }
        else if (c == ':')
        {
            tokens.push_back({TokenType::TOK_COLON, ":"});
        }
        else if (c == '?' || c == '+' || c == '-' || c == '*' || c == '/' ||
                 c == '<' || c == '>' || c == '=' || c == '!' || c == '.' ||
                 c == '&' || c == '|')
        {
            Token op = readOperator(c);
            tokens.push_back(op);
        }
    }
    tokens.push_back({TokenType::TOK_EOF, ""});
}

bool Lexer::end()
{
    return (pos >= src.size());
}

char Lexer::peek()
{
    if (end())
        return '\0';
    return src[pos];
}

char Lexer::advance()
{
    return src[pos++];
}

std::string Lexer::readIdentifier()
{
    std::string identifier;

    while (!end() && (isalnum(peek()) || peek() == '_'))
    {
        identifier += advance();
    }

    return identifier;
}

std::string Lexer::readNumber()
{
    std::string num;
    bool dot = false;
    while (!end() && ((isdigit(peek()) || (!dot && peek() == '.'))))
    {
        if (peek() == '.')
            dot = true;
        num += advance();
    }
    return num;
}

std::string Lexer::readString()
{
    std::string str;
    advance();
    while (!end() && peek() != '\"')
    {
        str += advance();
    }
    advance();
    return str;
}

bool Lexer::keyword(const std::string &word)
{
    for (auto &k : KEYWORDS)
    {
        if (k == word)
            return true;
    }
    return false;
}

Token Lexer::makeIdentifier(const std::string &id)
{
    if (keyword(id))
        return {TOK_KEYWORD, id};
    else
        return {TOK_IDENTIFIER, id};
}

Token Lexer::readOperator(char c)
{
    char n = peek();

    if (c == '?' && n == '?')
    {
        advance();
        return {TokenType::TOK_NULLCOALESCE, "??"};
    }
    if (c == '?' && n == '.')
    {
        advance();
        return {TokenType::TOK_OPTIONAL_DOT, "?."};
    }

    if ((c == '>' || c == '<' || c == '=' || c == '!') && n == '=')
    {
        advance();
        if (c == '>')
            return {TokenType::TOK_GTE, ">="};
        else if (c == '<')
            return {TokenType::TOK_LTE, "<="};
        else if (c == '=')
            return {TokenType::TOK_ASSIGN, "="};
        else
            return {TokenType::TOK_BOPERATOR, "!="};
    }

    if ((c == '+' || c == '-') && n == c)
    {
        advance();
        if (c == '+')
            return {TokenType::TOK_INCREMENT, "++"};
        else
            return {TokenType::TOK_DECREMENT, "--"};
    }

    if (c == '+' && n == '=')
    {
        advance();
        return {TokenType::TOK_PLUS_ASSIGN, "+="};
    }
    if (c == '-' && n == '=')
    {
        advance();
        return {TokenType::TOK_MINUS_ASSIGN, "-="};
    }
    if (c == '*' && n == '=')
    {
        advance();
        return {TokenType::TOK_MULT_ASSIGN, "*="};
    }
    if (c == '/' && n == '=')
    {
        advance();
        return {TokenType::TOK_DIV_ASSIGN, "/="};
    }

    switch (c)
    {
    case '>':
        return {TokenType::TOK_GT, ">"};
    case '<':
        return {TokenType::TOK_LT, "<"};
    case '=':
        return {TokenType::TOK_ASSIGN, "="};
    case '!':
        return {TokenType::TOK_BANG, "!"};
    case '.':
        return {TokenType::TOK_DOT, "."};
    case '+':
    case '-':
    case '*':
    case '/':
    case '^':
    case '|':
    case '&':
    {
        std::string sval(1, c);
        if (unary(c))
            return {TokenType::TOK_UOPERATOR, sval};
        else
            return {TokenType::TOK_BOPERATOR, sval};
    }
    default:
        return {TokenType::TOK_BOPERATOR, std::string(1, c)};
    }
}

bool Lexer::unary(char c)
{
    if (!(c == '+' || c == '-' || c == '!'))
        return false;

    if (tokens.empty())
        return true;

    TokenType prev = tokens.back().type;
    if (prev == TOK_BOPERATOR || prev == TOK_UOPERATOR || prev == TOK_ASSIGN ||
        prev == TOK_LPAREN || prev == TOK_LBRACE || prev == TOK_LBRACKET ||
        prev == TOK_COLON || prev == TOK_COMMA)
    {
        return true;
    }
    return false;
}