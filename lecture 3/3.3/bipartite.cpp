#include <iostream>
#include <vector>
#include <queue>

using std::vector;
using std::queue;
vector<int> colors;
int bipartite(vector<vector<int> > &adj, int start) {
  
  queue<int> temp_queue;
  temp_queue.push(start);
  colors[start] = 1;
  
  while(!temp_queue.empty())
  {
  	int pres_vertex = temp_queue.front();
  	//std::cout<<"pres_vertex: "<<pres_vertex<<std::endl;
	temp_queue.pop();
  	
  	for(int i=0;i<adj[pres_vertex].size();i++)
  	{
  		if(colors[adj[pres_vertex].at(i)] == -1)
		{
			temp_queue.push(adj[pres_vertex].at(i));
			switch(colors[pres_vertex])
			{
				case 0:
				{
					colors[adj[pres_vertex].at(i)] = 1;
					break;
				}
				case 1:
				{
					colors[adj[pres_vertex].at(i)] = 0;
					break;
				}
			};
		}
		else
		{
			if(colors[pres_vertex] == colors[adj[pres_vertex].at(i)])
			{
				return 0;
			}
		}
	}
  }
  
  /*for(int i=0;i<colors.size();i++)
  {
  	if(colors[i] == -1)
  	{
  		return 0;
	}
  }*/
  return 1;
}

int muti(vector< vector<int> >& adj)
{
	int return_val = 1;
	for(int i=0;i<adj.size();i++)
	{
		if(colors[i] == -1)
		{
			return_val = bipartite(adj, i);
		}
		if(return_val == 0)
		{
			return return_val;
		}
	}
	return return_val;
}

int main() {
  int n, m;
  std::cin >> n >> m;
  colors.resize(n);
  for(int i=0;i<colors.size();i++)
  {
  	colors[i] = -1;
  }
  vector<vector<int> > adj(n, vector<int>());
  for (int i = 0; i < m; i++) {
    int x, y;
    std::cin >> x >> y;
    adj[x - 1].push_back(y - 1);
    adj[y - 1].push_back(x - 1);
  }
  
  std::cout << muti(adj);
  
  return 0;
}
