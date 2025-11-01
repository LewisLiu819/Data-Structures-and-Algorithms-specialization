#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cassert>
#include <exception>

using std::string;
using std::vector;
using std::cin;

struct Query {
    string type;
	string s;
    size_t ind;
};

class QueryProcessor {
    int bucket_count;
    // store all strings in one vector
    vector<vector<string>> elems;
    size_t hash_func(const string& s) const 
	{    
        static const size_t prime = 1000000007;
		static const size_t multiplier = rand() % prime;
        unsigned long long hash = 0;
        
        for (int i = static_cast<int> (s.size()) - 1; i >= 0; --i)
            hash = (hash * multiplier + s[i]) % prime;
        return hash % bucket_count;
    }

public:
    explicit QueryProcessor(int bucket_count): bucket_count(bucket_count) 
	{
		elems.resize(bucket_count);
	}

    Query readQuery() const {
        Query query;
        cin >> query.type;
        if (query.type != "check")
            cin >> query.s;
        else
            cin >> query.ind;
        return query;
    }

    void writeSearchResult(bool was_found) const {
        std::cout << (was_found ? "yes\n" : "no\n");
    }

    void processQuery(const Query& query) { 
        int hash_index = hash_func(query.s);
        //std::cout<<"hash_index: "<<hash_index<<std::endl;
		if (query.type == "check") {
            // use reverse order, because we append strings to the end
            hash_index = query.ind;
            for (int i = static_cast<int>(elems.at(hash_index).size()) - 1; i >= 0; --i)
            {
            	if (hash_func(elems.at(hash_index).at(i)) == query.ind)
            	{
            		std::cout << elems.at(hash_index).at(i) << " ";
				}
			}
            std::cout << "\n";
            
        } 
		else 
		{ 
        	if(query.type == "find")
        	{
        		bool found = false;
        		for(int i=0;i<elems.at(hash_index).size();i++)
        		{
        			//std::cout<<elems.at(hash_index).size() ;
        			if(elems.at(hash_index).at(i) == query.s)
        			{
        				found = true;
					}
					//elems.at(hash_index);
				}
				writeSearchResult(found);
			}
			else if(query.type == "add")
			{
				bool found = false;
				//vector<string>::iterator iter = begin(elems.at(hash_index));
				for(int i=0;i<elems.at(hash_index).size();i++)
				{
					if(elems.at(hash_index).at(i) == query.s)
					{
						found = true;
						return;
					}
				}
				
				if(!found)
				{
					elems.at(hash_index).push_back(query.s);
				}
			}
			else if(query.type == "del")
			{
				vector<string>::iterator iter = begin(elems.at(hash_index));
				for(int i=0;i<elems.at(hash_index).size();i++)
				{ 	
					if(elems.at(hash_index).at(i) == query.s)
					{
						elems.at(hash_index).erase(iter);
					}
					iter++;
				}
			}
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
