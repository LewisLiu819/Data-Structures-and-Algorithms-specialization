#include <iostream>
#include <string>
#include <vector>
#include <ctime>
#include <cmath>
#include <algorithm>

using std::string;
using std::vector;

typedef unsigned long long ull;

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

ull hash_function(const string& s, const int& prime, const int& mutiplier)
{
	ull result = 0;
	
	for(int i=s.size()-1;i>=0;i--)
	{
		result = (result * mutiplier + s[i]) % prime; 
	}
	
	return result ;
}

bool compare_strings(const string& str, int start, int length, const string& pattern)
{
    if (start + length > str.size())
    {
        return false;
    }
    for (int i = start; i < start + length; i++)
    {
        if (str[i] != pattern[i - start])
        {
            return false;
        }
    }
    return true;
}

int fast_pow(int a, int b) {
    int res = 1;
    while (b > 0) {
        if (b & 1) {
            res *= a;
        }
        a *= a;
        b >>= 1;
    }
    return res;
}

vector<int> get_occurrences(const Data& input) {
    const ull prime = fast_pow(10, 9) + 7;
    const ull mutiplier = rand() % (prime - 1) + 1;

    const string p = input.pattern, t = input.text;

    vector<int> ans;
    vector<ull> hash_values;
    hash_values.resize(t.size() - p.size() + 1);

    string sub = t.substr(t.size() - p.size(), p.size());
    hash_values.at(t.size() - p.size()) = hash_function(sub, prime, mutiplier);

    ull y = 1;
    for (int i = 1; i <= p.size(); i++)
    {
        y = (y * mutiplier) % prime;
    }

    ull pattern_hash = hash_function(p, prime, mutiplier);
    if(hash_values[t.size() - p.size()] == pattern_hash && compare_strings(t, t.size() - p.size(), p.size(), p))
    {
    	ans.push_back(t.size() - p.size());
	}
    for (int i = t.size() - p.size() - 1; i >= 0; i--)
    {
        hash_values[i] = (hash_values.at(i + 1) * mutiplier + t[i] - t[i + p.size()] * y + prime) % prime;
		
		if (hash_values[i] == pattern_hash)
        {
            if (compare_strings(t, i, p.size(), p))
            {
                ans.push_back(i);
            }
        }
    }
    
     
	std::reverse(ans.begin(), ans.end());
    return ans;
}


int main() {
    std::ios_base::sync_with_stdio(false);
    srand(time(0));
    print_occurrences(get_occurrences(read_input()));
    //std::cout<<compare_strings("aaaaaaaaa", 4, 3, "aaa");
	return 0;
}
