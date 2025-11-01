#include <bits/stdc++.h>
using namespace std;

void mergeSort(int arr[], int start, int end);

void merge(int arr[], int start ,int mid, int end);

int main()
{
	int arr[5] = {-9,6,-3,4,-7};
	mergeSort(arr,0,4);
	
	for(int i=0;i<5;i++)
	{
		cout<<arr[i]<<' ';
	}
	cout<<endl;
}

void mergeSort(int arr[], int start, int end)
{
	if(start >= end)
	{
		return;
	}
	
	int mid = (start + end) / 2;
	mergeSort(arr, start, mid);
	mergeSort(arr, mid+1, end);
	
	merge(arr, start, mid, end);
}

void merge(int arr [], int start ,int mid, int end)
{
	int i = start, j = mid+1;
	
	int* res = new int;
	int index = 0;
	while(i <= mid && j <= end)
	{
		if(arr[i] <= arr[j])
		{
			res[index] = arr[i];
			i++;
		}
		else
		{
			res[index] = arr[j];
			j++;
		}
		index++;
	}
	
	while(i <= mid)
	{
		res[index++] = arr[i++];
	}
	
	while(j <= end)
	{
		res[index] = arr[j];
		j++;
		index++;
	}
	
	for(int i=start;i<=end;i++)
	{
		arr[i] = res[i-start];
	}
}
