#include "../include/project/graph.h"

#include <algorithm>
#include <queue>
#include <stack>
#include <stdexcept>
#include <unordered_set>
#include <limits>

Graph::Graph() = default;

bool Graph::empty() const noexcept {
    return adjacency_.empty();
}

std::size_t Graph::vertexCount() const noexcept {
    return adjacency_.size();
}

std::size_t Graph::edgeCount() const noexcept {
    std::size_t count = 0;
    for (const auto& [vertex, neighbors] : adjacency_) {
        count += neighbors.size();
    }
    return count;
}

bool Graph::addVertex(const Vertex& vertex) {
    return adjacency_.emplace(vertex, std::unordered_map<Vertex, int>{}).second;
}

bool Graph::addEdge(const Vertex& from, const Vertex& to, int weight) {
    addVertex(from);
    addVertex(to);

    return adjacency_[from].emplace(to, weight).second;
}

bool Graph::removeVertex(const Vertex& vertex) {
    if (!containsVertex(vertex)) {
        return false;
    }

    adjacency_.erase(vertex);

    for (auto& [cur, neighbors] : adjacency_) {
        neighbors.erase(vertex);
    }

    return true;
}

bool Graph::removeEdge(const Vertex& from, const Vertex& to) {
    if (!containsVertex(from)) {
        return false;
    }

    return adjacency_[from].erase(to)>0;
}

bool Graph::containsVertex(const Vertex& vertex) const {
    return adjacency_.find(vertex)!=adjacency_.end();
}

bool Graph::containsEdge(const Vertex& from, const Vertex& to) const {
    if (!containsVertex(from)) {
        return false;
    }

    return adjacency_.at(from).find(to)!=adjacency_.at(from).end();
}

std::vector<Graph::Vertex> Graph::neighbors(const Vertex& vertex) const {
    if (!containsVertex(vertex)) {
        throw std::out_of_range("Vertex does not exist");
    }

    std::vector<Vertex> result;

    for (const auto& [cur, weight] : adjacency_.at(vertex)) {
        result.push_back(cur);
    }

    std::sort(result.begin(), result.end());
    return result;
}

int Graph::weight(const Vertex& from, const Vertex& to) const {
    if (!containsEdge(from, to)) {
        return 0;
    }

    return adjacency_.at(from).at(to);
}

std::size_t Graph::inDegree(const Vertex& vertex) const {
    if (!containsVertex(vertex)) {
        return 0;
    }

    std::size_t count = 0;

    for (const auto& [cur, neighbors] : adjacency_) {
        if (neighbors.find(vertex)!=neighbors.end()) {
            count++;
        }
    }

    return count;
}

std::size_t Graph::outDegree(const Vertex& vertex) const {
    if (!containsVertex(vertex)) {
        return 0;
    }

    return adjacency_.at(vertex).size();
}

std::vector<Graph::Vertex> Graph::vertices() const {
    std::vector<Vertex> result;

    for (const auto& [vertex, _] : adjacency_) {
        result.push_back(vertex);
    }

    std::sort(result.begin(), result.end());
    return result;
}

std::vector<std::pair<Graph::Vertex, Graph::Vertex>> Graph::edges() const {
    std::vector<std::pair<Vertex, Vertex>> result;

    for (const auto& [from, neighbors] : adjacency_) {
        for (const auto& [to, _] : neighbors) {
            result.emplace_back(from, to);
        }
    }

    std::sort(result.begin(), result.end());
    return result;
}

std::vector<Graph::Vertex> Graph::bfs(const Vertex& start) const {
    if (!containsVertex(start)) {
        return {};
    }

    std::vector<Vertex> result;
    std::unordered_set<Vertex> visited;
    std::queue<Vertex> q;

    visited.insert(start);
    q.push(start);

    while (!q.empty()) {
        Vertex cur = q.front();
        q.pop();

        result.push_back(cur);

        for (const Vertex& next : neighbors(cur)) {
            if (visited.insert(next).second) {
                q.push(next);
            }
        }
    }

    return result;
}

std::vector<Graph::Vertex> Graph::dfs(const Vertex& start) const {
    if (!containsVertex(start)) {
        return {};
    }

    std::vector<Vertex> result;
    std::unordered_set<Vertex> visited;
    std::stack<Vertex> s;

    s.push(start);

    while (!s.empty()) {
        Vertex cur = s.top();
        s.pop();

        if (!visited.insert(cur).second) {
            continue;
        }

        result.push_back(cur);

        std::vector<Vertex> next = neighbors(cur);

        for (int i = static_cast<int>(next.size())-1; i>=0; i--) {
            if (visited.find(next[i])==visited.end()) {
                s.push(next[i]);
            }
        }
    }

    return result;
}

bool Graph::hasPath(const Vertex& from, const Vertex& to) const {
    if (!containsVertex(from) || !containsVertex(to)) {
        return false;
    }

    if (from==to) {
        return true;
    }

    std::unordered_set<Vertex> visited;
    std::queue<Vertex> q;

    visited.insert(from);
    q.push(from);

    while (!q.empty()) {
        Vertex cur = q.front();
        q.pop();

        for (const Vertex& next : neighbors(cur)) {
            if (next==to) {
                return true;
            }

            if (visited.insert(next).second) {
                q.push(next);
            }
        }
    }

    return false;
}

