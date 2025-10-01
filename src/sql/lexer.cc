#include "lexer.hh"
#include <cctype>

namespace apulaz {
    namespace sql {
        Lexer::Lexer(const std::string& sql)
            : input(sql), position(0)
        {};

        void Lexer::advance() {
            position++;
        };

        void Lexer::skipWhitespace() {
            if (position < input.size() && std::isspace(input[position])) {
                advance();
            }
        };

        inline bool Lexer::isEndInput() {
            if (position >= input.size()) {
                return true;
            }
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
            char ch;
            do {
                advance();
                ch = getCurrentChar();
            } while (!isEndInput() && ch != '\'');

            if (ch == '\'') {
                size_t end_literal_string = position - 1;
                size_t count_symbols = end_literal_string - start_literal_string;

                std::string literal_string = input.substr(start_literal_string, count_symbols);
                return {TokenType::STRING, literal_string, start_literal_string};
            }

            return {TokenType::UNKNOWN, "Ожидалась закрывающаяся кавычка", start_literal_string};
        }

        Token Lexer::parseNumber() {
            size_t start_pos_digits = position;

            char ch;
            do {
                advance();
                ch = getCurrentChar();
            } while (!isEndInput && isdigit(ch));

            if (isdigit(ch)) {
                size_t count_symbols = position - start_pos_digits;
                std::string number = input.substr(start_pos_digits, count_symbols);
                return {TokenType::INTEGER, number, start_pos_digits};
            }

            if (isspace(ch)) {
                size_t end_pos_digits = position - 1;
                size_t count_symbols = end_pos_digits - start_pos_digits;
                std::string number = input.substr(start_pos_digits, count_symbols);
                return {TokenType::INTEGER, number, start_pos_digits};
            }

            return {TokenType::UNKNOWN, "Ожидалася токен NUMBER, но получил " + ch, position};
        }

        Token Lexer::parseIdentifier() {
            size_t start_pos_identifier = position;

            char ch;
            do {
                advance();
                ch = getCurrentChar();
            } while (!isEndInput() && (isalnum(ch) || ch == '_');

            if (isalpha(ch) || isdigit(ch) || ch == '_') {
                size_t count_symbols = position - start_pos_identifier;
                std::string identifier = input.substr(start_pos_identifier, count_symbols);
                return {TokenType::IDENTIFIER, identifier, start_pos_identifier};
            }

            if (isspace(ch)) {
                size_t end_pos_identifier = position - 1;
                size_t count_symbols = end_pos_identifier - start_pos_identifier;
                std::string identifier = input.substr(start_pos_identifier, count_symbols);
                return {TokenType::IDENTIFIER, identifier, start_pos_identifier};
            }

            return {TokenType::UNKNOWN, "Ожидался токен IDENTIFIER, но получил символ " + ch, position};
        }

        Token Lexer::nextToken() {
            skipWhitespace();

            if (isEndInput()) {
                return {TokenType::END, ""};
            }

            char ch = getCurrentChar();

            if (ch == '\'') {
                return parseLiteralString();
            }

            if (isdigit(ch)) {
                return parseNumber();
            }
            
            if (isalpha(ch)) {
                return parseIdentifier();
            }

            switch (ch) {
                case '*': advance(); return {TokenType::STAR, "*"};
                case ',': advance(); return {TokenType::COMMA, ","};
                case ';': advance(); return {TokenType::SEMICOLON, ";"};
                case '(': advance(); return {TokenType::LPAREN, "("};
                case ')': advance(); return {TokenType::RPAREN, ")"};
                case '=': advance(); return {TokenType::EQ, "="};
                case '<': advance(); return {TokenType::LT, "<"};
                case '>': advance(); return {TokenType::GT, ">"};
                default:
                    advance();
                    return {TokenType::UNKNOWN, std::string(1, ch), position};
            }
        };
    };
};
