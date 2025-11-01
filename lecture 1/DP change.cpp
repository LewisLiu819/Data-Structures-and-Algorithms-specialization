#include <bits/stdc++.h>
#include <vector>
using std::vector;

int DPchange(int money, vector<int> coins);

int main()
{
	int money = 40;
	vector<int> coins(4);
	coins = {5,10,20,25};
	
	std::cout<<DPchange(money, coins)<<std::endl;
	
	return 0;
}

int DPchange(int money, vector<int> coins)
{
	vector<int> minCoins(money+1);
	minCoins[0] = 0;
	int NumCoins;
	for(int i=1;i<=money;i++)
	{
		minCoins.at(i) = 99;
		//for(int m=0;m<coins.size();m++)
		for(int m=coins.size()-1;m>=0;m--)
		{
			if(i >= coins.at(m))
			{
				//NumCoins = minCoins.at(i-coins.at(m)) + 1;
				//if(minCoins.at(i) > NumCoins)
				if(minCoins.at(i) > minCoins.at(i-coins.at(m)) + 1)
				{
					//minCoins.at(i) = NumCoins;
					minCoins.at(i) = minCoins.at(i-coins.at(m)) + 1;
				}
			}
		}
	}
	
	return minCoins[money];
}
