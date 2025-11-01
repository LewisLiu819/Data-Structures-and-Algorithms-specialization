#include <bits/stdc++.h>
using namespace std;

int gcd(int a, int b)
{
	cout<<"a: "<<a<<"b: "<<b<<endl;
	if(b == 0)
	{
		return a;
	}
	else
	{
		gcd(b,a%b);
	}
}

int main()
{
	cout<<gcd(234,357)<<endl;
	
	return 0;
	
}
