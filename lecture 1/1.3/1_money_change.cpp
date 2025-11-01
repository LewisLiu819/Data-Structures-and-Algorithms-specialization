#include <bits/stdc++.h>
using namespace std;

int moneyChange(int money)
{
	int coins = 0;
	while(money != 0)
	{
		if(money >= 10)
		{
			coins += money / 10;
			money = money % 10;
		}
		else if(money >= 5)
		{
			coins += money / 5;
			money = money % 5;
		}
		else
		{
			coins += money;
			money = 0;
		}
	}
	
	return coins;
}

int main()
{
	int money;
	
	cin >> money;
	cout<<moneyChange(money)<<endl;
	
	return 0;
}
