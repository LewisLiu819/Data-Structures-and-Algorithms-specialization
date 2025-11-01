#include <algorithm>
#include <iostream>
#include <climits>
#include <vector>

using std::vector;

struct Segment {
  int start, end;
};

vector<int> optimal_points(vector<Segment> &segments) {
  vector<int> points;
  points.clear();
  int min = 0,max = 0;
  //write your code here
  for (size_t i = 0; i < segments.size(); ++i) {
    if(segments[i].start < min)
    {
    	min = segments[i].start;
	}
	if(segments[i].end > max)
	{
		max = segments[i].end;
	}
  }
  
  	while(!segments.empty())
  	{
	int maxIndex = 0, maxValue = 0;
  	for(int i=min;i<=max;i++)
	  {
	  	int num = 0;
	  	for(int j=0;j<segments.size();j++)
	  	{
	  		if(segments[j].start <= i && i <= segments[j].end)
	  		{
	  			num++;
			}
		}
		if(num > maxValue)
		{
			maxValue = num;
			maxIndex = i;
		}
	  }
	  
	for(int m=0;m<segments.size();m++)
	{
		if(segments[m].start <= maxIndex && maxIndex <= segments[m].end)
		{
			segments.erase(segments.begin()+m);
			m--;
		}
	}
		points.push_back(maxIndex);
  	}
  	
  return points;
}

int main() {
  int n;
  std::cin >> n;
  vector<Segment> segments(n);
  for (size_t i = 0; i < segments.size(); ++i) {
    std::cin >> segments[i].start >> segments[i].end;
  }
  vector<int> points = optimal_points(segments);
  std::cout << points.size() << "\n";
  for (size_t i = 0; i < points.size(); ++i) {
    std::cout << points[i] << " ";
  }
}
