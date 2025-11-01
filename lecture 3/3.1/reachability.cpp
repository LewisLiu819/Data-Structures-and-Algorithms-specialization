#include <iostream>
#include <vector>

using std::vector;
using std::pair;

vector<bool> status;
int last = 0;
int reach(vector<vector<int> > &adj, int x, int y) {
  //write your code here
  int return_val = 0;
  
  status[x] = true;
  //std::cout<<x<<" -> ";
  if(x == y)
  	{
  	  //std::cout<<"return 1"<<std::endl;
  	  return 1;
  	}
  for(int i=0;i<adj[x].size();i++)
  {
    if(status[adj[x].at(i)] == false)
    {
  	    return_val = reach(adj, adj[x].at(i), y);
  	    if(return_val == 1)
  	    {
  	    	return 1;
		  }
	}
  }
  return 0;
}

int main() {
  size_t n, m;
  std::cin >> n >> m;
  vector<vector<int> > adj(n + 1, vector<int>());
  status.resize(n + 1);
  for (size_t i = 0; i < m; i++) {
    int x, y;
    std::cin >> x >> y;
    adj[x].push_back(y );
    adj[y].push_back(x );
  }
  int x, y;
  std::cin >> x >> y;
  /*for(int i=0;i<n + 1;i++)
  {
  	std::cout<<"Vertex "<<i<<" ";
  	for(int j=0;j<adj[i].size();j++)
  	{
  		std::cout<<adj[i].at(j)<<" ";
	}
	std::cout<<std::endl;
  }*/
  //int return_val = 0;
  std::cout<<reach(adj, x, y);
  
  /*for(int i=x;i<n;i++)
  {
  	if(!status[i] && return_val == 0)
  	{
  		std::cout<<"new graph @ "<<i<<std::endl;
  		return_val = reach(adj, i, y - 1);
	}
  }*/
  //std::cout << return_val;//(found ? 1 : 0) << std::endl;
  //std::cout << 
}
