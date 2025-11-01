#include <iostream>
#include <vector>
#include <algorithm>

using std::vector;
using std::cin;
using std::cout;

class JobQueue {
	struct thread{
		int key;
		long long finish_time;
		
		thread(int key, long long finish_time = 0):key(key), finish_time(finish_time)
		{}
	};
 private:
  int num_workers_;
  vector<int> jobs_;

  vector<int> assigned_workers_;
  vector<long long> start_times_;

  void WriteResponse() const {
    for (int i = 0; i < jobs_.size(); ++i) {
      cout << assigned_workers_[i] << " " << start_times_[i] << "\n";
    }
  }

  void ReadData() {
    int m;
    cin >> num_workers_ >> m;
    jobs_.resize(m);
    for(int i = 0; i < m; i++)
	{
      cin >> jobs_[i];
	}
  }

  void AssignJobs() {
    //assigned_workers_.resize(jobs_.size());
    //start_times_.resize(jobs_.size());
  	static vector<thread> threads_;
  	
  	for(int i=0;i<num_workers_;i++)
  	{
  		thread t(i, 0+jobs_.at(i));
  		threads_.push_back(t);
  		assigned_workers_.push_back(threads_.at(i).key);
  		start_times_.push_back(0);
	}
	
	makeHeap(threads_);
	
	for(int i=num_workers_;i<jobs_.size();i++)
	{
		thread resault = progressJob(threads_, jobs_.at(i));
		assigned_workers_.push_back(resault.key);
		start_times_.push_back(resault.finish_time);
	}
  }

	void makeHeap(vector<thread>& threads)
	{
		for(int i=threads.size()-1;i>=0;i--)
		{	
			int index = i;
			int father = (index - 1) / 2;
  			while(threads.at(i).finish_time < threads.at(father).finish_time && i >= 0 && father >= 0)
  			{
  				std::swap(threads.at(index), threads.at(father));
  				
  				index = father;
				father = (index - 1) / 2;	
			}
		}
  	}
  	
  	void siftDown(int index)
  	{
  		int l = index * 2 + 1;
  		int r = index * 2 + 2;
  		int minIndex = index;
  		
  		if(threads_.at(index).finish_time > threads_.at(l).finish_time)
  		{
  			minIndex = l;
		}
	}
  	
  	thread progressJob(vector<thread>& heap, int job)
  	{	
	  	thread working = heap.at(0);
  		//std::swap(heap.at(0), heap.at(heap.size() - 1));
  		
  		if(heap.size() == 1)
  		{
  			heap.at(0).finish_time += job;
  			
  			return heap.at(0);
		}
		if(heap.size() == 2)
		{
			working = heap.at(0);
			heap.at(0).finish_time += job;
			if(heap.at(0).finish_time > heap.at(1).finish_time)
			{
				std::swap(heap.at(0), heap.at(1));
			}
			
			return working;
		}
  		
  		int index = 0;
  		int min_index = index;
  		int left = 1;
  		int right = 2; 
  		
  		if(heap.at(index).finish_time == heap.at(left).finish_time || heap.at(index).finish_time == heap.at(right).finish_time)
		{
			min_index = index;
			for(int i=0;i<heap.size();i++)
			{
				if(heap.at(i).finish_time == heap.at(index).finish_time)
				{
					if(heap.at(i).key < heap.at(min_index).key)
					{
						min_index = i;
					}
				}
				else
				{
					break;
				}
				working = heap.at(min_index);
			}
		}
		
		heap.at(min_index).finish_time += job;
		
		while(right < heap.size() && left < heap.size() && index < heap.size())
		{
			if(heap.at(index).finish_time > heap.at(left).finish_time || heap.at(index).finish_time > heap.at(right).finish_time )
  			{	
  				int temp;
			  	int minNumber = std::min(heap.at(left).finish_time, heap.at(right).finish_time);
				
				if(minNumber == heap.at(left).finish_time)
  				{
  					std::swap(heap.at(index), heap.at(left));
  					index = left;
				}
				else if(minNumber == heap.at(right).finish_time)
				{
 			        std::swap(heap.at(index), heap.at(right));
  					index = right;
				}
			}
			else
			{
				break;
			}
			
			left = index * 2 + 1;
			right = index * 2;
		}
  		return working;
  		
	}
	
 public:
  void Solve() {
    ReadData();
    AssignJobs();
    WriteResponse();
  }
};


int main() {
  std::ios_base::sync_with_stdio(false);
  JobQueue job_queue;
  job_queue.Solve();
  return 0;
}




    //vector<long long> next_free_time(num_workers_, 0);
    
    /*cout<<"heap:";
    for(int i=0;i<jobs_.size();i++)
    {
    	cout<<jobs_.at(i)<<' ';
	}
	cout<<std::endl;*/
    /*for (int i = 0; i < jobs_.size(); ++i) {
      int duration = jobs_[i];
      int next_worker = 0;
      for (int j = 0; j < num_workers_; ++j) {
        if (next_free_time[j] < next_free_time[next_worker])
          next_worker = j;
      }
      assigned_workers_[i] = next_worker;
      start_times_[i] = next_free_time[next_worker];
      next_free_time[next_worker] += duration;
    }*/
