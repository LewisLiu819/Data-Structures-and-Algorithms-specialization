#include <iostream>
#include <vector>

using std::cin;
using std::cout;
using std::endl;
using std::vector;

struct edge
{
    int start;
    int end;
};

void reduce(const vector<edge>& graph, int vertex_num, int edge_num)
{
    vector<vector<bool>> status(vertex_num, vector<bool>(vertex_num));

    /*make sure every vertex appears once in the path*/
    for (int i = 0; i < vertex_num; i++)
    {
        for (int j = 0; j < vertex_num; j++)
        {
            cout<<i * vertex_num + j + 1<<' ';
        }
        cout<<0<<endl;

        int pace = 1;
        int c = i * vertex_num + 1;
        for (int j = 0; j < (1 + vertex_num - 1) * (vertex_num - 1) / 2; j++)
        {
            if(-c-pace < -(i+1)*vertex_num)
            {
                c++;
                pace = 1;
            }
            cout<<-c<<' '<<-c-pace<<' '<<0<<endl;
            pace++;
        }
    }

    /*make sure every position in a path is occupied by some vertex*/
    for (int i = 0; i < vertex_num; i++)
    {
        for (int j = 0; j < vertex_num; j++)
        {
            cout<<i + j*vertex_num + 1<<' ';
        }
        cout<<0<<endl;
        
        int pace = vertex_num;
        int c = i + 1;

        for (int j = 0; j < (1 + vertex_num - 1) * (vertex_num - 1) / 2; j++)
        {
            if (-c-pace <-( i + (vertex_num-1) * vertex_num + 1))
            {
                c += vertex_num;
                pace = vertex_num;
            }
            cout<<-c<<' '<<-c-pace<<' '<<0<<endl;
            pace += vertex_num;
        }
    }

    /*make sure only the adjacent vertices have */
}

int main()
{
    int vertex_num, edge_num;
    cin>>vertex_num>>edge_num;

    vector<edge> graph(edge_num);

    for (size_t i = 0; i < graph.size(); i++)
    {
        cin>>graph[i].start>>graph[i].end;
    }
    
    reduce(graph, vertex_num, edge_num);

    return 0;
}