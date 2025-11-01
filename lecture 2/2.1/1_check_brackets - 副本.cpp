#include <iostream>
#include <stack>
#include <string>

struct Bracket {
    Bracket(char type, int position):
        type(type),
        position(position)
    {}

    bool Matchc(char c) {
        if (type == '[' && c == ']')
            return true;
        if (type == '{' && c == '}')
            return true;
        if (type == '(' && c == ')')
            return true;
        return false;
    }

    char type;
    int position;
};

int main() {
    std::string text;
    getline(std::cin, text);
	
	if(text.size() == 1)
	{
		std::cout<<'1'<<std::endl;
		return 0;
	}
	int position = -1;
	//bool status = false;
    std::stack <Bracket> opening_brackets_stack;
	Bracket temp('a',-1);
    for (int pos = 0; pos < text.length(); ++pos) {
        char next = text[pos];

        if (next == '(' || next == '[' || next == '{') {
        	temp.position = pos;
        	temp.type = next;
        	opening_brackets_stack.push(temp);
        }

        if (next == ')' || next == ']' || next == '}') {
        	temp = opening_brackets_stack.top();
        	opening_brackets_stack.pop();
        		if(!temp.Matchc(next)){
        			position = pos;
					std::cout<<++position<<std::endl;
					break;
				}
			}
        }
	
	if(position == -1 && text.size() % 2 == 0)
	{
		std::cout<<"Success"<<std::endl;
	}
	
    return 0;
}
