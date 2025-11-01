#include <iostream>
#include <vector>
#include <string>
#include <cmath>
#include <ctime>
//#include <windows.h>

using std::string;
using std::vector;
using std::cin;
using std::pair;
using std::pow;

struct Query {
    string type, name;
    int number;
};

struct Contact{
	string name;
	int number;
};

int contact_size = 0;
vector<Query> read_queries() {
    int n;
    cin >> n;
    vector<Query> queries(n);
    for (int i = 0; i < n; ++i) {
        cin >> queries[i].type;
        if (queries[i].type == "add")
        {
        	cin >> queries[i].number >> queries[i].name;
        	contact_size++;
		}
        else
        {
        	cin >> queries[i].number;
		}
    }
    return queries;
}

void write_responses(const vector<string>& result) {
    for (size_t i = 0; i < result.size(); ++i)
    {
    	std::cout << result[i] << "\n";
	}
}

long long int hash_function(long long int num, long long int buckets)
{
	const size_t prime = pow(10,7) + 7;
	
	const static long long int a = rand() % (prime - 1) + 1;
	const static long long int b = rand() % (prime - 1);
	
	//std::cout<<"a: "<<a<<"  b: "<<b<<std::endl;
	long long int result = (a * num + b) % prime;
	
	return result % buckets;
}

vector<string> process_queries(const vector<Query>& queries) {
    vector<string> result;
    // Keep list of all existing (i.e. not deleted yet) contacts.
    vector<vector<Contact>> contacts;
    Contact temp_contact;
    long long int buckets = std::ceil(contact_size * 0.7);
    
    contacts.resize(buckets);
    
    for(size_t i=0;i<queries.size();i++)
    {
    	long long int index = hash_function(queries[i].number, buckets);  //save the hashed value of the given text;
    	
		if(queries[i].type == "add")
    	{
    		//std::cout<<"add process..."<<std::endl;
    		bool found = false;
    		
    		for(size_t j=0;j<contacts[index].size();j++) //traverse the vector of the hashed value(index);
    		{
    			if(contacts[index].at(j).number == queries[i].number)
    			{
    				contacts[index].at(j).name = queries[i].name;
    				found = true;
				}
			}
			
			if(!found)
			{
				temp_contact.name = queries[i].name;
    			temp_contact.number = queries[i].number;
    			contacts[index].push_back(temp_contact);
			}
		}
		else if(queries[i].type == "del")
		{
			
			for(size_t j=0;j<contacts[index].size();j++)
			{
				if(contacts[index].at(j).number == queries[i].number)
				{
					auto iter = contacts[index].begin() + j;
					//std::cout<<"found"<<std::endl;
					contacts[index].erase(iter);
				}
			}
		}
		else if(queries[i].type == "find")
		{
			bool found = false;
			for(size_t j=0;j<contacts[index].size();j++)
			{
				if(contacts[index].at(j).number == queries[i].number)
				{
					result.push_back(contacts[index].at(j).name);
					found = true;
				}
			}
			
			if(!found)
			{
				result.push_back("not found");
			}
		}
	}
    
    return result;
}

int main() {
	srand(time(0));
    write_responses(process_queries(read_queries()));
    //hash_function(10,100);
    //Sleep(1000);
	//hash_function(10,100);
	
	return 0;
}
