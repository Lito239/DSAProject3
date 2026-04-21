#include "graph.h"

Graph::Graph()
{
}
void Graph::addEdge(int from, int to, int wt)
{
    Edge e1;
    e1.to = to;
    e1.wt = wt;
    e1.open = true;

    Edge e2;
    e2.to = from;
    e2.wt = wt;
    e2.open = true;

    adj[from].push_back(e1);
    adj[to].push_back(e2);
}

bool Graph::edgeExists(int from, int to) const
{
    std::unordered_map<int, std::vector<Edge>>::const_iterator it = adj.find(from);
    if(it==adj.end())
    {
        return false;
    }
    for (int i = 0; i<it->second.size(); i++)
    {
        if(it->second[i].to == to)
        {
            return true;
        }
    }
    return false;
}

bool Graph::toggleEdge(int from, int to)
{
    bool found1 = false;
    bool found2 = false;
    std::unordered_map<int, std::vector<Edge>>::iterator it1 = adj.find(from);
    if(it1 != adj.end())
    {
        for (int i = 0; i< it1->second.size(); i++)
        {
            if(it1->second[i].to == to)
            {
                it1->second[i].open = !it1->second[i].open;
                found1 = true;
                break;
            }
        }
    }
    std::unordered_map<int, std::vector<Edge>>::iterator it2 = adj.find(to);
    if(it2 != adj.end())
    {
        for(int i =0; i< it2-> second.size(); i++)
        {
            if(it2 -> second[i].to ==from)
            {
                it2 ->second[i].open = !it2->second[i].open;
                found2 = true;
                break;
            }
        }
    }
    return found1 && found2;
}

std::string Graph::checkEdgeStatus(int from, int to) const
{
    std::unordered_map<int, std::vector<Edge>>::const_iterator it = adj.find(from);
    if(it == adj.end())
    {
        return "DNE";
    }
    for(int i = 0; i < it->second.size(); i++)
    {
        if(it->second[i].to == to)
        {
            if(it->second[i].open)
            {
                return "open";
            }
            else
            {
                return "closed";
            }
        }
    }
    return "DNE";
}

std::vector<int> Graph::getAllNodes()const
{
    std::vector<int> nodes;
    std::unordered_map<int, std::vector<Edge>>::const_iterator it;
    for(it = adj.begin(); it != adj.end(); it++)
    {
        nodes.push_back(it ->first);
    }
    return nodes;
}
std::vector<int> Graph::getOpenNeighbors(int node) const
{
    std::vector<int> neighbors;
    std::unordered_map<int,std::vector<Edge>>::const_iterator it = adj.find(node);
    if(it == adj.end())
    {
        return neighbors;
    }
    for(int i = 0; i < it->second.size(); i++)
    {
        if (it->second[i].open)
        {
            neighbors.push_back(it->second[i].to);
        }
    }
    return neighbors;
}

std::vector<int> Graph::getAllNeighbors(int node)const
{
    std::vector<int> neighbors;
    std::unordered_map<int, std::vector<Edge>>::const_iterator it = adj.find(node);
    if(it == adj.end())
    {
        return neighbors;
    }
    for(int i = 0; i < it -> second.size(); i++)
    {
        neighbors.push_back(it->second[i].to);
    }
    return neighbors;
}