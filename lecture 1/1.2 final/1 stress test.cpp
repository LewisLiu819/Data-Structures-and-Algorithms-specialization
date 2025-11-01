#include <bits/stdc++.h>
using namespace std;

int fibonacci(int n);

int naive_fibonacci(int n);

int main()
{
	int n,fib1,fib2;
	
	while(true)
	{
		int size = rand() % 10;
		
		for(int i=0;i<size;i++)
		{
			n = rand() % 10;
			fib1 = fibonacci(n);
			fib2 = naive_fibonacci(n);
			
		}
		if(fib1 == fib2)
		{
			cout<<"PASSED! "<<endl;
		}
		else
		{
		cout<<"FAILED! value :"<<n<<" resault1: "<<fib1<<" resault2: "<<fib2<<endl;
			break;
		}
	}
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
	
	for(int i=2;i<=n;i++)
	{
		long long int temp = prev;
		prev = present;
		present = present + temp;
	}
	
	return present;
}

int naive_fibonacci(int n)
{
	long long int fibonacci;
	
	if(n <= 1)
	{
		return n;
	}
	else
	{
		return naive_fibonacci(n-1) + naive_fibonacci(n-2);
	}
	
}


