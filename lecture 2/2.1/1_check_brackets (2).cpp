#include <iostream>
#include <cmath>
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
	int position = std::pow(2,15);
	//bool status = false;
    static std::stack <Bracket> opening_brackets_stack;
	Bracket temp('a',-1);
    for (int pos = 0; pos < text.length(); ++pos) 
	{
        char next = text[pos];

        if (next == '(' || next == '[' || next == '{') {
        	
        	if(pos == text.size()-1 && opening_brackets_stack.empty())
        	{
				//std::cout<<'1'<<std::endl;
        		std::cout<<++pos<<std::endl;
        		return 0;
			}
        	temp.position = pos;
        	temp.type = next;
        	opening_brackets_stack.push(temp);
			position = -1;
        }

        if (next == ')' || next == ']' || next == '}') {
        	if(opening_brackets_stack.empty())
        	{	
				//std::cout<<'2'<<std::endl;
        		std::cout<<++pos<<std::endl;
        		return 0;
			}
    	   	temp = opening_brackets_stack.top();
       		opening_brackets_stack.pop();
       		if(!temp.Matchc(next)){
       			position = pos;
       			//std::cout<<'3'<<std::endl;
				std::cout<<++position<<std::endl;
				return 0;
			}
		}
    }
	
	if(!opening_brackets_stack.empty())
	{
		//std::cout<<opening_brackets_stack.size()<<std::endl;
		for(int i=0;i<opening_brackets_stack.size();i++)
		{
			temp = opening_brackets_stack.top(); 
			opening_brackets_stack.pop();
		}
		//std::cout<<'4'<<std::endl;
		std::cout<<++(temp.position)<<std::endl;
	}
	else if(position == -1)
	{
		std::cout<<"Success"<<std::endl;
	}
	
    return 0;
}
