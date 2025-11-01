#include <iostream>
#include <vector>

using std::vector;
using std::pair;
vector<bool> visited;
int res = 0;
void number_of_components(vector<vector<int> > &adj, int current) {
  //write your code here
  visited[current] = true;
  
  //std::cout<<"current: "<<current;
  for(int i=0;i<adj[current].size();i++)
  {
  	//std::cout<<" i: "<<i;
  	if(!visited[adj[current].at(i)])
  	{
  	  number_of_components(adj, adj[current].at(i));
	}
  }
  //std::cout<<std::endl;
}

int main() {
  size_t n, m;
  std::cin >> n >> m;
  vector<vector<int> > adj(n + 1, vector<int>());
  visited.resize(n + 1);
  for (size_t i = 0; i < m; i++) {
    int x, y;
    std::cin >> x >> y;
    adj[x].push_back(y);
    adj[y].push_back(x);
  }
  
  for(int i=1;i<n+1;i++)
  {
    if(!visited[i])
    {
    	//std::cout<<i<<' ';
    	number_of_components(adj, i);
    	res++;
	}
  }
 std::cout << res;
}
