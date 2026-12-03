#include <iostream>
#include <string>
#include <vector>
#include <iterator>
#include <cstdlib>
#include<cctype>
#include <memory>
using namespace std;
enum class TokenType {
    LBrace, RBrace, LBracket, RBracket, Colon, Comma,
    String, Number, True, False, Null, End
};
struct JsonValue;
using JsonValuePtr = std::shared_ptr<JsonValue>;

struct JsonValue {
    enum class Kind { Null, Bool, Number, String, Array, Object };

    Kind        kind   = Kind::Null;
    bool        boolean = false;
    double      number  = 0.0;
    std::string str;

    std::vector<JsonValuePtr> elements;                          // Array 用
    std::vector<std::pair<std::string, JsonValuePtr>> members;   // Object 用
};
//Kind kind;                    // 标记：这个节点是哪一种值
//bool boolean;                 // ┐
//double number;              // │ 三个字段里同一时刻只有一个有意义
//std::string str;                  // ┘
//std::vector<JsonValuePtr> elements;                        // Array 的子节点
//std::vector<std::pair<std::string, JsonValuePtr>> members; // Object 的键值对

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
void print_value(const JsonValuePtr &v,int indent ){
string pad(indent,' ');
switch(v->kind){
case  JsonValue ::Kind ::Null: cout<<"Null\n";return;
case  JsonValue ::Kind ::Bool : cout<<"Bool("<<(v->boolean?"true":"false")<<")\n";return;
case  JsonValue ::Kind ::String : cout<<"String(\""<<v->str<<"\")\n";return;
case JsonValue::Kind::Number: cout<<"Number("<<v->number<<")\n";return;
case JsonValue::Kind::Array:
cout<<"Array\n";
for(auto& e:v->elements){
cout<<pad<<"  ";
print_value(e,indent+2);
}
return;
case JsonValue::Kind::Object:
        std::cout << "Object\n";
        for (auto& m : v->members) {
            std::cout << pad << "  \"" << m.first << "\": ";
            print_value(m.second, indent + 2);
        }
        return;

}

}

int main() {
   
   // dump(tokenize(s));

auto num1=make_shared<JsonValue>(); //1.造出来
num1->kind=JsonValue::Kind::Number;//2. 说明是哪种值
num1->number=1;//填内容

auto b1=make_shared<JsonValue>(); //1.造出来
b1->kind=JsonValue::Kind::Bool;//2. 说明是哪种值
b1->boolean=true;//填内容
auto nl=make_shared<JsonValue>(); //1.造出来
 
 auto arr=make_shared<JsonValue>(); //1.造出来
arr->kind=JsonValue::Kind::Array ;//2. 说明是哪种值
arr->elements.push_back(b1);
 arr->elements.push_back(nl);
 auto root=make_shared<JsonValue>(); //1.造出来
root->kind=JsonValue::Kind::Object ;//2. 说明是哪种值
root->members.push_back({"a",num1});
root->members.push_back({"b",arr});

print_value(root,0);

    return 0;
}