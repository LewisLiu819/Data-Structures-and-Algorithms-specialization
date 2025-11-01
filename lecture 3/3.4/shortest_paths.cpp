#include <iostream>
#include <limits>
#include <vector>
#include <queue>
#include <functional>

using std::vector;
using std::queue;
using std::pair;
using std::priority_queue;
using std::greater;

const long long INF = 0x3f3f3f3f3f3f3f3fLL;

void BFS(int s, const vector<vector<int>>& adj, vector<bool>& reachable)
{
	queue<int> vertices;
	vertices.push(s);
	reachable[s] = true;
	
	while(!vertices.empty())
	{
		int pres_vertex = vertices.front();
		vertices.pop();
		
		for(int i=0;i<adj[pres_vertex].size();i++)
		{
			if(reachable[adj[pres_vertex].at(i)] == false)
			{
				vertices.push(adj[pres_vertex].at(i));
				reachable[adj[pres_vertex].at(i)] = true;
			}
		}
	}
}

void find_negative_loop_(int loop_start,const vector<vector<int> > &adj,const vector<vector<int> > &cost, vector<long long> &distance, vector<bool>& shortest, vector<int>& prev){
	
	/*for(int k=0;k<adj.size();k++)
	{
		for(int i=0;i<adj.size();i++)
		{
			for(int j=0;j<adj[i].size();j++)
			{
				//std::cout<<distance[adj[i].at(j)]<<' '<<distance[i]<<"  "<<std::endl;
				if(distance[adj[i].at(j)] > distance[i] + cost[i].at(j))
				{
					distance[adj[i].at(j)] = distance[i] + static_cast<long long>(cost[i].at(j));
					shortest[adj[i].at(j)] = false;
					if(adj[i].at(j) == loop_start && k > 0)
					{
						return;
					}
				}
			}
		}
	}*/
	int prev_vertex = loop_start;
	
	for(int i=0;i<prev.size();i++)
	{
		prev_vertex = prev[prev_vertex];
	}
	for(int k=0;k<adj.size();k++)
	{
		for(int i=0;i<adj.size();i++)
		{
			for(int j=0;j<adj[i].size();j++)
			{
				//std::cout<<distance[adj[i].at(j)]<<' '<<distance[i]<<"  "<<std::endl;
				if(distance[adj[i].at(j)] > distance[i] + cost[i].at(j))
				{
					distance[adj[i].at(j)] = distance[i] + static_cast<long long>(cost[i].at(j));
					shortest[adj[i].at(j)] = false; 
					if(adj[i].at(j) == prev_vertex && k > 2)
					{
						return;
					}
				}
			}
		}
	}
}

void shortest_paths(vector<vector<int> > &adj, vector<vector<int> > &cost, int s, vector<long long> &distance, vector<bool> &reachable, vector<bool> &shortest) {
  //write your code here
  vector<int> prev(adj.size(), -1);
  BFS(s, adj, reachable);
  //queue<int> vertices;
  //priority_queue<int, vector<int>, greater<int>> vertices;
  //vertices.push(s);
  distance[s] = 0;
  
  for(int k=0;k<adj.size();k++)
  {
  	for(int vertex=0;vertex<adj.size();vertex++)
  	{
  	  //reachable[vertex] = 1;
  	  for(int edge=0;edge<adj[vertex].size();edge++)
  	  {
  	  	//reachable[adj[vertex].at(adge)] = 1;
  	  	if(distance[adj[vertex].at(edge)] > distance[vertex] + static_cast<long long>(cost[vertex].at(edge)))
  	  	{
  	  		prev[adj[vertex].at(edge)] = vertex;
  	  	    distance[adj[vertex].at(edge)] = distance[vertex] + static_cast<long long>(cost[vertex].at(edge));
		}
	  }
	}
	}
  
  /*for(int i=0;i<prev.size();i++)
  {
  	std::cout<<prev.at(i) + 1<<' ';
  }
  std::cout<<std::endl;*/
  
  for(int vertex=0;vertex<adj.size();vertex++)
  {
    for(int edge=0;edge<adj[vertex].size();edge++)
    {
    	//std::cout<<"a"<<std::endl;
    	//std::cout<<distance[adj[vertex].at(edge)]<<" "<<distance[vertex]<"  ";//<<cost[vertex].at(edge);//<<std::endl;
    	if(distance[adj[vertex].at(edge)] > distance[vertex] + static_cast<long long>(cost[vertex].at(edge)))
    	{
    		distance[adj[vertex].at(edge)] = distance[vertex] + static_cast<long long>(cost[vertex].at(edge));
    	    find_negative_loop_(adj[vertex].at(edge), adj, cost, distance, shortest, prev);
		}
	}
  }
  
  /*for(int i=0;i<distance.size();i++)
  {
  	if(distance[i] != std::numeric_limits<long long>::max())
  	{
  		reachable[i] = 1;
	}
  }*/
}

int main() {
  int n, m, s;
  std::cin >> n >> m;
  vector<vector<int> > adj(n, vector<int>());
  vector<vector<int> > cost(n, vector<int>());
  for (int i = 0; i < m; i++) {
    int x, y, w;
    std::cin >> x >> y >> w;
    adj[x - 1].push_back(y - 1);
    cost[x - 1].push_back(w);
  }
  std::cin >> s;
  s--;
  vector<long long> distance(n, INF);
  vector<bool> reachable(n, 0);
  vector<bool> shortest(n, 1);
  shortest_paths(adj, cost, s, distance, reachable, shortest);
  
  for (int i = 0; i < n; i++) {
    if (!reachable[i]) {
      std::cout << "*\n";
    } else if (!shortest[i]) {
      std::cout << "-\n";
    } else {
      std::cout << distance[i] << "\n";
    }
  }
}
