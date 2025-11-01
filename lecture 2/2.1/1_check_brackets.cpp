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
	
	int position = -1;
	bool status = true;
    std::stack <Bracket> opening_brackets_stack;
	Bracket temp('a',-1);
    for (int pos = 0; pos < text.length(); ++pos) {
        char next = text[pos];

        if (next == '(' || next == '[' || next == '{') {
        	temp.position = pos;
        	temp.type = next;
        	opening_brackets_stack.push(temp);
            // Process opening bracket, write your code here
        }

        if (next == ')' || next == ']' || next == '}') {
        	temp = opening_brackets_stack.top();
        	opening_brackets_stack.pop();
        	
        	switch (temp.type){
				case '(':{
					if(next == ')')
					{
						break;
					}
					else
					{
						position = pos;
					}
					break;
				}
				
				case '[':{
					if(next == ']')
					{
						break;
					}
					else
					{
						position = pos;
					}
					break;
				}
				
				case '{':{
					if(next == '}')
					{
						break;
					}
					else
					{
						position = pos;
					}
					break;
				}
			}
			
		if(position != -1)
		{
			//std::cout<<position<<std::endl;
			break;
		}
            // Process closing bracket, write your code here
        }
    }
	
	if(position != -1)
	{
		std::cout<<++position<<std::endl;
	}
	else
	{
		std::cout<<"Success"<<std::endl;
	}
	
    // Printing answer, write your code here

    return 0;
}
