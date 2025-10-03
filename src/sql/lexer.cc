#include "lexer.hh"
#include <iostream>

namespace apulaz {
    namespace sql {
        Lexer::Lexer() : position(0)
        {};

        Lexer::Lexer(const std::string& sql)
            : input(sql), position(0)
        {};

        void Lexer::advance() {
            position++;
        };

        void Lexer::skipWhitespace() {
            while (position < input.size() && std::isspace(input[position])) {
                advance();
            }
        };

        // EOI - END OF INPUT
        inline bool Lexer::isEOI() {
            if (position >= input.size()) {
                return true;
            }
            return false;
        }

        inline char Lexer::getCurrentChar() {
            return input[position];
        }

        Token Lexer::parseLiteralString() {
            /*
            *   1. Экранирование одинарной кавычки не реализовано,
            *   если пользователь отправит сообщени 'quot\'quot',
            *   то строковым литералом будет являться конструкция quot\
            *   и дальше уже будут ошибки
            */
            size_t start_literal_string = position;
            while (getCurrentChar() != '\'') {
                if (isEOI()) {
                    return {TokenType::UNKNOWN, "Ожидалась закрывающаяся кавычка для STRING", start_literal_string};
                }
                advance();
            }

            auto count_symbols = position - start_literal_string;
            advance();
            return {TokenType::STRING, input.substr(start_literal_string, count_symbols), start_literal_string};
        }


        std::string Lexer::nextWord() {
            auto start_pos_word = position;

            while(!isEOI() && (std::isalnum(getCurrentChar()) || getCurrentChar() == '_')) {
                advance();
            }

            auto count_symbols = position - start_pos_word;
            return input.substr(start_pos_word, count_symbols);
        }


        bool Lexer::isKeyword(std::string& word) {
            std::transform(word.begin(), word.end(), word.begin(), 
                        [](unsigned char c){ return std::tolower(c); });

            if (keywords.count(word)) {
                return true;
            }

            return false;
        }


        std::vector<Token> Lexer::read(std::string& input, bool with_end) {
            this->input = input;
            this->position = 0;
            std::vector<Token> tokens;
            Token token;
            for (token = nextToken(); token.type != TokenType::END; token = nextToken()) {
                tokens.push_back(token);
            }

            if (with_end) tokens.push_back(token);
            
            return tokens;
        }


        Token Lexer::nextToken() {
            skipWhitespace();

            if (isEOI()) {
                return {TokenType::END, "HAPPY END INPUT", position};
            }

            char ch = getCurrentChar();

            switch (ch) {
                case '*': advance(); return {TokenType::STAR, "*", position};
                case ',': advance(); return {TokenType::COMMA, ",", position};
                case ';': advance(); return {TokenType::SEMICOLON, ";", position};
                case '(': advance(); return {TokenType::LPAREN, "(", position};
                case ')': advance(); return {TokenType::RPAREN, ")", position};
                case '=': advance(); return {TokenType::EQ, "=", position};
                case '<': advance(); return {TokenType::LT, "<", position};
                case '>': advance(); return {TokenType::GT, ">", position};
                case '\'': advance(); return parseLiteralString();
            }

            auto start_pos = position;
            auto word = nextWord();

            if (auto keyword = word; isKeyword(keyword)) {
                return {keywords.at(keyword), word, start_pos};
            }

            auto isInteger = [](const std::string& word) {
                size_t pos = 0;
                while (pos < word.length()) {
                    if (!std::isdigit(word[pos])) {
                        return false;
                    }

                    pos++;
                }

                return true;
            };

            if (isInteger(word)) {
                return {TokenType::INTEGER, word, start_pos};
            }

            auto isIdentifier = [](const std::string& word) {
                size_t pos = 0;
                if (std::isdigit(word[pos])) {
                    return false;
                }

                while (pos < word.length()) {
                    if (!(std::isalnum(word[pos]) || word[pos] == '_')) {
                        return false;
                    }

                    pos++;
                }

                return true;
            };

            if (isIdentifier(word)) {
                return {TokenType::IDENTIFIER, word, start_pos};
            }

            return {TokenType::UNKNOWN, word, start_pos};
        };
    };
};
