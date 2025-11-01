#include <bits/stdc++.h>
#include <exception>
using namespace std;
int main()
{
	vector<int>vec(10);
	
	try
	{
		cout<<vec.at(11)<<endl;
	}
	catch(exception &e)
	{
		cout<<e.what()<<endl;
	}
	
	return 0;
}
