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
				//std::cout<<"case 1"<<std::endl;
				prev[root_2] = root_1;
			}
			else
			{
				//std::cout<<"case 2"<<std::endl;
				if(prev[root_1] == prev[root_2])
				{
					prev[root_2]--;
				}
				prev[root_1] = root_2;
			}
			/*std::cout<<"prev_array: ";
			for(int i=0;i<prev.size();i++)
			{
				std::cout<<prev[i]<<' ';
			}
			std::cout<<"\n\n";*/
		}
};

struct Point
{
	int x;
	int y;
	int sort_index;
};

/*struct Edge
{
	int start_x;
	int start_y;
	int end_x;
	int end_y;
	double cost;
	
	Edge(int start_x, int end_x, int start_y, int end_y) : start_x(start_x), start_y(start_y), end_x(end_x), end_y(end_y)
	{
		cost = sqrt(pow((start_x - end_x), 2) + pow((start_y - end_y), 2));
	};
};*/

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
  //vector<Edge> distances(node_num * node_num);
  vector<Edge> distances;
  /*for(int i=0;i<node_num;i++) // start node
  {
  	for(int j=0;j<node_num;j++) // end node
  	{
  		int index = i * node_num + j;
  		distances[index].cost = sqrt(pow((x[i] - x[j]), 2) + pow((y[i] - y[j]), 2));
  		distances[index].start_x = x[i];
  		distances[index].end_x = x[j];
  		distances[index].start_y = y[i];
  		distances[index].end_y = y[j];
	}
  }*/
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
  //vector<int> test = {1,2,3,4,5,6,7};
  sort(distances.begin(), distances.end(), comp);
  //sort(test.begin(), test.end(), comp);
  
  /*for(int i=0;i<distances.size();i++)
  {
  	std::cout<<distances[i].cost<<' ';
  }
  std::cout<<std::endl;*/
  
  //vector<int> disjoint(points.size(), -1);
  disjoint_set dis_set(node_num);
  for(int i=0;i<distances.size();i++)
  {
  	int root_1 = dis_set.find(distances[i].start.sort_index);
  	int root_2 = dis_set.find(distances[i].end.sort_index);
  	//std::cout<<"iteration: "<<i<<" root_1: "<<root_1<<" root_2: "<<root_2<<std::endl;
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
