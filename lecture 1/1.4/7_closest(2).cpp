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

int cmpX(vector<Point>& points, int i, int j)
{
	if(points[i].X <= points[j].X)
	{
		return points[i].X;
	}
	else
	{
		return points[j].X;
	}
}

int cmpY(vector<Points>& points, int i,int j)
{
	if(points[i].Y <= points[j].Y)
	{
		return points[i].Y;
	}
	else
	{
		return points[j].Y;
	}
}

double calc_distance(Point point_1, Point point_2)
{
	return sqrt(pow(abs(point_1.X - point_2.X),2) + pow(abs(point_1.Y - point_2.Y)),2);
}

double minimal_distance(vector<Point>& points, int left, int right) 
{
  if(left >= right)
  {
  	return 0;
  }
  else if(left = right-1)
  {
  	return calc_distance(points[left], points[right]);
  }
  
  int mid = (left+right)/2;
  
  sort() 
  return 0.;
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
  std::cout << std::setprecision(9) << minimal_distance(x, y) << "\n";
}
