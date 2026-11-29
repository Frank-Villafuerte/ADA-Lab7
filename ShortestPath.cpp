#include "ShortestPath.h"
#include <iostream>
using namespace std;
int ShortestPath::Min(int a, int b)
{
    if (a > b)
    {
        return b;
    }
    return a;
}
int ShortestPath::Plus(int a, int b)
{
    if (a == INFINITE || b == INFINITE)
    {
        return INFINITE;
    }
    return a + b;
}
void ShortestPath::FloydWarshall(AdjMatrix& matrix,vector<vector<int >>& postEdge )
{
    int vertexNum = matrix.GetVertexNum();
    vector<vector<int>> post(vertexNum, vector<int>(vertexNum, -1));
    for (int i = 0;i < vertexNum;i++)
    {
        matrix.SetEdge(Edge(i, i, 0));
    }
    for (int i = 0;i < vertexNum;i++)
        for (int j = 0;j < vertexNum;j++)
            if (matrix.GetEdgeWeight(i, j) != INFINITE)
                post[i][j] = j;

    
        
    for (int k = 0;k < vertexNum;k++)
        for (int i = 0;i < vertexNum;i++)
            for (int j = i+1;j < vertexNum;j++)
            {
                int newWeight = Plus(matrix.GetEdgeWeight(i, k), matrix.GetEdgeWeight(k, j));
                if (newWeight < matrix.GetEdgeWeight(i, j))
                {
                    matrix.SetEdge(Edge(i, j, Plus(matrix.GetEdgeWeight(i, k), matrix.GetEdgeWeight(k, j))));
                    post[i][j] = post[i][k];
                    post[j][i] = post[j][k];
                }
            }
    ;
    postEdge = post;
}