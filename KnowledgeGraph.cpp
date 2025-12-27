#include "KnowledgeGraph.h"

// =============================================================================
// Class Edge Implementation
// =============================================================================

template <class T>
Edge<T>::Edge(VertexNode<T> *from, VertexNode<T> *to, float weight)
{
    this->from = from;
    this->to = to;
    this->weight = weight;
}

template <class T>
string Edge<T>::toString()
{
    // TODO: Return the string representation of the edge
    stringstream os;
    os.setf(std::ios::fixed, std::ios::floatfield);
    os.precision(6);
    os << "(";
    if (this->from->vertex2str)
        os << this->from->vertex2str(this->from->vertex);
    else
        os << this->from->vertex;
    os << ", ";
    if (this->to->vertex2str)
        os << this->to->vertex2str(this->to->vertex);
    else
        os << this->to->vertex;
    os << ", "
       << this->weight
       << ")";
    return os.str();
}


// TODO: Implement other methods of Edge:
// 1. equals - bool
template <class T>
bool Edge<T>::equals(Edge<T> *edge)
{
    if (!edge)
        return false;

    bool fromEq = (this->from->vertexEQ) ? this->from->vertexEQ(this->from->vertex, edge->from->vertex) : (this->from->vertex == edge->from->vertex);

    bool toEq = (this->to->vertexEQ) ? this->to->vertexEQ(this->to->vertex, edge->to->vertex) : (this->to->vertex == edge->to->vertex);

    return fromEq && toEq;
}
//
//
//
//
//
// 2. edgeEq - static bool
template <class T>
bool Edge<T>::edgeEQ(Edge<T> *&edge1, Edge<T> *&edge2)
{
    if (!edge1 || !edge2)
        return false;
    return edge1->equals(edge2);
}
// =============================================================================
// Class VertexNode Implementation
// =============================================================================

template <class T>
VertexNode<T>::VertexNode(T vertex, bool (*vertexEQ)(T &, T &), string (*vertex2str)(T &))
{
    this->vertex = vertex;
    this->vertexEQ = vertexEQ;
    this->vertex2str = vertex2str;
    this->inDegree_ = 0;
    this->outDegree_ = 0;
}

template <class T>
void VertexNode<T>::connect(VertexNode<T> *to, float weight)
{
    // TODO: Connect this vertex to the 'to' vertex
    if (!to)
        return;
    Edge<T> *edge = getEdge(to);
    if (!edge)
    {
        Edge<T> *newEdge = new Edge<T>(this, to, weight);
        this->adList.push_back(newEdge);
        to->adList.push_back(newEdge);
        this->outDegree_++;
        to->inDegree_++;
    }
    else
    {
        edge->weight = weight;
    }
}
//
//
//
//
//
template <class T>
T &VertexNode<T>::getVertex()
{
    return this->vertex;
}
//
//
//
//
//
template <class T>
Edge<T> *VertexNode<T>::getEdge(VertexNode<T> *to)
{
    if (!to)
        return nullptr;
    for (Edge<T> *edge : adList)
    {
        if (edge->to->vertex == to->vertex && edge->from->vertex == this->vertex)
            return edge;
    }
    return nullptr;
}
//
//
//
//
//
template <class T>
bool VertexNode<T>::equals(VertexNode<T> *node)
{
    if (!node)
        return false;
    return vertexEQ(this->vertex, node->vertex);
}
//
//
//
//
//
template <class T>
void VertexNode<T>::removeTo(VertexNode<T> *to)
{
    if (!to)
        return;

    for (auto it = this->adList.begin(); it != this->adList.end(); ++it)
    {
        if ((*it)->from == this && (*it)->to == to)
        {
            Edge<T> *targetEdge = *it;

            if (this == to)
            {
                this->adList.erase(it);
                this->outDegree_--;
                this->inDegree_--;
            }
            else
            {
                this->adList.erase(it);
                this->outDegree_--;

                for (auto it2 = to->adList.begin(); it2 != to->adList.end(); ++it2)
                {
                    if (*it2 == targetEdge)
                    {
                        to->adList.erase(it2);
                        to->inDegree_--;
                        break;
                    }
                }
            }

            delete targetEdge;
            return;
        }
    }
}
//
//
//
//
//
template <class T>
int VertexNode<T>::inDegree()
{
    return this->inDegree_;
}
//
//
//
//
//
template <class T>
int VertexNode<T>::outDegree()
{
    return this->outDegree_;
}
//
//
//
//
//
template <class T>
string VertexNode<T>::toString()
{
    stringstream os;
    os << "(";
    if (this->vertex2str)
        os << this->vertex2str(this->vertex);
    else
        os << this->vertex; // Use stream operator instead of to_string

    os << ", " << this->inDegree_ << ", " << this->outDegree_ << ", [";

    for (size_t i = 0; i < this->adList.size(); i++)
    {
        if (i > 0)
            os << ", ";
        os << this->adList[i]->toString();
    }

    os << "])";
    return os.str();
}
// =============================================================================
// Class DGraphModel Implementation
// =============================================================================

