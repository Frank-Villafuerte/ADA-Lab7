#include <iostream>
#include <algorithm>
#include "AdjMatrix.h"
#include "ShortestPath.h"
using namespace std;
struct Save
{
	int i;
	int j;
	int value;
};
struct Route
{
	vector<int> nodes;
	int totalWeight;
	bool isActive;
};
//0, 3, 2, 4, 5, 2, 3
//vector<Product> products = { {0,0},{1, 3},{2, 2},{3, 4},
		//{  4, 4 },{  5, 3 },{  6, 2 } };/*{{0,0},{1, 2},{2, 3},{3, 2},
		//{  4, 4 },{  5, 3 },{  6, 2 } };*/
void ClarkeWright(int start,vector<int>& order,int capacity, AdjMatrix& distances)
{
	//int orderCount = order.size();
	for (const int& i : order)
	{
		if (distances.GetEdgeWeight(0, i) == INFINITE)
		{
			cout << "Inalcanzable" << endl;
			return;
		}
		if (order[i] > capacity)
		{
			cout << "Peso excede el límite" << endl;
			return;
		}
	}
	vector<Save> saves;
	vector<Route> routes(order.size());
	vector<int> routeNode(order.size(),-1);
	for (int i = 1;i < order.size();i++)
	{
		if (order[i] == 0) continue;//producto no pedido
		Route route = { {i},order[i],true };
		routes[i]=route;

		routeNode[i] = i;
		//cout << routes[i]. << "->" << routes[i][1] << "->" << routes[i][2] << endl;
	}

	for(int i=0;i<order.size()-1;i++)
	{
		if (order[i] == 0)//Producto no pedido
			continue;
		for (int j = i + 1;j < order.size();j++)
		{
			if (order[j] == 0)//producto no pedido
				continue;
			int saveValue = distances.GetEdgeWeight(0, i) + distances.GetEdgeWeight(0, j) - distances.GetEdgeWeight(i, j);
			if (saveValue > 0)
				saves.push_back({ i,j,saveValue });
		}
	}
	std::sort(saves.begin(), saves.end(), [](Save a, Save b) {
		return a.value > b.value;
		});
	for (const Save s : saves)
	{
		cout << s.i << "-" << s.j << ":" << s.value << endl;
		//cout << order[s.i].node << "-" << order[s.j].node << ":" << s.value << endl;
		//int node1=s.productNode1
		
		if (routeNode[s.i] == routeNode[s.j]) continue;
		Route& r1 = routes[routeNode[s.i]];
		Route& r2 = routes[routeNode[s.j]];
		if (r1.totalWeight + r2.totalWeight > capacity)
			continue;
		//p1.nodes.front()==s.product1->node
		if (!(r1.nodes.front() == s.i || r1.nodes.back() == s.i) || !(r2.nodes.front() == s.j || r2.nodes.back() == s.j))
			continue;
		if (r1.nodes.back() != s.i) reverse(r1.nodes.begin(),r1.nodes.end());
		if (r2.nodes.front()!= s.j) reverse(r2.nodes.begin(), r2.nodes.end());

		for (int node : r2.nodes)
		{
			r1.nodes.push_back(node);
			routeNode[node] = routeNode[s.i];
		}
		r1.totalWeight += r2.totalWeight;
		r2.isActive = false;
		r2.nodes.clear();
		r2.totalWeight = 0;
	}

	int totalDistance= 0;
	int robotIdx = 1;


	for (int i = 1; i < order.size(); i++) {

		if (!routes[i].isActive)
			continue;

		int distance= 0;
		int prevNode = 0;

		cout << "Robot " << robotIdx++ << ": 0";

		for (int node : routes[i].nodes) {
			cout << " -> " << node;

			distance += distances.GetEdgeWeight(prevNode, node);
			prevNode = node;
		}
		distance += distances.GetEdgeWeight(prevNode, 0);
		cout << " -> 0";
		cout << " | Carga: " << routes[i].totalWeight;
		cout << " | Costo: " << distance << endl;

		totalDistance += distance;
	}

	cout << "Distancia total: "
		<< totalDistance << endl;
}
int main()
{
	vector<Edge> edges  = {
		{ 0,1,4 },{0,2,3},{0,3,5},{0,4,8},{0,5,2},
		{1,2,6},{1,3,2},{1,4,3},{1,6,7},{2,3,7},
		{2,5,5},{2,6,4},{3,4,4},{3,5,6},{3,6,1} };
	
	edges = { { 0, 1, 5 },
		{ 0, 4, 8 },
		{ 0, 5, 6 },
		{ 1, 2, 2 },
		{ 2, 3, 3 },
		{ 3, 4, 4 },
		{ 3, 6, 9 },
		{ 4, 5, 5 },
		{ 5, 6, 2 }
	};
	//Product{node,weight}
	/*
		{ 0, 1, 2 },{ 1, 2, 3 },{ 2, 3, 8 },
		{ 3, 4, 7 },{ 4, 5, 5 },{ 5, 6, 4 } };*/
	// 0, 2, 3, 2, 4, 3, 2
	vector<int> order = { 0, 4, 0, 3, 2, 0, 5 };
	//products[0], products[2], products[3], products[2], products[4], products[3], products[2]
	AdjMatrix matrix(7);
	matrix.LoadEdges(edges);
	matrix.Print();
	cout << endl;

	vector<vector<int >> postEdge;
	ShortestPath::FloydWarshall(matrix, postEdge);
	//matrix.Print();
	//cout << endl;
	ClarkeWright(0,order,10,matrix);

	return 1;
	for (int i=0;i<postEdge.size();i++)
	{
		for (int j=0;j<postEdge[i].size(); j++)
			cout << postEdge[i][j] << " ";
		cout << endl;
	}
    /*vector<Edge> prev;
    for (Edge e : prev)
        cout << e.v << "->" << e.w << ":" << e.weight << endl;*/


return 1;
}
