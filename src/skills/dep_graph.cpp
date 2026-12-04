// src/skills/dep_graph.cpp — YOU IMPLEMENT. Spec §6.2.

#include "skills/dep_graph.h"

bool DepGraph::add_node(const std::string& name) {
    if (requires_.find(name) != requires_.end()) { return false; }
    requires_[name] = std::vector<std::string>{};
    //(void)name;
    return true;
}

bool DepGraph::add_edge(const std::string& from, const std::string& to) {
    auto found =requires_.find(from);
    if (found == requires_.end()) { return false; }
    for (const std::string& exists : found->second)
        if (exists==to) { return false; }
    found->second.push_back(to);
    required_by_[to].push_back(from);
    // done
    //(void) from;
    //(void) to;
    return true;
}

bool DepGraph::has_node(const std::string& name) const {
    // done
    return requires_.find(name) != requires_.end();
    //(void)name;
    //return false;
}

std::size_t DepGraph::node_count() const noexcept {
    // done
    return requires_.size();;
}

const std::vector<std::string>& DepGraph::requirements(const std::string& name) const {
    // done: return the stored list; for an unknown name return a reference
    // to an empty vector that outlives the call (e.g. a function-local
    // static const).
    //(void)name;
    static const std::vector<std::string> kNone;
    auto found = requires_.find(name);
    if (found == requires_.end()) { return kNone; }
    return found->second;
}

bool DepGraph::dfs(const std::string& node,
                    std::unordered_map<std::string, int>& color,
                    std::vector<std::string>& path,
                    std::vector<std::string>* out, std::string* error) const {
    color[node] =1;
    path.push_back(node);
    for (const std::string& req : requirements(node)) {
    if (!has_node(req)) {
        *error = "missing: " + req + " (required by " + node + ")";
        return false;
        }
    auto cit = color.find(req);
    int c =(cit == color.end()) ? 0 : cit->second;
    if (c == 1) {
        std::string msg = "cycle: ";
        auto start = std::find(path.begin(), path.end(), req);
        for (auto i = start; i != path.end(); ++i) {
            msg += *i;
            msg += " -> ";
        }
        msg += req;
        *error = msg;
        return false;
    }
    if (c ==0) {
        if (!dfs(req, color, path, out, error)) return false;
    }
    }
    path.pop_back();
    color[node] = 2;
    out->push_back(node);
    return true;
}

bool DepGraph::order_from(const std::string& root, std::vector<std::string>* out,
                          std::string* error) const {
    if (!has_node(root)) {
        *error = "unknown: " + root;
        return false;
    }
    out->clear();
    std::unordered_map<std::string, int> color;
    std::vector<std::string> path;
    return dfs(root, color, path, out, error);
    // done: DFS with three colors (white / gray = on the current path /
    // black = finished). Spec §6.2 gives the exact error strings, and
    // Appendix D traces the diamond.
    // Clues:
    //  * Keep a vector<string> path of the gray nodes: push_back when a node
    //    turns gray, pop_back when it turns black. When an edge reaches a
    //    gray node x, the cycle is the part of path from x to the end, then
    //    x again. Check yourself with a>b, a>c, c>a: the answer is
    //    "cycle: a -> c -> a" (b is already finished and must not appear).
    //  * Append a node to *out when it turns BLACK (after its requirements),
    //    never when it turns gray.
    //  * Order of checks for each edge: missing node, then gray (cycle),
    //    then white (visit). Black: skip, that is not a cycle.
    //  * Separators are exactly " -> " (space, dash, greater-than, space).
    //(void)root;
    //(void)out;
    //*error = "not implemented";
    //return false;
}

std::vector<std::string> DepGraph::dependents(const std::string& name) const {
    std::vector<std::string> out;
    std::unordered_set<std::string> seen;
    seen.insert(name);
    std::vector<std::string> level{name};
    while (!level.empty()) {
        std::vector<std::string> next;
        for (const std::string& cur : level) {
            auto found = required_by_.find(cur);
            if (found == required_by_.end()) continue;
            for (const std::string& dep : found->second) {
                if (seen.insert(dep).second) next.push_back(dep);
            }
        }
        std::sort(next.begin(), next.end());
        out.insert(out.end(), next.begin(), next.end());
        level = std::move(next);
    }
    // done: BFS over the reversed edges.
    // Clues:
    //  * Mark `name` itself as seen before you start, so a cycle can't add
    //    it to the result.
    //  * The order is by (distance, name). Easiest: sort each BFS level
    //    alphabetically before appending it. Sorting the whole result by
    //    name alone loses the nearest-first order.
    //  * std::queue<std::pair<std::string, int>> (node, distance) works, or
    //    process one level (a vector) at a time.
    //(void)name;
    return out;
}
//done