template <class T>
DGraphModel<T>::DGraphModel(bool (*vertexEQ)(T &, T &), string (*vertex2str)(T &))
{
    this->vertexEQ = vertexEQ;
    this->vertex2str = vertex2str;
}

template <class T>
DGraphModel<T>::~DGraphModel()
{
    // TODO: Clear all vertices and edges to avoid memory leaks
    this->clear();
}
//
//
//
//
//
template <class T>
VertexNode<T> *DGraphModel<T>::getVertexNode(T &vertex)
{
    if (nodeList.size() == 0)
        return nullptr;
    for (VertexNode<T> *node : nodeList)
    {
        if (node->vertex == vertex)
            return node;
    }
    return nullptr;
}
//
//
//
//
//
template <class T>
string DGraphModel<T>::vertex2Str(VertexNode<T> &node)
{
    return node.toString();
}
//
//
//
//
//
template <class T>
string DGraphModel<T>::edge2Str(Edge<T> &edge)
{
    return edge.toString();
}
//
//
//
//
//
template <class T>
void DGraphModel<T>::add(T vertex)
{
    // TODO: Add a new vertex to the graph
    VertexNode<T> *newNode = new VertexNode(vertex, this->vertexEQ, this->vertex2str);
    if (getVertexNode(vertex) != nullptr)
    {
        delete newNode;
        return;
    }
    else
        nodeList.push_back(newNode);
}
//
//
//
//
//
template <class T>
bool DGraphModel<T>::contains(T vertex)
{
    return (this->getVertexNode(vertex) != nullptr);
}
//
//
//
//
//
template <class T>
float DGraphModel<T>::weight(T from, T to)
{
    if (!getVertexNode(from) || !getVertexNode(to))
        throw VertexNotFoundException();

    VertexNode<T> *node = getVertexNode(from);
    Edge<T> *edge = node->getEdge(getVertexNode(to));

    if (!edge)
        throw EdgeNotFoundException();

    return edge->weight;
}
//
//
//
//
//
template <class T>
vector<Edge<T> *> DGraphModel<T>::getOutwardEdges(T from)
{
    VertexNode<T> *node = getVertexNode(from);
    if (!node)
        throw VertexNotFoundException();

    vector<Edge<T> *> outwardEdges;
    // adList contains both In and Out edges. We must filter for Out edges.
    for (Edge<T> *edge : node->adList)
    {
        // An edge is outward if 'from' is the current node
        if (edge->from == node)
            outwardEdges.push_back(edge);
    }
    return outwardEdges;
}
//
//
//
//
//
template <class T>
void DGraphModel<T>::connect(T from, T to, float weight)
{
    // TODO: Connect two vertices 'from' and 'to'
    VertexNode<T> *nodeFrom = getVertexNode(from);
    VertexNode<T> *nodeTo = getVertexNode(to);
    if (!nodeFrom || !nodeTo)
        throw VertexNotFoundException();

    nodeFrom->connect(nodeTo, weight);
}
//
//
//
//
//
template <class T>
void DGraphModel<T>::disconnect(T from, T to)
{
    VertexNode<T> *nodeFrom = getVertexNode(from);
    VertexNode<T> *nodeTo = getVertexNode(to);

    if (!nodeFrom || !nodeTo)
        throw VertexNotFoundException();

    nodeFrom->removeTo(nodeTo);
}
//
//
//
//
//
template <class T>
bool DGraphModel<T>::connected(T from, T to)
{
    VertexNode<T> *nodeFrom = getVertexNode(from);
    VertexNode<T> *nodeTo = getVertexNode(to);

    if (!nodeFrom || !nodeTo)
        throw VertexNotFoundException();

    Edge<T> *edge = nodeFrom->getEdge(nodeTo);
    if (!edge)
        return false;
    return true;
}
//
//
//
//
//
template <class T>
int DGraphModel<T>::size()
{
    return nodeList.size();
}
//
//
//
//
//
template <class T>
bool DGraphModel<T>::empty()
{
    return (nodeList.size() == 0);
}
//
//
//
//
//
template <class T>
void DGraphModel<T>::clear()
{
    for (VertexNode<T> *node : this->nodeList)
    {
        for (Edge<T> *edge : node->adList)
        {
            if (edge->from == node)
                delete edge;
        }
        delete node;
    }
    this->nodeList.clear();
}
//
//
//
//
//
template <class T>
int DGraphModel<T>::inDegree(T vertex)
{
    if (getVertexNode(vertex) == nullptr)
        throw VertexNotFoundException();

    else
        return (getVertexNode(vertex)->inDegree_);
}
//
//
//
//
//
template <class T>
int DGraphModel<T>::outDegree(T vertex)
{
    if (getVertexNode(vertex) == nullptr)
        throw VertexNotFoundException();

    else
        return (getVertexNode(vertex)->outDegree_);
}
//
//
//
//
//
template <class T>
vector<T> DGraphModel<T>::vertices()
{
    vector<T> rs;
    for (VertexNode<T> *node : nodeList)
    {
        rs.push_back(node->vertex);
    }
    return rs;
}
// TODO: Implement other methods of DGraphModel:
//
//
//
//
//
template <class T>
string DGraphModel<T>::toString()
{
    if (this->nodeList.empty())
        return "[]";

    stringstream os;
    os << "[";
    for (size_t i = 0; i < this->nodeList.size(); i++)
    {
        if (i > 0)
            os << ", ";
        os << this->nodeList[i]->toString();
    }
    os << "]";
    return os.str();
}
//
//
//
//
//
template <class T>
string DGraphModel<T>::DFS(T start)
{
    VertexNode<T> *startNode = getVertexNode(start);
    if (!startNode)
        throw VertexNotFoundException();

    vector<VertexNode<T> *> stack;
    vector<VertexNode<T> *> visited;

    stringstream ss;
    ss << "[";
    stack.push_back(startNode);

    bool first = true;
    while (!stack.empty())
    {
        VertexNode<T> *current = stack.back();
        stack.pop_back();

        bool isVisited = false;
        for (VertexNode<T> *node : visited)
        {
            if (node == current)
            {
                isVisited = true;
                break;
            }
        }
        if (isVisited)
            continue;

        visited.push_back(current);

        if (!first)
            ss << ", ";
        ss << current->toString();
        first = false;

        // Push neighbors in reverse order so they are popped in correct order
        // Only consider OUTGOING edges
        for (int i = current->adList.size() - 1; i >= 0; i--)
        {
            Edge<T> *edge = current->adList[i];
            if (edge->from == current)
            {
                VertexNode<T> *neighbor = edge->to;
                // Optional: Check visited here to save stack space
                bool v = false;
                for (auto n : visited)
                    if (n == neighbor)
                        v = true;
                if (!v)
                    stack.push_back(neighbor);
            }
        }
    }
    ss << "]";
    return ss.str();
}
//
//
//
//
//
template <class T>
string DGraphModel<T>::BFS(T start)
{
    VertexNode<T> *startNode = getVertexNode(start);
    if (!startNode)
        throw VertexNotFoundException();

    vector<VertexNode<T> *> queue;
    vector<VertexNode<T> *> visited;
    stringstream ss;

    queue.push_back(startNode);
    visited.push_back(startNode);
    ss << "[";

    bool first = true;
    while (!queue.empty())
    {
        VertexNode<T> *current = queue[0];
        queue.erase(queue.begin());

        if (!first)
            ss << ", ";
        ss << current->toString();
        first = false;

        for (Edge<T> *edge : current->adList)
        {
            // Only follow outgoing edges
            if (edge->from == current)
            {
                VertexNode<T> *neighbor = edge->to;
                bool isVisited = false;
                for (VertexNode<T> *v : visited)
                {
                    if (v == neighbor)
                    {
                        isVisited = true;
                        break;
                    }
                }
                if (!isVisited)
                {
                    queue.push_back(neighbor);
                    visited.push_back(neighbor);
                }
            }
        }
    }
    ss << "]";
    return ss.str();
}
// =============================================================================
// Class KnowledgeGraph Implementation
// =============================================================================

