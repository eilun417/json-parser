#include <iostream>
#include <string>
#include <vector>
#include <iterator>
#include <cstdlib>

enum class TokenType {
    LBrace, RBrace, LBracket, RBracket, Colon, Comma,
    String, Number, True, False, Null, End
};

struct Token {
    TokenType type;
    std::string text;   // 原文内容
    size_t pos;         // 在输入里的起始位置
};

const char* NAME[] = {
    "LBrace","RBrace","LBracket","RBracket","Colon","Comma",
    "String","Number","True","False","Null","End"
};

// ================= 你要写的部分 =================
std::vector<Token> tokenize(const std::string& in) {
    std::vector<Token> tokens;
Token token;
    for(size_t  i=0;i<in.size();i++){
if(in[i]=='{'){
token.type=TokenType::LBrace;
token.text="{";
token.pos=i;
tokens.push_back(token);
}
if(in[i]=='}'){
token.type=TokenType::RBrace;
token.text="}";
token.pos=i;
tokens.push_back(token);
}
if(in[i]=='['){
token.type=TokenType::LBracket;
token.text="[";
token.pos=i;
tokens.push_back(token);
}
if(in[i]==','){
token.type=TokenType::Comma;
token.text=",";
token.pos=i;
tokens.push_back(token);
}
if(in[i]==']'){
token.type=TokenType::RBracket;
token.text="]";
token.pos=i;
tokens.push_back(token);
}
if(in[i]==':'){
token.type=TokenType::Colon;
token.text=":";
token.pos=i;
tokens.push_back(token);
}

}
Token endTok;
endTok.type = TokenType::End;
endTok.text = "";
endTok.pos = in.size()-1;
tokens.push_back(endTok);

    return tokens;
}
// ===============================================

// 下面不用改
void dump(const std::vector<Token>& ts) {
    for (auto& t : ts)
        std::cout << NAME[(int)t.type] << " '" << t.text << "' @" << t.pos << "\n";
}

int main() {
    std::string s((std::istreambuf_iterator<char>(std::cin)),
                   std::istreambuf_iterator<char>());
    dump(tokenize(s));
    return 0;
}