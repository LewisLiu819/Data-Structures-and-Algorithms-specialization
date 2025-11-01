#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using std::string;
using std::vector;
using std::cin;

struct Query {
    string type;
	string str;
    size_t ind;
};

class QueryProcessor {
    int bucket_count;
    // store all strings in one vector
    vector<vector<string>> strings;
    size_t hash_func(const string& s) const {
        static const size_t multiplier = 263;
        static const size_t prime = 1000000007;
        unsigned long long hash = 0;
        
		for (int i = static_cast<int> (s.size()) - 1; i >= 0; --i)
        {
        	hash = (hash * multiplier + s[i]) % prime;
		}
        return hash % bucket_count;
    }

public:
    explicit QueryProcessor(int bucket_count): bucket_count(bucket_count) 
	{
		strings.resize(bucket_count);
	}

    Query readQuery() const {
        Query query;
        cin >> query.type;
        if (query.type != "check")
            cin >> query.str;
        else
            cin >> query.ind;
        return query;
    }

    void writeSearchResult(bool was_found) const {
        std::cout << (was_found ? "yes\n" : "no\n");
    }

    void processQuery(const Query& query) {
        int index = hash_func(query.str);
        
		if(query.type == "add")
        {
        	bool found = false;
        	
        	for(int i=0;i<strings[index].size();i++)
        	{
        		if(query.str == strings[index].at(i))
        		{
        			found = true;
				}
			}
			
			if(!found)
			{
				strings[index].push_back(query.str);
			}
		}
		else if(query.type == "del")
		{
			for(int i=0;i<strings[index].size();i++)
			{
				if(strings[index].at(i) == query.str)
				{
					vector<string>::iterator iter = begin(strings[index]) + i;
					strings[index].erase(iter);
				}
			}
		}
		else if(query.type == "find")
		{
			bool found = false;
			for(int i=0;i<strings[index].size();i++)
			{
				if(strings[index].at(i) == query.str)
				{
					std::cout<<"yes"<<std::endl;
					found = true;
				}
			}
			
			if(!found)
			{
				std::cout<<"no"<<std::endl;
			}
		}
		else if(query.type == "check")
		{
			for(int i=strings[query.ind].size() - 1;i>=0;i--)
			{
				std::cout<<strings[query.ind].at(i)<<' ';
			}
			std::cout<<std::endl;
		}
    }

    void processQueries() {
        int n;
        cin >> n;
        for (int i = 0; i < n; ++i)
            processQuery(readQuery());
    }
};

int main() {
    std::ios_base::sync_with_stdio(false);
    int bucket_count;
    cin >> bucket_count;
    QueryProcessor proc(bucket_count);
    proc.processQueries();
    return 0;
}
