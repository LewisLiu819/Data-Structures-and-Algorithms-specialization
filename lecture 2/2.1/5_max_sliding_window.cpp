#include <iostream>
#include <queue>
#include <vector>

using std::cin;
using std::cout;
using std::vector;
using std::max;

/*void max_sliding_window_naive(vector<int> const & A, int w) {
    for (size_t i = 0; i < A.size() - w + 1; ++i) {
        int window_max = A.at(i);
        for (size_t j = i + 1; j < i + w; ++j)
            window_max = max(window_max, A.at(j));
        cout << window_max << " ";
    }

    return;
}*/



void max_sliding_window_fast(vector<int>& A, int w){
	std::deque<int> window;
	std::deque<int> max_deque;
	
	int max=0,prev_max=0;
	for(int i=0;i<A.size();i++)
	{
		if(A.at(i) > max)
		{
			max = A.at(i);
		}
		max_deque.push_back(max);
	}
		
	for(int i=0;i<w;i++)
	{
		window.push_back(A.at(i));
		
	}
	
	std::cout<<max<<' ';
	for(int i=w-1;i<A.size();i++)
	{
		/*std::cout<<"i: "<<i<<"  ";
		for(int j=0;j<window.size();j++)
		{
			std::cout<<window.at(j)<<' ';
		}*/
		window.pop_front();
		max_deque.pop_front();
		//std::cout<<"A.at(i): "<<A.at(i)<<"  ";
		window.push_back(A.at(i));
		max = max_deque.front();
		//max_deque.push_back(max);
		std::cout<<max<<' ';
		//std::cout<<std::endl;
	}
}


int main() {
    int n = 0;
    cin >> n;

    vector<int> A(n);
    for (size_t i = 0; i < n; ++i)
        cin >> A.at(i);

    int w = 0;
    cin >> w;

    max_sliding_window_fast(A, w);

    return 0;
}
