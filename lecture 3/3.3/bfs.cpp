#include <iostream>
#include <vector>
#include <queue>

using std::vector;
using std::queue;

int INF = 0x3f3f3f3f;

int distance(vector<vector<int> > &adj, int s, int t) {
  //write your code here
  vector<int> values(adj.size());
  
  for(int i=0;i<values.size();i++)
  {
  	values[i] = INF;
  }
  queue<int> temp_queue;
  
  temp_queue.push(s);
  values[s] = 0;
  
  while(!temp_queue.empty())
  {
  	int pres_vertex = temp_queue.front();
  	temp_queue.pop();
  	
  	for(int i=0;i<adj[pres_vertex].size();i++)
  	{
  		if(values[adj[pres_vertex].at(i)] == INF)
  		{
  			values[adj[pres_vertex].at(i)] = values[pres_vertex] + 1;
  			if(adj[pres_vertex].at(i) == t)
  			{
  				return values[adj[pres_vertex].at(i)];
			}
  			temp_queue.push(adj[pres_vertex].at(i));
		}
	}
  }
  return -1;
}

int main() {
  int n, m;
  std::cin >> n >> m;
  vector<vector<int> > adj(n, vector<int>());
  for (int i = 0; i < m; i++) {
    int x, y;
    std::cin >> x >> y;
    adj[x - 1].push_back(y - 1);
    adj[y - 1].push_back(x - 1);
  }
  int s, t;
  std::cin >> s >> t;
  s--, t--;
  std::cout << distance(adj, s, t);
}
