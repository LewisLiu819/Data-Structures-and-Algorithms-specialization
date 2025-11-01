#include <iostream>
#include <vector>

using std::vector;

const size_t INF = 0x3f3f3f3f;

int negative_cycle(vector<vector<int> > &adj, vector<vector<int> > &cost) {
  //write your code here
  int result = 0;
  vector<int> dis(adj.size());
  
  for(int i=0;i<dis.size();i++)
  {
    dis[i] = INF;
  }
  dis[0] = 0;
  
  for(int k = 0;k<adj.size();k++)
  {
  	for(int i=0;i<adj.size();i++)
    {
      for(int j=0;j<adj[i].size();j++)
  	  {
  	    if(dis[adj[i].at(j)] > dis[i] + cost[i].at(j))
  		{
  		  dis[adj[i].at(j)] = dis[i] + cost[i].at(j);
		}
	  }
    }
  }
  
  for(int i=0;i<adj.size();i++)
  {
    for(int j=0;j<adj[i].size();j++)
  	{
  	  if(dis[adj[i].at(j)] > dis[i] + cost[i].at(j))
  	  {
  	    return 1;
	  }
    }
  }
  
  return 0;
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
  std::cout << negative_cycle(adj, cost);
}
