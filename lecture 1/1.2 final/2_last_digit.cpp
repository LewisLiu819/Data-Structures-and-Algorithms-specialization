#include <bits/stdc++.h>
using namespace std;

int last_digit(int n)
{
	if(n<= 1)
	{
		return n;
	}
	
	int prev = 0;
	int pres = 1;
	for(int i=2;i<=n;i++)
	{
		int temp = prev;
		prev = pres;
		pres = temp + pres;
		if(pres >= 10)
		{
			pres = pres - 10;
		}
	}
	
	return pres;
}

int main()
{
	int n, last_dig;
	
	cin>>n;
	last_dig = last_digit(n);
	cout<<last_dig<<endl;
	
	return 0;
}
