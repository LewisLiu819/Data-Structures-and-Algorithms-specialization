#include <bits/stdc++.h>
using namespace std;

int square_fib_sum(int n)
{
	if( n <= 1)
	{
		return n;
	}
	
	unsigned long long int prev = 0;
	unsigned long long int pres = 1;
	int sum = 0;
	
	for(int i=2;i<=n;i++)
	{
		unsigned long long int temp = prev;
		prev = pres;
		pres = pres + temp;
		pres = pres % 10;
	}
	
	//cout<<pres+prev<<' '<<pres<<endl;
	
	return (( pres + prev ) % 10) * (pres % 10) % 10;
}

int main()
{
	int n;
	cin>>n;;
	
	cout<<square_fib_sum(n);
	
	return 0;
}
