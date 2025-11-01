#include <algorithm>
#include <iostream>
#include <vector>
#if defined(__unix__) || defined(__APPLE__)
#include <sys/resource.h>
#endif

class Node;

class Node {
public:
    int key;
    int height;
    Node *parent;
    int parent_index;
    std::vector<Node *> children;

    Node() {
      this->parent = NULL;
    }

    void setParent(Node *theParent) {
      parent = theParent;
      parent->children.push_back(this);
    }
    
};

bool compare (Node a, Node b)
{
  	return b.parent_index > a.parent_index;
}
	
int main_with_large_stack_space() {
  std::ios_base::sync_with_stdio(0);
  int n;
  std::cin >> n;

  std::vector<Node> nodes;
  int rootIndex;
  nodes.resize(n);
  for (int i = 0; i < n; i++) {
    int parent_index;
    std::cin >> parent_index;
	nodes[i].parent_index = parent_index;
    if(parent_index == -1)
    {
    	rootIndex = i;
    	nodes[i].key = i;
    	nodes[i].height = 1;
	}
    else if (parent_index >= 0)
    {
    	nodes[i].setParent(&nodes[parent_index]);
	}
    
    nodes[i].key = i;
  }
	
	int maxHeight = 0;
	for(int i = 0; i < n; i++)
	{
		if(i == rootIndex)
		{
			continue;
		}
		nodes[i].height = nodes[i].parent->height + 1;
		if(nodes[i].height > maxHeight)
		{
			maxHeight = nodes[i].height;
		}
		std::cout<<"i: "<<i<<"maxHeight: "<<maxHeight<<std::endl;
	}
  // Replace this code with a faster implementation
  /*int maxHeight = 0;
  for (int leaf_index = 0; leaf_index < n; leaf_index++) {
    int height = 0;
    for (Node *v = &nodes[leaf_index]; v != NULL; v = v->parent)
      height++;
    maxHeight = std::max(maxHeight, height);
	sort(nodes.begin(), nodes.end(), compare);
	
	for(int i=0;i<n;i++)
	{
		std::cout<<nodes[i].parent_index<<' ';
		//std::cout<<nodes[i].key<<"  ";
	}
  }*/
    
  std::cout << maxHeight << std::endl;
  return 0;
}

int main (int argc, char **argv)
{
#if defined(__unix__) || defined(__APPLE__)
  // Allow larger stack space
  const rlim_t kStackSize = 16 * 1024 * 1024;   // min stack size = 16 MB
  struct rlimit rl;
  int result;

  result = getrlimit(RLIMIT_STACK, &rl);
  if (result == 0)
  {
      if (rl.rlim_cur < kStackSize)
      {
          rl.rlim_cur = kStackSize;
          result = setrlimit(RLIMIT_STACK, &rl);
          if (result != 0)
          {
              std::cerr << "setrlimit returned result = " << result << std::endl;
          }
      }
  }

#endif
  return main_with_large_stack_space();
}
