#include <algorithm>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <vector>
#include <string>
#include <cmath>

using std::vector;
using std::string;
using std::pair;
using std::min;

struct Point
{
	int X;
	int Y;
};
void mergeX(vector<Point>& vec, int left, int ave, int right);
void mergeY(vector<Point>& vec, int left, int ave, int right);
void mergeSort(vector<Point>& vec, int left, int ave, int right);

void mergeSort(vector<Point>& vec, int left, int right, int mode)
{
	if(left >= right)
	{
		return;
	}
	
	int m = (left+right)/2;
	mergeSort(vec, left, m, mode);
	mergeSort(vec, m+1, right, mode);
	
	if(mode == 1)
	{
		mergeX(vec, left, m, right);
	}
	else
	{
		mergeY(vec, left, m, right);
	}
}

void mergeX(vector<Point>& vec, int left, int ave, int right)
{
	int i= left, j = ave+1, index = 0;
	vector<Point> b(vec.size());
	
	while(i<=ave && j<=right)
	{
		if(vec[i].X <= vec[j].X)
		{
			b[index++] = vec[i];
		}
		else
		{
			b[index++] = vec[j];
		}
	}
	
	while(i<=ave)
	{
		b[index++] = vec[i];
	}
	
	while(j<=right)
	{
		b[index++] = vec[j];
	}
	
	vec = b;
}

void mergeY(vector<Point>& vec, int left, int ave, int right)
{
	int i= left, j = ave+1, index = 0;
	vector<Point> b(vec.size());
	
	while(i<=ave && j<=right)
	{
		if(vec[i].Y <= vec[j].Y)
		{
			b[index++] = vec[i];
		}
		else
		{
			b[index++] = vec[j];
		}
	}
	
	while(i<=ave)
	{
		b[index++] = vec[i];
	}
	
	while(j<=right)
	{
		b[index++] = vec[j];
	}
	
	vec = b;
}

double minimal_distance(vector<Point> points) {
  //write your code here
  int left = 0, right = points.size() - 1;
  mergeSort(points, left, right, 1);
  
  //calc_min_distance(left, )
  return 0.;
}

double calc_min_distance(vector<Point> points, int left ,int right)
{
	if(left >= right)
	{
		return;
	}
	
	int m = (left+right)/2;
	calc_min_distance(points, left, m);
	calc_min_distance(points, m+1, right);
	
	int d1,d2,d3,d;
	
	for(int i=left;i<m;i++)
	{
		for(int i)
	}
}

int main() {
  size_t n;
  std::cin >> n;
  vector<int> x(n);
  vector<int> y(n);
  for (size_t i = 0; i < n; i++) {
    std::cin >> x[i] >> y[i];
  }
  std::cout << std::fixed;
  //std::cout << std::setprecision(9) << minimal_distance(x, y) << "\n";
}
