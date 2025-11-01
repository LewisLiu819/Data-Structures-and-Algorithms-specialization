#include <iostream>
#include <vector>
#include <string>
#include <cassert>
#include <algorithm>
#include <stack>

using std::cin;
using std::string;
using std::vector;
using std::cout;
using std::max_element;

class StackWithMax {
    vector<int> stack;
    std::stack<int> max;
	int max_value;
	int prev_max;
  public:

	StackWithMax():max_value(0),prev_max(0),stack()
	{}
    void Push(int value) {
    	if(value > max_value)
    	{
    		//prev_max = max_value;
    		max_value = value;
		}
        stack.push_back(value);
    	max.push(max_value);
    }

    void Pop() {
        assert(stack.size());
        //max_value = (stack.at(stack.size()-1) == max_value ? prev_max : max_value);
        max.pop();
        stack.pop_back();
    }

    int Max() const {
        assert(stack.size());
        //return *max_element(stack.begin(), stack.end());
        return max.top();
    }
};

int main() {
    int num_queries = 0;
    cin >> num_queries;

    string query;
    string value;

    StackWithMax stack;

    for (int i = 0; i < num_queries; ++i) {
        cin >> query;
        if (query == "push") {
            cin >> value;
            stack.Push(std::stoi(value));
        }
        else if (query == "pop") {
            stack.Pop();
        }
        else if (query == "max") {
            cout << stack.Max() << "\n";
        }
        else {
            assert(0);
        }
    }
    return 0;
}
