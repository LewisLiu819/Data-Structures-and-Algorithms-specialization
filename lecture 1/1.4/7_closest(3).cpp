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
//using namespace std;

struct Point
{
	int X;
	int Y;
};

double calc_distance(Point point_1, Point point_2);
double minimal_distance(vector<Point>& points, int left, int right);
void merge(vector<Point>& points, int left, int mid, int right); 
void mergeSort(vector<Point>& points, int left, int right);
void mergeX(vector<Point>& points, int left, int ave, int right);

int main() {
  size_t n;
  std::cin >> n;
  vector<Point> points(n);
  for (size_t i = 0; i < n; i++) {
    std::cin >> points[i].X >> points[i].Y;
  }
  
  mergeSort(points, 0, points.size()-1);
  std::cout << std::fixed;
  std::cout << std::setprecision(9) << minimal_distance(points, 0, points.size()-1) << "\n";
}

void mergeX(vector<Point>& points, int left, int ave, int right)
{
	//vector<Point> b(right-left+1);
	Point* b = new Point [right-left+1];
	int i=left, m=ave+1, index=0; 
	while(i<=ave && m<=right)
	{
		//std::cout<<"a";
		if(points[i].X <= points[m].X)
		{
			b[index++] = points[i++];
		}
		else
		{
			b[index++] = points[m++];
		}
	}
	
	while(i<=ave)
	{
		b[index++] = points[i++];
	}
	while(m<=right)
	{
		b[index++] = points[m++];
	}
	
	for(int i=left;i<=right;i++)
	{
		points[i]=b[i-left];
	}
	
	delete [] b;
	//points = b;
}

void merge(vector<Point>& points, int left, int mid, int right)
{
	int i = left, j = mid+1, index = 0;
	//vector<Point> b();
	Point* b = new Point [right-left+1];
	//int b [right-left] = new int;
	
	while(i<=mid && j<=right)
	{
		if(points[i].Y <= points[j].Y)
		{
			b[index++] = points[i++];
		}
		else
		{
			b[index++] = points[j++];
		}
	}
	
	while(i<=mid)
	{
		b[index++] = points[i++];
	}
	
	while(j<=right)
	{
		b[index++] = points[j++];
	}
	
	for(int i=left;i<=right;i++)
	{
		points[i]=b[i-left];
	}
	
	delete [] b;
}

void mergeSort(vector<Point>& points, int left, int right)
{
	if(left >= right)
	{
		return;
	}
	
	int m = (left+right)/2;
	mergeSort(points, left, m);
	mergeSort(points, m+1, right);
	
	mergeX(points, left, m, right);
}

double calc_distance(Point point_1, Point point_2)
{
	//return sqrt(pow(abs(point_1.X - point_2.X),2) + pow(abs(point_1.Y - point_2.Y),2));
	return sqrt((point_1.X - point_2.X) * (point_1.X - point_2.X) + (point_1.Y - point_2.Y) * (point_1.Y - point_2.Y));
}

double minimal_distance(vector<Point>& points, int left, int right) 
{
	
	//std::cout<<"a"<<std::endl;
	//std::cout<<left<<' '<<right<<std::endl;
	if(left == right)
	{
  		return 9876;
  	}
	else if(left == right - 1)
	{
  		return calc_distance(points[left], points[right]);
    }
  
	int mid = (left+right)/2;
	double d;
	d = min(minimal_distance(points, left, mid), minimal_distance(points, mid+1, right));
	vector<Point> temp;
	for(int i=left;i<=right;i++)
	{
		if(fabs(points[mid].X - points[i].X) <= d)
		{
			temp.push_back(points[i]);
		}
	}
	
	merge(temp, left, mid, right);
	
	for(int i=0;i<temp.size();i++)
	{
		for(int j=i+1;temp[j].Y - temp[i].Y && j<temp.size();j++)
		{
			d = min(calc_distance(temp[i], temp[j]),d);
		}
	}
	return d;
}



