#include <bits/stdc++.h>
using namespace std;

int fibonacci(int n);

int main()
{
	int n = 30,n_fib;
	
	//cin>>n;
	//n_fib = fibonacci(n);
	//cout<<n_fib;
	
	fibonacci(n);
	
	return 0;
}

int fibonacci(int n)
{
	long long int prev = 0;
	long long int present = 1;
	
	if(n <= 1)
	{
		return n;
	}
	
	for(int i=0;i<=n;i++)
	{
		long long int temp = prev;
		prev = present;
		present = present + temp;
		cout<<temp%4<<' ';
	}
	
	return present;
}
