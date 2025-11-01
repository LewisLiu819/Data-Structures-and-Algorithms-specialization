#include <iostream>
#include <vector>
#include <cmath>

using std::cin;
using std::cout;
using std::endl;
using std::vector;

int vertex_to_index(int row_index, int column_index, int vertex_num)
{
    return (row_index-1) * vertex_num + column_index;
}

void reduce(const vector<vector<int>>& graph, int vertex_num, int edge_num)
{
    /*make sure every vertex has only one t*/
    for (int i = 1; i <= vertex_num; i++)
    {
        for (int j = 1; j <= vertex_num ; j++)
        {
            cout<<vertex_to_index(i, j, vertex_num)<<' ';
        }
        cout<<0<<endl;

        for (int j = 1; j <= vertex_num; j++)
        {
            for (int k = j + 1; k <=vertex_num ; k++)
            {
                cout<<-(vertex_to_index(i, j, vertex_num))<<' '<<-(vertex_to_index(i, k, vertex_num))<<' '<<0<<endl;
            }
        }
    }
    
    /*make sure every t has only one vertex*/
    for (int i = 1; i <= vertex_num; i++)
    {
        for (int j = 1; j <= vertex_num; j++)
        {
            cout<<vertex_to_index(j, i, vertex_num)<<' ';
        }
        cout<<0<<endl;

        for (int j = 1; j <= vertex_num; j++)
        {
            for (int k = j + 1; k <= vertex_num; k++)
            {
                cout<<-(vertex_to_index(j, i, vertex_num))<<' '<<-(vertex_to_index(k, i, vertex_num))<<' '<<0<<endl;
            }
        }
    }
    
    /*if a vertex is visited at time t, then at time t+1, an adjacent vertex must be visited*/
    for (int i = 1; i <= vertex_num; i++)
    {
        for (int t = 1; t < vertex_num; t++)
        {
            cout<<-(vertex_to_index(i, t, vertex_num))<<' ';
            for (int j = 0; j < graph[i].size(); j++)
            {
                cout<<vertex_to_index(graph[i][j], t+1, vertex_num)<<' ';
            }
            cout<<0<<endl;
        }
    }
    
}

int main()
{
    int vertex_num, edge_num;
    cin>>vertex_num>>edge_num;

    vector<vector<int>> graph(vertex_num+1, vector<int>());

    for (int i = 0; i < edge_num; i++)
    {
        int start, end;
        cin>>start>>end;

        graph[start].push_back(end);
        graph[end].push_back(start);
    }
    
    /*for (int i = 0; i < graph.size(); i++)
    {
        for (int j = 0; j < graph[i].size(); j++)
        {
            cout<<graph[i][j]<<' ';
        }
        cout<<endl;
    }*/
    cout<<std::pow(vertex_num, 3) + vertex_num<<' '<<std::pow(vertex_num, 2)<<endl;
    reduce(graph, vertex_num, edge_num);
    return 0;
}