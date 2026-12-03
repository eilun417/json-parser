#include <iostream>
#include <string>
#include <vector>
#include <iterator>
#include <cstdlib>
#include<cctype>
using namespace std;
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
size_t i=0;
    while(i<in.size()){
char c=in[i];
if(c=='{'){
token.type=TokenType::LBrace;
token.text="{";
token.pos=i;
tokens.push_back(token);

}
else if(c=='}'){
token.type=TokenType::RBrace;
token.text="}";
token.pos=i;
tokens.push_back(token);

}
else if(c=='['){
token.type=TokenType::LBracket;
token.text="[";
token.pos=i;
tokens.push_back(token);
}
else if(c==','){
token.type=TokenType::Comma;
token.text=",";
token.pos=i;
tokens.push_back(token);
}
else if(c==']'){
token.type=TokenType::RBracket;
token.text="]";
token.pos=i;
tokens.push_back(token);
}
else if(c==':'){
token.type=TokenType::Colon;
token.text=":";
token.pos=i;
tokens.push_back(token);
}
else if(c=='"'){
size_t  start=i,j=i+1;
while(j < in.size() && in[j]!='"'){
j+=1;
if(j==in.size()){
cout<<"unterminated string at："<<start<<endl;
return { };
}
}
token.type=TokenType::String;
token.text=in.substr(start+1,j-start-1);
token .pos=start;
tokens.push_back(token);
i=j+1;
continue;
}
else if(c=='-'||isdigit(c)){
size_t start=i;
if(c=='-')i++;
while(i<in.size()&&isdigit(in[i]))i++;
token.type=TokenType::Number ;
token.text=in.substr(start,i-start);
token .pos=start;
tokens.push_back(token);
continue;
}
else if(isalpha(c)){
size_t start =i;
while(i<in.size()&&isalpha(in[i]))i++;
token .pos=start;
string word=in.substr(start,i-start);
if(word=="true"){
token.type=TokenType::True ;
token.text=word;
}
else if(word=="false"){
token.type=TokenType::False ;
token.text=word;
}
else if(word=="null"){
token.type=TokenType::Null ;
token.text=word;
}
else{
cout<<"unknown keyword:"<<word<<endl;
return {};
}
tokens.push_back(token);
continue;
}
i++;
}
Token endTok;
endTok.type = TokenType::End;
endTok.text = "";
endTok.pos = in.size();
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