bool stringEQ(string &a, string &b)
{
    return (a == b);
}

string string2Str(string &a)
{
    return a;
}
KnowledgeGraph::KnowledgeGraph()
{
    // TODO: Initialize the KnowledgeGraph
    graph = DGraphModel<string>(stringEQ, string2Str);
}
//
//
//
//
//
void KnowledgeGraph::addEntity(string entity)
{
    // TODO: Add a new entity to the Knowledge Graph
    if (!graph.contains(entity))
    {
        graph.add(entity);
        entities.push_back(entity);
    }
    else
        throw EntityExistsException();
}
//
//
//
//
void KnowledgeGraph::addRelation(string from, string to, float weight)
{
    // TODO: Add a directed relation
    if (!graph.contains(from) || !graph.contains(to))
        throw EntityNotFoundException();

    graph.connect(from, to, weight);
}

// TODO: Implement other methods of KnowledgeGraph:
vector<string> KnowledgeGraph::getAllEntities()
{
    return entities;
}
//
//
//
//
//
vector<string> KnowledgeGraph::getNeighbors(string entity)
{
    if (!graph.contains(entity))
        throw EntityNotFoundException();

    vector<string> neighbors;
    vector<string> all = graph.vertices();
    for (const string &v : all)
    {
        // Check if there is a connection from 'entity' to 'v'
        if (graph.connected(entity, v))
        {
            neighbors.push_back(v);
        }
    }
    return neighbors;
}
//
//
//
//
//
string KnowledgeGraph::bfs(string start)
{
    if (!graph.contains(start))
        throw EntityNotFoundException();

    return graph.BFS(start);
}
//
//
//
//
//
string KnowledgeGraph::dfs(string start)
{
    if (!graph.contains(start))
        throw EntityNotFoundException();

    return graph.DFS(start);
}
//
//
//
//
//
bool KnowledgeGraph::isReachable(string from, string to)
{
    if (!graph.contains(from) || !graph.contains(to))
        throw EntityNotFoundException();

    if (from == to)
        return true;

    vector<string> queue;
    vector<string> visited;

    queue.push_back(from);
    visited.push_back(from);

    while (!queue.empty())
    {
        string current = queue.front();
        queue.erase(queue.begin());

        vector<string> neighbors = getNeighbors(current);
        for (const string &neighbor : neighbors)
        {
            if (neighbor == to)
                return true;

            bool isVisited = false;
            for (const string &v : visited)
            {
                if (v == neighbor)
                {
                    isVisited = true;
                    break;
                }
            }

            if (!isVisited)
            {
                visited.push_back(neighbor);
                queue.push_back(neighbor);
            }
        }
    }

    return false;
}
//
//
//
//
//
string KnowledgeGraph::toString()
{
    return graph.toString();
}
//
//
//
//
//
vector<string> KnowledgeGraph::getRelatedEntities(string entity, int depth)
{
    if (!graph.contains(entity))
        throw EntityNotFoundException();

    if (depth < 0)
        return vector<string>();

    vector<string> rs;
    vector<string> queue;
    vector<string> visited;
    vector<int> depths;

    queue.push_back(entity);
    visited.push_back(entity);
    depths.push_back(0);

    while (!queue.empty())
    {
        string current = queue[0];
        int currentDepth = depths[0];
        queue.erase(queue.begin());
        depths.erase(depths.begin());

        if (currentDepth >= depth)
            continue;

        vector<string> neighbors = getNeighbors(current);

        for (string neighbor : neighbors)
        {
            bool isVisited = false;
            for (string v : visited)
            {
                if (v == neighbor)
                {
                    isVisited = true;
                    break;
                }
            }

            if (!isVisited)
            {
                visited.push_back(neighbor);
                queue.push_back(neighbor);
                depths.push_back(currentDepth + 1);
                rs.push_back(neighbor);
            }
        }
    }
    return rs;
}
//
//
//
//
//
string KnowledgeGraph::findCommonAncestors(string entity1, string entity2)
{
    if (!graph.contains(entity1) || !graph.contains(entity2))
        throw EntityNotFoundException();

    // Lambda to calculate shortest distance from start to all reachable nodes
    auto getDistance = [&](string start, string target) -> int
    {
        if (start == target)
            return 0;
        vector<string> q;
        q.push_back(start);
        vector<int> dist;
        dist.push_back(0);
        vector<string> visited;
        visited.push_back(start);

        size_t head = 0;
        while (head < q.size())
        {
            string u = q[head];
            int d = dist[head];
            head++;

            if (u == target)
                return d;

            // Re-use our safe getNeighbors implementation
            vector<string> neighbors = getNeighbors(u);
            for (const string &v : neighbors)
            {
                bool found = false;
                for (const string &vis : visited)
                    if (vis == v)
                        found = true;
                if (!found)
                {
                    visited.push_back(v);
                    q.push_back(v);
                    dist.push_back(d + 1);
                }
            }
        }
        return 999999; // Unreachable
    };

    // Iterate all entities to find the best ancestor
    vector<string> all = graph.vertices();
    string bestAncestor = "";
    int minTotalDist = 999999;
    bool found = false;

    for (const string &candidate : all)
    {
        int d1 = getDistance(candidate, entity1);
        if (d1 > 500000)
            continue; // Not an ancestor of 1

        int d2 = getDistance(candidate, entity2);
        if (d2 > 500000)
            continue; // Not an ancestor of 2

        if (d1 + d2 < minTotalDist)
        {
            minTotalDist = d1 + d2;
            bestAncestor = candidate;
            found = true;
        }
    }

    if (found)
        return bestAncestor;
    return "No common ancestor";
}
// =============================================================================
// Explicit Template Instantiation
// =============================================================================

template class Edge<string>;
template class Edge<int>;
template class Edge<float>;
template class Edge<char>;

template class VertexNode<string>;
template class VertexNode<int>;
template class VertexNode<float>;
template class VertexNode<char>;

template class DGraphModel<string>;
template class DGraphModel<int>;
template class DGraphModel<float>;
template class DGraphModel<char>;