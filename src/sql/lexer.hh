#include <string>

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


        struct Token {
            TokenType type;
            std::string text;
            std::size_t position;

            Token(TokenType type, std::string(text))
                : Token(type, text, 0)
            {}
                
            Token(TokenType type, std::string(text), std::size_t position)
                : type(type), text(text), position(position)
            {}
        };


        class Lexer {
        public:
            explicit Lexer(const std::string& sql);
            Token nextToken();
        
        private:
            void advance();
            void skipWhitespace();
            Token parseLiteralString();
            Token parseNumber();
            Token parseIdentifier();
            inline bool isEndInput();
            inline char getCurrentChar();
        
        private:
            size_t position;
            std::string input;
        };
    }
}