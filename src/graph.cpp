#include "project/graph.h"

#include <algorithm>
#include <queue>
#include <stack>
#include <unordered_set>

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
    if (adjacency_.find(vertex) != adjacency_.end()) return false;
    adjacency_.insert({vertex, {}});
    return true;
    //throw std::logic_error("Student implementation required: addVertex");
}

bool Graph::addEdge(const Vertex& from, const Vertex& to, int weight) {
    auto fi = adjacency_.find(from);
    auto ti = adjacency_.find(to);
    if (fi == adjacency_.end()) return false; //check existing vertices
    if (weights_.find({from, to}) != weights_.end()) return false; //check existing edge
    if (ti == adjacency_.end()) adjacency_[to] = {}; //create new node if destination not found
    fi->second.push_back(to);
    weights_.insert({{from, to}, weight});
    return true;
    //throw std::logic_error("Student implementation required: addEdge");
}

bool Graph::removeVertex(const Vertex& vertex) {
    auto it = adjacency_.find(vertex);
    if (it == adjacency_.end()) return false;
    for (auto i : adjacency_) {
        if (i.first == vertex) continue;
        removeEdge(vertex, i.first);
        removeEdge(i.first, vertex);
    } adjacency_.erase(it);
    return true;
    //throw std::logic_error("Student implementation required: removeVertex");
}

bool Graph::removeEdge(const Vertex& from, const Vertex& to) {
    auto it = weights_.find({from, to});
    if (it == weights_.end()) return false;
    weights_.erase(it);
    auto& adjList = adjacency_.find(from)->second;
    for (auto i = adjList.begin(); i != adjList.end(); i++) {
        if (*i == to) {adjList.erase(i); break;}
    } return true;
    //throw std::logic_error("Student implementation required: removeEdge");
}

bool Graph::containsVertex(const Vertex& vertex) const {
    return (adjacency_.find(vertex) != adjacency_.end());
    //throw std::logic_error("Student implementation required: containsVertex");
}

bool Graph::containsEdge(const Vertex& from, const Vertex& to) const {
    return (weights_.find({from,to}) != weights_.end());
    //throw std::logic_error("Student implementation required: containsEdge");
}

std::vector<Graph::Vertex> Graph::neighbors(const Vertex& vertex) const {
    auto it = adjacency_.find(vertex);
    if (it == adjacency_.end()) return {};
    std::vector<Graph::Vertex> adj = it->second; //out neighbors only
    /* collect in neighbors
    for (auto i = weights_.begin(); i != weights_.end(); i++) {
        if (i->first.second == vertex) {
            bool found = false;
            for (auto ex : adj) {
                if (ex == i->first.first) found = true; break;
            } if (!found) adj.push_back(i->first.first);
        }
    } */
    return adj;
    //throw std::logic_error("Student implementation required: neighbors");
}

int Graph::weight(const Vertex& from, const Vertex& to) const {
    auto it = weights_.find({from, to});
    return (it == weights_.end()) ? 0 : it->second;
    //throw std::logic_error("Student implementation required: weight");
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
        for (const auto& to : neighbors) {
            result.emplace_back(from, to);
        }
    }
    std::sort(result.begin(), result.end());
    return result;
}

std::vector<Graph::Vertex> Graph::bfs(const Vertex& start) const {
    std::vector<Graph::Vertex> visits;
    auto it = adjacency_.find(start);
    if (it == adjacency_.end()) return {}; //start not found
    std::vector<Graph::Vertex> queue = {start};
    std::unordered_map<Graph::Vertex, int> visited = {{start, 0}};
    while (!queue.empty()) {
        it = adjacency_.find(queue.front());
        for (Graph::Vertex e : it->second) {
            if (visited.find(e) != visited.end()) continue; //skip if visited
            visits.push_back(e); 
            queue.push_back(e);
            visited[e] = 0;
        } queue.erase(queue.begin());
    } return visits; //WARNING: no continuity in disconnected graph
    //throw std::logic_error("Student implementation required: bfs");
}

std::vector<Graph::Vertex> Graph::dfs(const Vertex& start) const {
    std::vector<Graph::Vertex> visits;
    if (adjacency_.find(start) == adjacency_.end()) return {}; //start not found
    std::unordered_map<Graph::Vertex, int> visited;
    std::vector<Graph::Vertex> IV = {start};
    // stack for simulating recursion but flattened to function scope for internal visited tracking 
    std::vector<std::pair<std::vector<Graph::Vertex>, int>> globalStack = {{IV, 0}};
    while (!globalStack.empty()) {
        auto& it = globalStack.back().second;
        auto cur = globalStack.back().first.begin() + it;
        if (cur == globalStack.back().first.end()) globalStack.pop_back();
        else { if (visited.find(*cur) == visited.end()) { //only add node and out-neighbors if not visited
                visits.push_back(*cur);
                visited[*cur] = 0;
                globalStack.push_back({adjacency_.find(*cur)->second, 0});
        } it++; } //progress the iterator
    } return visits; //WARNING: no continuity in disconnected graph
    //throw std::logic_error("Student implementation required: dfs");
}

bool Graph::hasPath(const Vertex& from, const Vertex& to) const {
    if (!containsVertex(from) || !containsVertex(to)) return false;
    std::vector<Graph::Vertex> visits = bfs(from);
    for (auto e : visits) {
        if (e == to) return true;
    } return false;
    //throw std::logic_error("Student implementation required: hasPath");
}

std::vector<Graph::Vertex> Graph::shortestPath(const Vertex& from, const Vertex& to) const {
    if (!hasPath(from, to)) return {};
    //dijkstra-ish
    std::vector<std::pair<std::vector<Graph::Vertex>, int>> distances = {{{from}, 0}};
    std::unordered_map<Graph::Vertex, bool> visited = {{from, true}};
    std::pair<std::vector<Graph::Vertex>, int> shortest = {{}, 999999}; //set to +inf
    int dist = 0;
    std::vector<std::vector<Graph::Vertex>> queue = {{from}};
    while (!queue.empty()) {
        std::vector<Graph::Vertex> cur = queue.front();
        queue.erase(queue.begin());
        std::vector<Graph::Vertex> path = cur;
        for (auto e : adjacency_.find(cur.back())->second) {
            path.push_back(e);
            auto it = distances.end();
            while (it != distances.begin()) { // should be among the most recent if exists, so iterate backward
                it--;
                if (it->first == cur) break;
            }
            if (it != distances.begin() || distances[0].first == cur) { // only exists if path still shorter than shortest
                if (weights_.find({cur.back(), e}) == weights_.end()) {throw std::logic_error("weight out of range");}
                else {dist = weights_.find({cur.back(), e})->second + it->second;}
                if (dist < shortest.second) { //do not waste space on paths longer than shortest
                    distances.push_back({path, dist}); 
                } if (e == to) { //found a path
                    if (shortest.first.empty() || dist < shortest.second) shortest = {path, dist};
                }
                if (visited.find(cur.back()) != visited.end()) { //loop prevention
                    visited.insert({cur.back(), true});
                    queue.push_back(path);
                }
            }  path.pop_back(); //reuse of path
        }
    } return shortest.first;
    //throw std::logic_error("Student implementation required: shortestPath");
}
