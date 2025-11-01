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

void test_if_valid(const vector<edge>& graph, int vertex_num, int edge_num)
{
    for (int i = 0; i < vertex_num; i++)
    {
        /*test if the vertex is uncolored*/
        for (int j = 1; j <= 3; j++)
        {
            cout<<i*3+j<<' ';
        }
        cout<<0<<endl;

        cout<<-1*(i*3+1)<<' '<<-1*(i*3+2)<<' '<<0<<endl;
        cout<<-1*(i*3+2)<<' '<<-1*(i*3+3)<<' '<<0<<endl;
        cout<<-1*(i*3+3)<<' '<<-1*(i*3+1)<<' '<<0<<endl;
    }

    /*test if two end points of an edge has the same color*/
    int diff_counter = 0;
    for (int i = 0; i < graph.size(); i++)
    {
        int start = graph[i].start;
        int end = graph[i].end;

        cout<<-1*(start*3-2)<<' '<<-1*(end*3-2)<<' '<<0<<endl;
        cout<<-1*(start*3-1)<<' '<<-1*(end*3-1)<<' '<<0<<endl;
        cout<<-1*(start*3)<<' '<<-1*(end*3)<<' '<<0<<endl;
    }
    
}

int main()
{
    int vertex_num, edge_num;
    cin>>vertex_num>>edge_num;
    vector<edge> graph(edge_num);
    
    for (int i = 0; i < graph.size(); i++)
    {
        cin>>graph[i].start>>graph[i].end;
    }

    cout<<edge_num*3 + vertex_num*4<<' '<<vertex_num*3<<endl;
    
    test_if_valid(graph, vertex_num, edge_num);
    
    return 0;
}