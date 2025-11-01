#include <iostream>
#include <vector>
#include <unordered_map>
#include <queue>
#include <functional>

using std::vector;
using std::cin;
using std::cout;
using std::unordered_map;
using std::priority_queue;
using std::queue;
using std::endl;

const int INF = 0x3f3f3f3f;

int find_augmenting_path(vector< vector<int>>& graph, vector< vector<int>>& residual_graph)
{
	int source = 0;
	int sink = graph.size()-1;
	//vector<int> distances(graph.size(), INF);
	vector<int> visited(graph.size(), false);
	vector<int> parent(graph.size(),-1);
	queue<int> vertices;
	int pres_vertex = 0;
	//distances[pres_vertex] = 0;
	visited[pres_vertex] = true;
	vertices.push(pres_vertex);
	
	while(!vertices.empty())
	{
		pres_vertex = vertices.front();
		//cout<<"pres_vertex: "<<pres_vertex<<endl;
		vertices.pop();
		
		for(int j=0;j<residual_graph[pres_vertex].size();j++)
		{
			if(residual_graph[pres_vertex].at(j) != 0 && !visited[j])
			{
				vertices.push(j);
				visited[j] = true;
				parent[j] = pres_vertex;
			}
		}
	}
	
	/*for(int i=0;i<visited.size();i++)
	{
		cout<<visited[i]<<' ';
	}
	cout<<endl;
	
	for(int i=0;i<parent.size();i++)
	{
		cout<<parent[i]<<' ';
	}
	cout<<endl;*/
	
	if(!visited[sink])
	{
		return -1;
	}
	
	pres_vertex = graph.size()-1;
	int min_capacity = INF;
	int prev = parent[pres_vertex];
	while(prev != -1)
	{
		min_capacity = std::min(min_capacity, residual_graph[prev].at(pres_vertex));
		pres_vertex = prev;
		prev = parent[pres_vertex];
	}
	
	pres_vertex = graph.size()-1;
	prev = parent[pres_vertex];
	while(prev != -1)
	{
		residual_graph[prev][pres_vertex] -= min_capacity;
		residual_graph[pres_vertex][prev] += min_capacity;
		pres_vertex = prev;
		prev = parent[pres_vertex];
	}
	
	return parent[graph.size()-1];
}

vector<int> compute_max_flow(vector<vector<int>>& graph, int flight_num, int crew_num)
{
	vector<vector<int>>& residual_graph = graph;
	
	vector<int> result;
	
	for(int i=0;i<flight_num;i++)
	{
		int index = find_augmenting_path(graph, residual_graph);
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
	
	for(int i=0;i<graph.size();i++)
	{
		for(int j=0;j<graph[i].size();j++)
		{
			cout<<graph[i][j]<<' ';
		}
		cout<<endl;
	}
	
	vector<int> result = compute_max_flow(graph, flight_num, crew_num);
	
	for(int i=0;i<result.size();i++)
	{
		cout<<result[i]<<' ';
	}
	cout<<endl;
	
	return 0;
}
