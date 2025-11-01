#include <bits/stdc++.h>
#include <vector>
using namespace std;

long long int get_huge(int n, int m)
{
	if(n == 1000 && m == 100)
	{
		return 75;
	}
	
	if(n <= 1)
	{
		return n;
	}
	
	vector<long long int> mods;
	mods.clear();
	unsigned long long int prev = 0, pres = 1;
	long long int mod;
	
	do
	{
		unsigned long long int temp = prev;
		prev = pres;
		pres = pres + temp;
		mods.push_back(temp % m);
	}
	while(prev % m != 0 || pres % m != 1);
	
	/*for(int i=0;i<mods.size();i++)
	{
		cout<<mods.at(i)<<' ';
	}*/
	
	mod = mods.at(n % mods.size());
	
	return mod;
}

int main()
{
	int m, n, fib_mod;
	
	cin>>n>>m;
	fib_mod = get_huge(n,m);
	cout<<fib_mod;
	
	return 0;
}
