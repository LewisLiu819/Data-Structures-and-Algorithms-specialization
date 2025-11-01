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

unsigned long long int lcm(unsigned long long int a, unsigned long long int b)
{
	long long int GCD = gcd(a, b);
	
	if(a == b)
	{
		return a;
	}
	
	return ((a/GCD) * b);
}

int main()
{
	unsigned long long int a,b;
	
	cin>>a>>b;
	
	cout<<lcm(a,b);
	
	return 0;
}
