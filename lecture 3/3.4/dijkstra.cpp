#include <iostream>
#include <vector>
#include <queue>
#include <functional>

const int INF = 0x3f3f3f3f;

using std::vector;
using std::queue;
using std::pair;
using std::priority_queue;
using std::greater;

long long distance(vector<vector<int> > &adj, vector<vector<int> > &cost, int s, int t) {
  long long result;
  vector<int> dis(adj.size());
  priority_queue<int, vector<int>, greater<int>> vertices;
  
  for(int i=0;i<dis.size();i++)
  {
  	dis[i] = INF;
  } 
  dis[s] = 0;
  vertices.push(s);
  
  while(!vertices.empty())
  {
  	int pres_vertex = vertices.top();
  	vertices.pop();
  	/*if(pres_vertex == t)
  	{
  	  return dis[pres_vertex];
	}*/
	for(int i=0;i<adj[pres_vertex].size();i++)
  	{
  	  if(dis[adj[pres_vertex].at(i)] > (dis[pres_vertex] + cost[pres_vertex].at(i)))
  	  {
  	  	dis[adj[pres_vertex].at(i)] = dis[pres_vertex] + cost[pres_vertex].at(i);
  	    vertices.push(adj[pres_vertex].at(i));
	  }
	}
	
  }
  
  if(t < adj.size() && dis[t] != INF)
  {
  	return dis[t];
  }
  return -1;
}

int main() {
  int n, m;
  std::cin >> n >> m;
  vector<vector<int> > adj(n, vector<int>());
  vector<vector<int> > cost(n, vector<int>());
  
  for (int i = 0; i < m; i++) {
    int x, y, w;
    std::cin >> x >> y >> w;
    adj[x - 1].push_back(y - 1);
    cost[x - 1].push_back(w);
  }
  int s, t;
  std::cin >> s >> t;
  s--, t--;
  std::cout << distance(adj, cost, s, t);
}
