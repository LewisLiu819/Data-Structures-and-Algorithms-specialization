#include <bits/stdc++.h>
using namespace std;

long long int gcd(unsigned long long int a, unsigned long long int b)
{
	if( b == 0)
	{
		return a;
	}
	else
	{
		return gcd(b, a%b);
	}
}

int main()
{
	unsigned long long int m = 0, n = 0;
	
	cin>>m>>n;
	cout<<gcd(m,n);
	
	return 0;
}
