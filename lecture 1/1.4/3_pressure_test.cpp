#include <algorithm>
#include <iostream>
#include <vector>
#include <windows.h>
#include <bits/stdc++.h>
#include <sys/time.h>  

using std::vector;

long long getCurrentTime() 
{    
    struct timeval tv;    
    gettimeofday(&tv, NULL);    //????sys/time.h????
    return tv.tv_sec * 1000 + tv.tv_usec / 1000;    
}


int get_majority_element(vector<int> &a, int left, int right) {
  
  int temp=1, max=0;
  sort(a.begin(),a.end());
  
  for(int i=0;i<a.size();i++)
  {
  	if(a[i] == a[i+1])
  	{
  		temp++;
		if(temp > max)
		{
			max = temp;
		}
	}
	else
	{
		temp = 0;
	}
  }
  
  if(max > a.size() / 2)
  {
  	return 1;
  }
  else
  {
  	return 0;
  }
}

int naive_majority_element(vector<int>& a, int left, int right)
{
	int temp=1, max=0;
	
	sort(a.begin(), a.end());
	int index = 0;
	vector<int> arr(a.size());// = {1};
	
	for(int i=0;i<a.size() && index < arr.size();i++)
	{
		if(a[i] == a[i+1])
		{
			arr.at(index++)++;
		}
	}
	
	/*for(int i=0;i<arr.size();i++)
	{
		std::cout<<arr[i]<<' ';
	}
	std::cout<<std::endl;*/
	
	for(int i=0;i<arr.size();i++)
	{
		if(arr[i] > max)
		{
			max = arr[i];
		}
	}
	
	if(max > a.size() / 2)
  {
  	return 1;
  }
  else
  {
  	return 0;
  }
}

int main() {
  	//DWORD time_start, time_end;
	
	while(true)
	{
	/*time_start = GetTickCount(); //从操作系统启动经过的毫秒数
 
	Sleep(1);
 
	time_end = GetTickCount();*/
	int n = rand() % (100 - 3 + 1) + 3;	srand(getCurrentTime());

	std::cout<<"n: "<<n<<std::endl;
  	//std::cin >> n;
  	vector<int> a(n);
  	for (size_t i = 0; i < a.size(); ++i) {
    	a[i] = rand() % (100 - 1 + 1) + 1;
    	//std::cin>>a[i];
  	}
  	//std::cout << (get_majority_element(a, 0, a.size()) != -1) << '\n';
  	//std::cout<<get_majority_element(a,0,a.size())<<'\n';
    if(get_majority_element(a,0,a.size()) == naive_majority_element(a,0,a.size()))
    {
    	std::cout<<"SUCCESS!"<<std::endl;
	}
	else
	{
		std::cout<<"FAIL!"<<std::endl;
		for(int i=0;i<a.size();i++)
		{
			std::cout<<a[i]<<' ';
		}
		std::cout<<std::endl;
		std::cout<<"fast: "<<get_majority_element(a,0,a.size())<<std::endl;
		std::cout<<"naive: "<<naive_majority_element(a,0,a.size())<<std::endl;
		break;
	}
	}
	
	return 0;
}
