#include <bits/stdc++.h>
#include <vector>
using namesapce std;

vector<int> points(vector<int> start, vector<int> end)
{
	int min,max;
	for(int i=0;i<start.size();i++)
	{
		if(min > start[i])
		{
			min = start[i];
		}
		if(max < end[i])
		{
			max = end[i];
		}
	}
	
	int maxLines;
	
	while(!start.empty())
	{
		for(int j = min; j < max; j++)
		{	
			int n;
			for(int i = 0;i < start.size(); i++)
			{
				if(start.at(i) <= j && j <= end.at(i))
				{
					n++;
				}
			}
			if(n > maxLines)
			{
				maxLines = n;
			}
		}
	}
	
	
}

int main()
{
	
}
