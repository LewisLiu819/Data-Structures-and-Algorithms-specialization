#include <iostream>
#include <vector>

using std::vector;

struct segment
{
	int start;
	int end;
};

void merge(vector<segment>& segments, int left, int ave, int right)
{
	vector<segment> b(right-left+1);
	int i=left, m=ave+1, index=0; 
	while(i<=ave && m<=right)
	{
		if(segments[i].start <= segments[m].start)
		{
			b[index++] = segments[i++];
		}
		else
		{
			b[index++] = segments[m++];
		}
	}
	
	while(i<=ave)
	{
		b[index++] = segments[i++];
	}
	while(m<=right)
	{
		b[index++] = segments[m++];
	}
	
	for(int i=left;i<=right;i++)
	{
		segments[i]=b[i-left];
	}
	
	//segments = b;
}

void mergeSort(vector<segment>& segments, int left, int right)
{ 
	if(left >= right)
	{
		return;
	}
	
	int m = (left+right)/2;
	mergeSort(segments, left, m);
	mergeSort(segments, m+1, right);
	
	merge(segments, left, m, right);
}


/*vector<int> fast_count_segments(vector<segment> segments, vector<int> points) {
  vector<int> cnt(points.size());
  //write your code here
  int left = 0, right = segments.size()-1;
  mergeSort(segments, left, right);
  //cout<<"sorted"<<endl;
  for(int i=0;i<points.size();i++)
  {
  	int j=0;
  	while(points[i] >= segments[j].start &&  j < segments.size())
  	{
  		if(points[i] <= segments[j].end)
  		{
  			cnt[i]++;
		}
		j++;
	}
  }
  return cnt;
}*/

int j;

int binary(vector<segment> segments, int point)
{
	if()
	if(point >= segments)
}

vector<int> fast_count_segments(vector<segment> segments, vector<int> points) {
  vector<int> cnt(points.size());
  //write your code here
  int left = 0, right = segments.size()-1;
  mergeSort(segments, left, right);
  
  for(int i=0;i<points.size();i++)
  {
  	 binary(segments, points);
  }
  
  return cnt;
}

vector<int> naive_count_segments(vector<int> starts, vector<int> ends, vector<int> points) {
  vector<int> cnt(points.size());
  for (size_t i = 0; i < points.size(); i++) {
    for (size_t j = 0; j < starts.size(); j++) {
      cnt[i] += starts[j] <= points[i] && points[i] <= ends[j];
    }
  }
  return cnt;
}

int main() {
  int n, m;
  std::cin >> n >> m;
  //vector<int> starts(n), ends(n);
  vector<segment> segments(n);
  for (size_t i = 0; i < segments.size(); i++) {
    std::cin >> segments[i].start >> segments[i].end;
  }
  vector<int> points(m);
  for (size_t i = 0; i < points.size(); i++) {
    std::cin >> points[i];
  }
  //use fast_count_segments
  //vector<int> cnt = naive_count_segments(starts, ends, points);
  vector<int> cnt = fast_count_segments(segments, points);
  for (size_t i = 0; i < cnt.size(); i++) 
  {
    std::cout << cnt[i] << ' ';
  }
}
