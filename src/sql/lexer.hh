#pragma once
#include <string>
#include <unordered_map>
#include <algorithm>
#include <vector>

namespace apulaz {
    namespace sql {
        enum TokenType {
            SELECT, INSERT, INTO, VALUES, UPDATE, DELETE, 
            FROM, WHERE, CREATE, TABLE, IDENTIFIER,
        
            INTEGER, STRING,
        
            STAR, COMMA, SEMICOLON, LPAREN, RPAREN, 
            EQ, LT, GT,
        
            END, UNKNOWN
        };

        inline std::unordered_map<std::string, TokenType> keywords = {
            {   "select"   , TokenType::SELECT   },
            {   "insert"   , TokenType::INSERT   },
            {   "into"     , TokenType::INTO     },
            {   "values"   , TokenType::VALUES   },
            {   "update"   , TokenType::UPDATE   },
            {   "delete"   , TokenType::DELETE   },
            {   "from"     , TokenType::FROM     },
            {   "where"    , TokenType::WHERE    },
            {   "create"   , TokenType::CREATE   },
            {   "table"    , TokenType::TABLE    }
        };


        struct Token {
            TokenType type;
            std::string text;
            std::size_t position;

            Token()
                : Token(TokenType::UNKNOWN, "EMPTY TOKEN", 0)
            {};

            Token(TokenType type, std::string& text)
                : Token(type, text, 0)
            {};
                
            Token(TokenType type, std::string(text), std::size_t position)
                : type(type), text(text), position(position)
            {};
        };


        class Lexer {
        public:
            explicit Lexer();
            explicit Lexer(const std::string& sql);

            std::vector<Token> read(std::string& input, bool with_end = false);
            Token nextToken();
        
        private:
            void advance();
            void skipWhitespace();
            Token parseLiteralString();
            Token parseNumber();
            Token parseIdentifier();
            bool isKeyword(std::string& word);
            std::string nextWord();
            inline bool isEOI();
            inline char getCurrentChar();
        
        private:
            size_t position;
            std::string input;
        };
    }
}