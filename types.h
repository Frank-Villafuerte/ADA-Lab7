#pragma once
#include <string>
const int INFINITE = INT_MAX;
struct Edge
{
	int v;
	int w;
	int weight;
	Edge() = default;
	Edge(int v_, int w_, int weight_)
	{
		v = v_;
		w = w_;
		weight = weight_;
	}
	bool operator==(Edge other)
	{
		return v == other.v && w == other.w;//grafo dirigido
	}
	Edge Mirror()
	{
		return Edge(w, v, weight);
	}
};
