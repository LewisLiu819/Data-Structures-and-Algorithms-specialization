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
	int sum = 1;
	for(int i=2;i<=n;i++)
	{
		int temp = prev;
		prev = pres;
		pres = temp + pres;
		//cout<<sum<<' ';
		if(pres >= 10)
		{
			pres = pres - 10;
		}
		sum += pres;
		if(sum >= 10)
		{
			sum = sum - 10;
		}
	}
	
	return sum;
}

int fibonacci_sum_naive(long long n) {
    if (n <= 1)
        return n;

    long long previous = 0;
    long long current  = 1;
    long long sum      = 1;

    for (long long i = 0; i < n - 1; ++i) {
        long long tmp_previous = previous;
        previous = current;
        current = tmp_previous + current;
        sum += current;
    }

    return sum % 10;
}

int main()
{
	int n, fib1, fib2;
	
	while(true)
	{
		int size = rand() % 10000;
		
		for(int i=0;i<size;i++)
		{
			n = rand() % 10;
			fib1 = last_digit(n);
			fib2 = fibonacci_sum_naive(n);
			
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
	
	return 0;
}
