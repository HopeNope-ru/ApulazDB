
int main() {
    Lexer lex("SELECT * FROM users WHERE id = 1;");
    Token t;
    while ((t = lex.nextToken()).type != TokenType::END) {
        std::cout << "Token: " << (int)t.type << " [" << t.text << "]\n";
    }
}