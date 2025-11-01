#include <iostream>
#include <string>
#include <vector>
#include <cmath>

using std::pow;
using std::string;
using std::vector;
typedef unsigned long long ull;
const size_t prime = pow(10,7) + 7;
const size_t mutiplier = rand() % prime + 1;
//const int mutiplier = 263;

struct Data {
    string pattern, text;
};

Data read_input() {
    Data data;
    std::cin >> data.pattern >> data.text;
    return data;
}

void print_occurrences(const std::vector<int>& output) {
    for (size_t i = 0; i < output.size(); ++i)
    {
    	std::cout << output[i] << " ";
	}
    std::cout << "\n";
}

ull poly_hash(string string)
{
	ull hash_value = 0;
	
	/*for(size_t i=0;i<string.size();i++)
	{
		//hash_value += string[i] * pow(x, i);
		hash_value = (hash_value * mutiplier + string[i]) % prime;
	}*/
	
	for(int i=static_cast<int>(string.size()-1);i>=0;i--)
	{
		hash_value = (hash_value * mutiplier + string[i]) % prime;
	}
	
	return hash_value;
}

vector<ull> pre_compute_hash(string text, string pattern)
{
	//ull *H = new ull[text.size() - pattern.size() + 1];
	vector<ull> H;
	H.resize(text.size() - pattern.size() + 1);
	
	string sub = "";
	for(int i=text.size() - pattern.size();i<text.size();i++)
	{
		sub += text[i];
	}
	H [text.size() - pattern.size()] = poly_hash(sub);
	//H.at(1L) = poly_hash(sub);
	int y = pow(mutiplier, pattern.size());
	
	for(int i = text.size() - pattern.size() - 1; i >= 0; i--)
	{
		H[i] = (H[i + 1] * mutiplier + text[i] - text[i + pattern.size()] * y) % prime;
		//std::cout<<H[i]<<std::endl;
	}
	
	return H;
}

bool compare_string(string str, string pattern, int start, int length)
{
	if(length != pattern.size())
	{
		return false;
	}
	else
	{
		//return substring == pattern;
		for(int i=0;i<length;i++)
		{
			if(str[i + start] != pattern[i])
			{
				return false;
			}
		}
		return true;
	}
}

std::vector<int> get_occurrences(const Data& input) {
    //ull* H = pre_compute_hash();
    
    vector<int> resault;
    vector<ull> H = pre_compute_hash(input.text, input.pattern);
    /*for(int i=0;i<H.size();i++)
    {
    	std::cout<<H[i]<<std::endl;
	}*/
	ull pattern_hash = poly_hash(input.pattern);
	//std::cout<<"pattern_hash: "<<pattern_hash<<std::endl;
	//string substring;
    for(int i=0;i<=input.text.size() - input.pattern.size();i++)
    {
    	if(pattern_hash != H[i])
    	{
    		continue;
		}
		else
		{
			//std::cout<<"1"<<std::endl;
			//substring.clear();
		
			//substring.assign(input.text, input.text.size()-input.pattern.size()-i, input.pattern.size());
    		if(compare_string(input.text, input.pattern, input.text.size()-input.pattern.size()-i, input.pattern.size()))
    		{
    			resault.push_back(i);
			}
		}
		
	}
	
	return resault;
}


int main() {
    std::ios_base::sync_with_stdio(false);
    print_occurrences(get_occurrences(read_input()));
    //std::cout<<compare_string("aaa","aab");
	return 0;
}
