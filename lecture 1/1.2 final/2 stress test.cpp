#include <bits/stdc++.h>
#include <cassert>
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

int get_fibonacci_last_digit_naive(int n) {
    if (n <= 1)
        return n;

    int previous = 0;
    int current  = 1;

    for (int i = 0; i < n - 1; ++i) {
        int tmp_previous = previous;
        previous = current;
        current = tmp_previous + current;
    }

    return current % 10;
}

void test(int n)
{
	assert(last_digit(n) == get_fibonacci_last_digit_naive(n));
}

int main()
{
	int n, last_dig;
	int fib1, fib2;
	/*cin>>n;
	last_dig = last_digit(n);
	cout<<last_dig<<endl;*/
	
	
	while(true)
	{
		int size = rand() % 10;
		
		for(int i=0;i<size;i++)
		{
			n = rand() % 1000;
			//test(n);
			fib1 = last_digit(n);
			fib2 = get_fibonacci_last_digit_naive(n);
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
