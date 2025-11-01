#include <iostream>
#include <vector>

using std::cin;
using std::cout;
using std::vector;
using std::max;

int compute_min_refills(int dist, int tank, vector<int> & stops) 
{
    int remain = tank - stops.at(0);
    int num = 0;
    
    if(tank >= dist)
    {
    	return 0;
	}
    
    for(int i=0;i<stops.size()-1;i++)
    {
    	if(stops.at(i+1) - stops.at(i) > tank && i != stops.size()-1)
		{
			return -1;
		}	
    	else if(stops.at(i+1) - stops.at(i) > remain)
    	{
    		remain = tank;
    		num++;
			remain -= stops.at(i+1) - stops.at(i);
		}
		else
		{
			remain -= stops.at(i+1) - stops.at(i);
		}
	}
	
    return num;
}


int main() {
    int d = 0;
    cin >> d;
    int m = 0;
    cin >> m;
    int n = 0;
    cin >> n;

    vector<int> stops(n+1);
    for (size_t i = 0; i < n; ++i)
        cin >> stops.at(i);
	stops.at(n) = d;
	
    cout << compute_min_refills(d, m, stops) << "\n";

    return 0;
}
