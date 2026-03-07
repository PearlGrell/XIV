#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

#include "lexer/lexer.hpp"

using namespace std;

int main(const int argc, char *argv[])
{
    if (argc < 2)
    {
        cout << "Usage: " << argv[0] << " <file>" << endl;
        return EXIT_FAILURE;
    }

    string content;
    {
        fstream file(argv[1], ios::in);
        if (!file)
        {
            cout << "Unable to open file: " << argv[1] << endl;
            return EXIT_FAILURE;
        }
        stringstream buff;
        buff << file.rdbuf();
        content = buff.str();
    }

    Lexer lexer(content);
    lexer.tokenize();
    vector<Token> tokens = lexer.get_tokens();

    for (auto &t : tokens)
    {
        std::cout << t.value << std::endl;
    }
    return EXIT_SUCCESS;
}