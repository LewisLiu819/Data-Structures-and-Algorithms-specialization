#include <iostream>
#include <vector>

using std::vector;
using std::pair;
vector<bool> visited;
//vector<int> post_num;
vector<int> visit_order;
int counter = 0;
//int counter = 1;

void post_visit(int cur)
{
	visit_order.push_back(cur);
	//post_num[cur] = counter;
	//counter++;
}

void depth_first_search(vector<vector<int>>& adj, int cur)
{
	visited[cur] = true;
	
	for(int i=0;i<adj[cur].size();i++)
	{
		if(!visited[adj[cur].at(i)])
		{
			depth_first_search(adj, adj[cur].at(i));
		}
	}
	
	post_visit(cur);
}

void explore(vector<vector<int>>& adj, int cur, vector<int>& result)
{
	result.push_back(cur);
	visited[cur] = true;
	
	for(int i=0;i<adj[cur].size();i++)
	{
		if(!visited[adj[cur].at(i)])
		{
			explore(adj, adj[cur].at(i), result);
		}
	}
	
}

int acyclic(vector<vector<int> > &adj) {
  //write your code here
  
  for(int i=0;i<visited.size();i++)
  {
  	visited[i] = false;
  }
  
  for(int i=visit_order.size() - 1;i>=0;i--)
  {
  	if(!visited[visit_order.at(i)])
  	{
  	  vector<int> result;
	  explore(adj, visit_order.at(i), result);
  	  
  	  if(!result.empty())
  	  {
  	    counter++;
	  }
	}
  }
  
  return counter;
}

int main() {
  size_t n, m;
  std::cin >> n >> m;
  visited.resize(n);
  //post_num.resize(n);
  vector<vector<int> > adj(n, vector<int>());
  vector<vector<int> > adj_reverse(n, vector<int>());
  for (size_t i = 0; i < m; i++) {
    int x, y;
    std::cin >> x >> y;
    adj[x - 1].push_back(y - 1);
    adj_reverse[y - 1].push_back(x - 1);
  }
  
  /*for(int i=0;i<adj_reverse.size();i++)
  {
  	std::cout<<"vertex "<<static_cast<char>('A' + i )<<": ";
  	for(int j=0;j<adj_reverse[i].size();j++)
  	{
  	  std::cout<<static_cast<char>('A' + adj_reverse[i].at(j) )<<" ";
	}
	std::cout<<std::endl;
  }*/
  
  //depth_first_search(adj, 4);
  for(int i=0;i<n;i++)
  {
  	if(!visited[i])
  	{
	  	depth_first_search(adj, i);
	}
  }
  
  /*for(int i=0;i<post_num.size();i++)
  {
  	std::cout<<static_cast<char>('A'+i)<<":  "<<post_num[i]<<' ';
  }*/
  
  /*for(int i=0;i<visit_order.size();i++)
  {
  	std::cout<<static_cast<char>('A' + visit_order.at(i))<<' ';
  }
  std::cout<<std::endl;*/
  
  std::cout << acyclic(adj_reverse);
  
  return 0;
}
