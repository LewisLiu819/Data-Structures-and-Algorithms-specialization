#include <bits/stdc++.h>
using namespace std;
int main()
{
	long long sum1 = 0;
	long long sum2 = 0;
	long long sum3 = 0;
	for(int i=0;i<50;i++)
	{
		for(int n=0;n<i;n++)
		{
			sum1+=pow(2,n);
			sum1+=3;
		}
	}
	
	for(int i=50;i<75;i++)
	{
		for(int n=0;n<i;n++)
		{
			sum2+=pow(2,n);
			sum2+=3;
		}
	}
	
	for(int i=75;i<100;i++)
	{
		for(int n=0;n<i;n++)
		{
			sum3+=pow(2,n);
			sum3+=3;
		}
	}
	
	cout<<scientific<<sum1<<endl;
	cout<<scientific<<sum2<<endl;
	cout<<scientific<<sum3<<endl;
	
	return 0;
}
