#include <bits/stdc++.h>
using namespace std;

unsigned long long int fibonacci(int n);

int main()
{
	int n;
	unsigned long long int n_fib;
	
	cin>>n;
	n_fib = fibonacci(n);
	cout<<n_fib;
	
	return 0;
}

unsigned long long int fibonacci(int n)
{
	unsigned long long int prev = 0;
	unsigned long long int present = 1;
	unsigned long long int temp;
	if(n <= 1)
	{
		return n;
	}
	
	for(int i=2;i<=n;i++)
	{
		temp = prev;
		prev = present;
		present = present + temp;
	}
	
	return present;
}
