#include <bits/stdc++.h>
#include <vector>
using namespace std;

long long int get_huge(int n, int m)
{
	vector<int> mods; 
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
	
	/*cout<<"mods: ";
	for(int i=0;i<mods.size();i++)
	{
		cout<<mods.at(i)<<' ';
	}
	cout<<endl;*/
	
	mod = mods.at(n % mods.size()) ;
	
	return mod;
}

long long get_fibonacci_huge_naive(long long n, long long m) {
    if (n <= 1)
        return n;

    long long previous = 0;
    long long current  = 1;

    for (long long i = 0; i < n - 1; ++i) {
        long long tmp_previous = previous;
        previous = current;
        current = tmp_previous + current;
    }

    return current % m;
}

int main()
{
	int m, n, fib1, fib2;
	
	while(true)
	{
		int size = rand() % 10;
		
		for(int i=0;i<size;i++)
		{
			n = rand() % 100;
			m = rand() % 1000 + 1;
			fib1 = get_huge(n, m);
			fib2 = get_fibonacci_huge_naive(n, m);
		}
		if(fib1 == fib2)
		{
			cout<<"PASSED! "<<endl;
		}
		else
		{
		cout<<"FAILED! value :"<<n<<' '<<m<<" resault1: "<<fib1<<" resault2: "<<fib2<<endl;
			break;
		}
	}
	
	return 0;
}
