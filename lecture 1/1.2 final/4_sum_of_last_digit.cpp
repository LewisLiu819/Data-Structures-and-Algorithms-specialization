#include <bits/stdc++.h>
using namespace std;

int last_digit(unsigned long long int n)
{
	if(n <= 1)
	{
		return n;
	}
	
	int digits[60];
	int prev = 0;
	int pres = 1;
	int sum = 0;
	int sum_of_digits;
	
	for(int i=0;i<60;i++)
	{
		digits[i] = prev;
		sum_of_digits += digits[i];
		int temp = prev;
		prev = pres;
		pres = temp + pres;
		pres = pres % 10;
		//cout<<digits[i]<<' ';
	}
	
	for(int i=0;i<=n % 60;i++)
	{
		sum += digits[i];
		if(sum >= 10)
		{
			sum = sum % 10;
		}
	}
	
	return sum;
}

int main()
{
	unsigned long long int n, last_dig;
	
	cin>>n;
	last_dig = last_digit(n);
	cout<<last_dig;
	return 0;
}
