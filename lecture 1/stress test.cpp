#include <bits/stdc++.h>
#include <vector>
using namespace std;

unsigned long long int max(vector<int>& a);

unsigned long long int max_fast(vector<int>& a);

int main()
{
	/*vector<int> a;
	int size,num;
	
	cin>>size;
	
	for(int i=0;i<size;i++)
	{
		cin>>num;
		a.push_back(num);
	}
	
	cout<<max(a)<<endl;
	cout<<max_fast(a)<<endl;
	*/
	vector<int> a;
	//size;
	
	while(true)
	{
		//srand();
		
		int size = rand() % 4 + 2;
		
		cout<<"Test Size: "<<size<<endl;
		
		for(int i=0;i<size;i++)
		{	
			//srand(rand());
			int num = rand() % 10;
			a.push_back(num);
			cout<<a.at(i)<<' ';
		}
		cout<<endl;
		
		unsigned long long int res1 = max(a);
		unsigned long long int res2 = max_fast(a);
		
		if(res1 == res2)
		{
			cout<<"Pass"<<endl<<endl;
		}
		else
		{
			cout<<"Error "<<"res1: "<<res1<<"  res2: "<<res2<<endl;
			break;
		}
	}
	
	return 0;
}

unsigned long long int max(vector<int>& a)
{
	unsigned long long int resault = 0;
	for(int i=0;i<a.size();i++)
	{
		for(int j=i+1;j<a.size();j++)
		{
			if(static_cast<unsigned long long int>(a[i]) * a[j] > resault)
			{
				resault = static_cast<unsigned long long int>(a[i] * a[j]);
			}
		}
	}
	
	return resault;
}

unsigned long long int max_fast(vector<int>& a)
{
	int index1=a.size()+1,index2=a.size()+2;
	
	for(int i=0;i<a.size();i++)
	{
		if(a[i] > a[index1] || index1 == a.size()+1)
		{
			index1 = i;
		}
	}
	
	for(int j=0;j<a.size();j++)
	{
		if(j != index1 && (a[j] > a[index2] || index2 == a.size()+2 )
		{
			index2 = j;
		}
	}
	//cout<<index1<<' '<<index2<<endl;
	return static_cast<unsigned long long int>(a[index1]) * a[index2];
}
