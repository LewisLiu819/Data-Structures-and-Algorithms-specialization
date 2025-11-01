#include <iostream>
#include <vector>
#include <queue>

#define INF 0x3f3f3f3f

using std::vector;
using std::queue;
using std::cin;
using std::cout;
using std::endl;

int find_augmenting_path(vector<vector<int>>& residual_graph)
{
	vector<bool> visited(residual_graph.size(), false);
	vector<int> parent(residual_graph.size(), -1);
	queue<int> vertices;
	int pres_vertex = 0;
	vertices.push(pres_vertex);
	visited[pres_vertex] = true;
	int source = 0;
	int sink = residual_graph.size()-1;
	
	
	while(!vertices.empty())
	{
		visited[pres_vertex] = true;
		pres_vertex = vertices.front();
		vertices.pop();
		for(int i=0;i<residual_graph[pres_vertex].size();i++)
		{
			if(visited[i] != true && residual_graph[pres_vertex].at(i) != 0)
			{
				vertices.push(i);
				visited[i] = true;
				parent[i] = pres_vertex;
			}
		}
	}
	
	if(!visited[sink])
	{
		return -1;
	}
	
	int min_capacity = INF;
	pres_vertex = sink;
	int prev = parent[pres_vertex];
	while(prev != -1)
	{
		min_capacity = std::min(min_capacity, residual_graph[prev][pres_vertex]);
		pres_vertex = prev;
		prev = parent[pres_vertex];
	}
	
	pres_vertex = sink;
	prev = parent[pres_vertex];
	while(prev != -1)
	{
		residual_graph[prev][pres_vertex] -= min_capacity;
		residual_graph[pres_vertex][prev] += min_capacity;
		pres_vertex = prev;
		prev = parent[pres_vertex];
	}
	
	return parent[sink];
}

vector<int> compute_max_flow(vector<vector<int>>& graph, int flight_num, int crew_num)
{
	vector<vector<int>>& residual_graph = graph;
	
	vector<int> result;
	
	for(int i=0;i<flight_num;i++)
	{
		int index = find_augmenting_path(residual_graph);
		if(index != -1)
		{
			index-=flight_num;
		}
		result.push_back(index);
	}
	
	return result;
} 

int main()
{
	int crew_num, flight_num;
	cin>>flight_num>>crew_num;
	
	int vertex_num = crew_num + flight_num + 2;
	vector<vector<int>> graph(vertex_num, vector<int>(vertex_num));
	
	int source = 0;
	int sink = vertex_num-1;
	for(int i=1;i<=flight_num;i++)
	{
		for(int j=flight_num+1;j<=flight_num+crew_num;j++)
		{
			int accept;
			cin>>accept;
			
			graph[i][j] = accept;
		}
	}
	
	for(int i=1;i<=flight_num;i++)
	{
		graph[source][i] = 1;
	}
	
	for(int i=flight_num+1;i<=flight_num+crew_num;i++)
	{
		graph[i][sink] = 1;
	}
	
	/*for(int i=0;i<graph.size();i++)
	{
		for(int j=0;j<graph[i].size();j++)
		{
			cout<<graph[i][j]<<' ';
		}
		cout<<endl;
	}*/
	
	vector<int> result = compute_max_flow(graph, flight_num, crew_num);
	
	for(int i=0;i<result.size();i++)
	{
		cout<<result[i]<<' ';
	}
	cout<<endl;
	
	return 0;
}
