#include <bits/stdc++.h>
#include <vector>
using namespace std;

long long int max(vector<int>& a);

long long int max_fast(vector<int>& a);

int main()
{
	vector<int> a;
	int size,num;
	
	cin>>size;
	
	for(int i=0;i<size;i++)
	{
		cin>>num;
		a.push_back(num);
	}
	
	//cout<<max(a)<<endl;
	cout<<max_fast(a)<<endl;
	
	return 0;
}

long long int max(vector<int>& a)
{
	long long int resault = 0;
	for(int i=0;i<a.size();i++)
	{
		for(int j=i+1;j<a.size();j++)
		{
			if(static_cast<long long int>(a[i]) * a[j] > resault)
			{
				resault = static_cast<long long int>(a[i] * a[j]);
			}
		}
	}
	
	return resault;
}

long long int max_fast(vector<int>& a)
{
	int index1=-1,index2=-1;
	
	for(int i=0;i<a.size();i++)
	{
		if(a[i] > a[index1] || index1 == -1)
		{
			index1 = i;
		}
	}
	
	for(int j=0;j<a.size();j++)
	{
		if(j != index1 && (a[j] > a[index2] || index2 == -1))
		{
			index2 = j;
		}
	}
	
	return static_cast<long long int>(a[index1]) * a[index2];
}
