#include <bits/stdc++.h>
using namespace std;

int last_digit(int m, int n)
{
	if(n<= 1)
	{
		return n;
	}
	
	int prev = 0;
	int pres = 1;
	int sum = 0;
	
	for(int i=0;i<=n;i++)
	{
		int temp = prev;
		prev = pres;
		pres = temp + pres;
		//cout<<sum<<' ';
		if(pres > 10)
		{
			pres = pres - 10;
		}
		if(i >= m)
		{
			sum += pres;
			if(sum > 10)
			{
				sum = sum - 10;
			}
		}
	}
	//cout<<endl;
	
	return sum;
}

int main()
{
	int n, m, last_dig;
	
	cin>>m>>n;
	last_dig = last_digit(m,n);
	cout<<last_dig<<endl;
	 
	return 0;
}
