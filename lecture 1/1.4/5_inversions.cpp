#include <iostream>
#include <vector>
#include <algorithm>
using std::vector;

int merge(vector<int>& a, vector<int>& b, size_t left, size_t ave, size_t right)
{
	int num = 0;
	int index = 0, m = ave;
	b=a;
	bool status=true;
	
	while(status)
	{
		status = false;
		for(int i=m+1;i<=right;i++)
		{
				std::cout<<"i: "<<i<<' '<<"m: "<<m<<std::endl;
				std::cout<<"b[i]: "<<b[i]<<' '<<"b[m]: "<<b[m]<<std::endl;
			if(b[i] < b[m])
			{
				num++;
				std::cout<<"swap!"<<std::endl;
				std::swap(b[i],b[m]);
				if(m != 0)
				{
					m--;
				}
		    	status = true;	
			}
	 	}
	}
	
	for(int i=left;i<=right;i++)
	{
		a[i] = b[i-left];
	}
	
	return num;
}

long long get_number_of_inversions(vector<int> &a, vector<int> &b, size_t left, size_t right) {
  long long number_of_inversions = 0;
  if (right <= left) 
  {
  	return number_of_inversions;
  }
  size_t ave = (right + left) / 2.0;
  std::cout<<"left: "<<left<<"ave: "<<ave<<"right: "<<right<<std::endl;
  number_of_inversions += get_number_of_inversions(a, b, left, ave);
  std::cout<<"left: "<<left<<"ave: "<<ave<<"right: "<<right<<std::endl;
  number_of_inversions += get_number_of_inversions(a, b, ave+1, right);
  //write your code here
  std::cout<<"left: "<<left<<"ave: "<<ave<<"right: "<<right<<std::endl;
  number_of_inversions += merge(a,b,left,ave,right);
  std::cout<<"exit"<<std::endl;
  return number_of_inversions;
}

int main() {
  int n;
  std::cin >> n;
  vector<int> a(n);
  for (size_t i = 0; i < a.size(); i++) {
    std::cin >> a[i];
  }
  vector<int> b(a.size());
  std::cout << get_number_of_inversions(a, b, 0, a.size()-1) << '\n';
 
 for(int i=0;i<a.size();i++)
 {
 	std::cout<<a[i]<<' ';
 }
}
