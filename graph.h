#ifndef GRAPH_H
#define GRAPH_H

#include <unordered_map>
#include <vector>
#include <string>

class Graph
{
    private:
        struct Edge
        {
            int to;
            int wt;
            bool open;
        };
    std::unordered_map<int, std::vector<Edge>>adj;

    public:
        Graph();
        void addEdge(int from, int to, int wt);
        bool edgeExists(int from, int to) const;
        bool toggleEdge(int from, int to);
        std::string checkEdgeStatus(int from, int to) const;
        std::vector<int> getAllNodes() const;
        std::vector<int> getOpenNeighbors(int node) const;
        std::vector<int> getAllNeighbors(int node) const;
};
#endif