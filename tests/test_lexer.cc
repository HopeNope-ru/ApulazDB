#include "../src/sql/lexer.hh"
#include <iostream>


int main() {
    using namespace apulaz::sql;

    std::unordered_map<std::string, std::vector<TokenType>> test_data = {
        // QUERY: EXPECTED_RESULT
        {"SELECT 1, 23, 4sdf, 'hello world' from my_world", {
            TokenType::SELECT, TokenType::INTEGER, TokenType::COMMA, TokenType::INTEGER, 
            TokenType::COMMA, TokenType::UNKNOWN, TokenType::COMMA, TokenType::STRING, 
            TokenType::FROM, TokenType::IDENTIFIER, TokenType::END
        }},
        {"SelEct fRoM wHere", {TokenType::SELECT, TokenType::FROM, TokenType::WHERE, TokenType::END}},
        {"selec 'erdfh from", {TokenType::IDENTIFIER, TokenType::UNKNOWN, TokenType::END}},
        {"< = > ( ) * ;", {
            TokenType::LT, TokenType::EQ, TokenType::GT, TokenType::LPAREN, TokenType::RPAREN,
            TokenType::STAR, TokenType::SEMICOLON, TokenType::END
        }},
    };

    printf(".............::: START TEST :::...............\n\n");
    Lexer lex = Lexer();
    for (const auto& [query, expected]: test_data) {
        printf("test next statements - %s\n", query.c_str());
        std::string q = query;
        auto result = lex.read(q, true);
        for (size_t i = 0; i < result.size() && i < expected.size(); i++) {
            auto token = result.at(i);
            if (token.type != expected.at(i)) {
                printf("\texpected type %d, but result is %d [%s]\n", expected.at(i), token.type, token.text.c_str());
                continue;
            }

            printf("\ttest success type is expected %d, result is %d %s\n", expected.at(i), token.type, token.text.c_str());
        }
    }
    printf(".............::: END TEST :::...............\n\n");
}