std::vector<Graph::Vertex> Graph::shortestPath(const Vertex& from, const Vertex& to) const {
    if (!containsVertex(from) || !containsVertex(to)) {
        return {};
    }

    const int INF = std::numeric_limits<int>::max();

    std::unordered_map<Vertex, int> dist;
    std::unordered_map<Vertex, Vertex> prev;

    for (const Vertex& cur : vertices()) {
        dist[cur] = INF;
    }

    dist[from] = 0;

    using Node = std::pair<int, Vertex>;
    std::priority_queue<Node, std::vector<Node>, std::greater<Node>> pq;

    pq.push({0, from});

    while (!pq.empty()) {
        int curDist = pq.top().first;
        Vertex cur = pq.top().second;
        pq.pop();

        if (curDist>dist[cur]) {
            continue;
        }

        if (cur==to) {
            break;
        }

        for (const auto& [next, weight] : adjacency_.at(cur)) {
            if (weight<0) {
                throw std::invalid_argument("Dijkstra requires nonnegative edge weights");
            }

            if (dist[cur]!=INF && dist[cur]+weight<dist[next]) {
                dist[next] = dist[cur]+weight;
                prev[next] = cur;
                pq.push({dist[next], next});
            }
        }
    }

    if (dist[to]==INF) {
        return {};
    }

    std::vector<Vertex> result;
    Vertex cur = to;

    while (cur!=from) {
        result.push_back(cur);
        cur = prev.at(cur);
    }

    result.push_back(from);
    std::reverse(result.begin(), result.end());

    return result;
}

std::vector<Graph::Vertex> Graph::dfsVisit(const Vertex& vertex, std::unordered_map<Vertex, bool>& visited) const {
    std::vector<Vertex> result;
    std::stack<Vertex> s;

    s.push(vertex);

    while (!s.empty()) {
        Vertex cur = s.top();
        s.pop();

        if (visited[cur]) {
            continue;
        }

        visited[cur] = true;
        result.push_back(cur);

        std::vector<Vertex> next = neighbors(cur);

        for (int i = static_cast<int>(next.size())-1; i>=0; i--) {
            if (!visited[next[i]]) {
                s.push(next[i]);
            }
        }
    }

    return result;
}

std::vector<std::vector<Graph::Vertex>> Graph::stronglyConnectedComponents() const {
    std::unordered_map<Vertex, bool> visited;
    std::stack<Vertex> order;

    for (const Vertex& cur : vertices()) {
        visited[cur] = false;
    }

    // First DFS: determine finishing order.
    for (const Vertex& cur : vertices()) {
        if (visited[cur]) {
            continue;
        }

        std::stack<std::pair<Vertex, bool>> s;
        s.push({cur, false});

        while (!s.empty()) {
            Vertex vertex = s.top().first;
            bool processed = s.top().second;
            s.pop();

            if (processed) {
                order.push(vertex);
                continue;
            }

            if (visited[vertex]) {
                continue;
            }

            visited[vertex] = true;
            s.push({vertex, true});

            std::vector<Vertex> next = neighbors(vertex);

            for (int i = static_cast<int>(next.size())-1; i>=0; i--) {
                if (!visited[next[i]]) {
                    s.push({next[i], false});
                }
            }
        }
    }

    // Second DFS: traverse the transposed graph.
    Graph reversed = transpose();

    for (const Vertex& cur : vertices()) {
        visited[cur] = false;
    }

    std::vector<std::vector<Vertex>> result;

    while (!order.empty()) {
        Vertex cur = order.top();
        order.pop();

        if (visited[cur]) {
            continue;
        }

        std::vector<Vertex> component = reversed.dfsVisit(cur, visited);
        std::sort(component.begin(), component.end());

        result.push_back(component);
    }

    return result;
}

bool Graph::isStronglyConnected() const {
    if (empty()) {
        return true;
    }

    return stronglyConnectedComponents().size()==1;
}

std::vector<Graph::Vertex> Graph::topologicalOrder() const {
    std::unordered_map<Vertex, std::size_t> inDegrees;
    std::queue<Vertex> q;

    for (const Vertex& cur : vertices()) {
        inDegrees[cur] = inDegree(cur);

        if (inDegrees[cur]==0) {
            q.push(cur);
        }
    }

    std::vector<Vertex> result;

    while (!q.empty()) {
        Vertex cur = q.front();
        q.pop();

        result.push_back(cur);

        for (const Vertex& next : neighbors(cur)) {
            inDegrees[next]--;

            if (inDegrees[next]==0) {
                q.push(next);
            }
        }
    }

    if (result.size()!=vertexCount()) {
        return {};
    }

    return result;
}

Graph Graph::transpose() const {
    Graph result;

    for (const Vertex& cur : vertices()) {
        result.addVertex(cur);
    }

    for (const auto& [from, neighbors] : adjacency_) {
        for (const auto& [to, weight] : neighbors) {
            result.addEdge(to, from, weight);
        }
    }

    return result;
}
