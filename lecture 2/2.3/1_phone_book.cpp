#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <cmath>

using std::string;
using std::vector;
using std::cin;
using std::pair;

struct Query {
    string type;
	string name;
    int number;
};

int contactSize = 0;

vector<Query> read_queries() {
    int n;
    cin >> n;
    vector<Query> queries(n);
    for (int i = 0; i < n; ++i) {
        cin >> queries[i].type;
        if (queries[i].type == "add")
        {
            cin >> queries[i].number >> queries[i].name;
            contactSize++;
        }
        else
            cin >> queries[i].number;
    }
    return queries;
}

void write_responses(const vector<string>& result) {
    for (size_t i = 0; i < result.size(); ++i)
        std::cout << result[i] << "\n";
}
static int rand_number = rand();
int hash_function(int number, const int m)
{
	static long long int p = std::pow(10,7) + 7;
	
	//srand(std::time(0));
	int a = rand_number % (p - 2) + 1;
	int b = rand_number % (p - 1);
	
	int result = ((number * a + b) % p) % m;
	
	//std::cout<<result<<std::endl;
	return result;
}

vector<string> process_queries(const vector<Query>& queries) {
    vector<string> result;
    // Keep list of all existing (i.e. not deleted yet) contacts.
    //vector<Query> contacts;
    vector<vector<pair<int,string>>> contacts(contactSize * 0.7);
    int load_factor = 0;
    int contacts_stored = 0;
    for(int i=0;i<queries.size();i++)
    {
		int hash_index = hash_function(queries.at(i).number, contacts.size());
    	if(queries.at(i).type == "add")
    	{
    		bool found = false;
    		for(int j=0;j<contacts.at(hash_index).size();j++)
			{
				if(contacts.at(hash_index).at(j).first == queries.at(i).number)
				{
					found = true;
					contacts.at(hash_index).at(j).second = queries.at(i).name;
				}
			}
			if(!found)
			{
				contacts.at(hash_index).push_back(make_pair(queries.at(i).number, queries.at(i).name));
			}
		}
		
		if(queries.at(i).type == "find")
		{
			//0 vector<pair<int,string>> temp = contacts.at(hash_index);
			bool found = false;
			for(int j=0;j<contacts.at(hash_index).size();j++)
			{
				if(contacts.at(hash_index).at(j).first == queries.at(i).number)
				{
					found = true;
					result.push_back(contacts.at(hash_index).at(j).second);
				}
			}
			
			if(!found)
			{
				result.push_back("not found");
			}
		}
		
		if(queries.at(i).type == "del")
		{
			vector<pair<int,string>> temp = contacts.at(hash_index);
			for(int j=0;j<temp.size();j++)
			{
				if(temp.at(j).first == queries.at(i).number)
				{
					auto iter = contacts.at(hash_index).begin() + j;
					contacts.at(hash_index).erase(iter);
				}
			}
		} 
	}
    
	/*for (size_t i = 0; i < queries.size(); ++i)
        if (queries[i].type == "add") {
            bool was_founded = false;
            // if we already have contact with such number,
            // we should rewrite contact's name
            for (size_t j = 0; j < contacts.size(); ++j)
                if (contacts[j].number == queries[i].number) {
                    contacts[j].name = queries[i].name;
                    was_founded = true;
                    break;
                }
            // otherwise, just add it
            if (!was_founded)
                contacts.push_back(queries[i]);
        } else if (queries[i].type == "del") {
            for (size_t j = 0; j < contacts.size(); ++j)
                if (contacts[j].number == queries[i].number) {
                    contacts.erase(contacts.begin() + j);
                    break;
                }
        } else {
            string response = "not found";
            for (size_t j = 0; j < contacts.size(); ++j)
                if (contacts[j].number == queries[i].number) {
                    response = contacts[j].name;
                    break;
                }
            result.push_back(response);
        }*/
        
    return result;
}

int main() {
    write_responses(process_queries(read_queries()));
    return 0;
}
