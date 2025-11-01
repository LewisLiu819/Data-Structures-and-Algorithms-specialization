#include <algorithm>
#include <iostream>
#include <iomanip>
#include <cassert>
#include <vector>
#include <cmath>

using std::vector;
using std::pair;

class Disjoint_set
{
	private:
		vector<int> prev;
	public:
		Disjoint_set(int size)
		{
			prev.resize(size);
			for(int i=0;i<prev.size();i++)
			{
				prev[i] = -1;
			}
		}
		int find(int index)
		{
			if(prev[index] < 0)
			{
				return index;
			}
			else
			{
				prev[index] = find(prev[index]);
				return prev[index];
			}
		}
		void union_sets(int root_1, int root_2)
		{
			if(root_1 < root_2)
			{//root 1 deeper
				prev[root_2] = root_1;
			}
			else
			{
				if(prev[root_2] == prev[root_1])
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
		cost = sqrt(pow(start.x - end.x, 2) + pow(start.y - end.y, 2));
	}
};

bool comp(Edge edge_1, Edge edge_2)
{
	return edge_1.cost < edge_2.cost;
}

double clustering(vector<Point> points, int k) {
  //write your code here
  int node_num = points.size();
  int max_edge_num = node_num - k;
  
  vector<Edge> edges;
  for(int i=0;i<points.size();i++)
  {
  	for(int j=0;j<points.size();j++)
  	{
  		if(i == j)
  		{
  			continue;
		}
  		Edge temp_edge(points[i], points[j]);
  		edges.push_back(temp_edge);
	}
  }
  
  std::sort(edges.begin(), edges.end(), comp);
  
  Disjoint_set dis_set(node_num);
  
  int counter = 0;
  for(int i=0;i<edges.size();i++)
  {
  	int root_1 = dis_set.find(edges[i].start.sort_index);
  	int root_2 = dis_set.find(edges[i].end.sort_index);
  	if(root_1 != root_2)
  	{
  		dis_set.union_sets(root_1, root_2);
  		counter++;
	}
	
	if(counter == max_edge_num + 1)
	{
		return edges[i].cost;
	}
  }
  
  return -1.;
} 

int main() {
  size_t n;
  int k;
  std::cin >> n;
  vector<Point> points(n);
  for (size_t i = 0; i < n; i++) {
    std::cin >> points[i].x >> points[i].y;
    points[i].sort_index = i;
  }
  std::cin >> k;
  std::cout << std::fixed << std::showpoint << std::setprecision(10) << clustering(points, k) << std::endl;
}
