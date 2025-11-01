#include <algorithm>
#include <iostream>
#include <iomanip>
#include <vector>
#include <cmath>
#include <queue>
#include <functional>
#include <bits/stdc++.h>

const int INF = 0x3f3f3f3f;

using std::vector;
using std::sort;

class disjoint_set{
	private:
		vector<int> prev;
	public:
		disjoint_set(int size)
		{
			prev.resize(size);
			for(int i=0;i<size;i++)
			{
				prev[i] = -1;
			}
		}
		int find(int num)
		{
			if(prev[num] < 0)
			{
				return num;
			}
			else
			{
				return prev[num] = find(prev[num]);
			}
		}
		void union_sets(int root_1, int root_2)
		{
			if(prev[root_1] < prev[root_2])
			{
				prev[root_2] = root_1;
			}
			else
			{
				if(prev[root_1] == prev[root_2])
				{
					prev[root_2]--;
				}
				prev[root_1] = root_2;
			}
		}
};

struct Point
{
	int x;
	int y;
	int sort_index;
};
struct Edge
{
	Point start;
	Point end;
	double cost;
	
	Edge(Point start, Point end) : start(start), end(end)
	{
		cost = sqrt(pow((start.x - end.x), 2) + pow((start.y - end.y), 2));
	};
};

bool comp(Edge e_1, Edge e_2)
{
	return e_1.cost < e_2.cost;
}

double minimum_distance(vector<Point> points) {
  double result = 0.;
  int node_num = points.size();
  vector<Edge> distances;
  for(int i=0;i<node_num;i++)
  {
  	for(int j=0;j<node_num;j++)
  	{
  		if(i == j)
  		{
	  		continue;
		}
		Edge temp(points[i], points[j]);
  		distances.push_back(temp);
	}
  }
  sort(distances.begin(), distances.end(), comp);
  disjoint_set dis_set(node_num);
  for(int i=0;i<distances.size();i++)
  {
  	int root_1 = dis_set.find(distances[i].start.sort_index);
  	int root_2 = dis_set.find(distances[i].end.sort_index);
  	if(root_1 != root_2)
  	{
  		dis_set.union_sets(root_1, root_2);
  		result += distances[i].cost;
	}
  }
  return result;
} 

int main() {
  size_t n;
  std::cin >> n;
  vector<Point> points(n);
  for (size_t i = 0; i < n; i++) {
    std::cin >> points[i].x >> points[i].y;
    points[i].sort_index = i;
  }
  std::cout << std::fixed << std::showpoint << std::setprecision(7) << minimum_distance(points) << std::endl;
}
