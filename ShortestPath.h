#pragma once
#include "AdjMatrix.h"
#include <vector>
#include "types.h"
class ShortestPath
{
private:
    static int Min(int a, int b);
    static int Plus(int a, int b);
public:
    static void FloydWarshall(AdjMatrix& matrix, std::vector<std::vector<int >>& postEdge);
};