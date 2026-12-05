// Q4(c) Course planner using Kahn's topological sort.
// Name: ______________   Reg No: ______________
// Build: g++ -std=c++17 -Wall -Wextra -fsanitize=address,undefined q4_planner.cpp -o q4_planner
// Run  : ./q4_planner courses.txt
// Input: one course per line  CODE|Title|PRE1,PRE2   (lines starting with # are comments)
// Exit codes: 0 plan printed, 1 bad input/file, 2 no valid order (cycle).
#include <algorithm>
#include <fstream>
#include <iostream>
#include <queue>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

struct Course { std::string code, title; std::vector<std::string> prereqs; };

static std::string trim(const std::string& s) {
    std::size_t a = s.find_first_not_of(" \t\r\n"), b = s.find_last_not_of(" \t\r\n");
    return a == std::string::npos ? "" : s.substr(a, b - a + 1);
}

// Returns false (with a message) on unreadable file or malformed content.
static bool readCourses(const std::string& path, std::vector<Course>& out, std::string& err) {
    std::ifstream in(path);
    if (!in) { err = "cannot open file '" + path + "'"; return false; }
    std::string line;
    int lineNo = 0;
    while (std::getline(in, line)) {
        ++lineNo;
        line = trim(line);
        if (line.empty() || line[0] == '#') continue;
        std::vector<std::string> parts;
        std::stringstream ss(line);
        std::string piece;
        while (std::getline(ss, piece, '|')) parts.push_back(trim(piece));
        if (!line.empty() && line.back() == '|') parts.push_back("");   // trailing empty field
        if (parts.size() < 2 || parts[0].empty()) {
            err = "line " + std::to_string(lineNo) + ": expected CODE|Title|PREREQS"; return false;
        }
        Course c{parts[0], parts[1], {}};
        if (parts.size() >= 3) {
            std::stringstream ps(parts[2]);
            while (std::getline(ps, piece, ',')) { piece = trim(piece); if (!piece.empty()) c.prereqs.push_back(piece); }
        }
        out.push_back(c);
    }
    return true;
}

int main(int argc, char** argv) {
    std::string path = argc > 1 ? argv[1] : "courses.txt";
    std::vector<Course> courses;
    std::string err;
    if (!readCourses(path, courses, err)) { std::cerr << "ERROR: " << err << "\n"; return 1; }
    if (courses.empty()) { std::cout << "No courses in the file - nothing to plan.\n"; return 0; }

    const int n = static_cast<int>(courses.size());
    std::unordered_map<std::string, int> index;
    for (int i = 0; i < n; ++i)
        if (!index.emplace(courses[i].code, i).second) {
            std::cerr << "ERROR: course " << courses[i].code << " is listed twice\n"; return 1;
        }

    // Edge prerequisite -> course. Because the OUTER loop follows table order,
    // each adjacency list ends up in table order, as the paper requires.
    std::vector<std::vector<int>> adj(n);
    std::vector<int> indeg(n, 0);
    int edges = 0;
    for (int c = 0; c < n; ++c)
        for (const std::string& p : courses[c].prereqs) {
            auto it = index.find(p);
            if (it == index.end()) {
                std::cerr << "ERROR: " << courses[c].code << " requires unknown course '" << p << "'\n"; return 1;
            }
            int u = it->second;
            if (std::find(adj[u].begin(), adj[u].end(), c) != adj[u].end()) continue;   // ignore duplicate edge
            adj[u].push_back(c); ++indeg[c]; ++edges;
        }

    std::cout << "Vertices: " << n << "   Edges: " << edges << "\nAdjacency list (course -> courses that need it):\n";
    for (int u = 0; u < n; ++u) {
        std::cout << "  " << courses[u].code << " ->";
        if (adj[u].empty()) std::cout << " (none)";
        for (int v : adj[u]) std::cout << " " << courses[v].code;
        std::cout << "\n";
    }

    // ---- Kahn's algorithm: O(V + E) ----
    std::vector<int> remaining = indeg, semester(n, 1), order;
    std::queue<int> q;
    for (int i = 0; i < n; ++i) if (remaining[i] == 0) q.push(i);   // table order
    while (!q.empty()) {
        int u = q.front(); q.pop();
        order.push_back(u);
        for (int v : adj[u]) {
            semester[v] = std::max(semester[v], semester[u] + 1);   // longest chain of prerequisites
            if (--remaining[v] == 0) q.push(v);
        }
    }

    if (static_cast<int>(order.size()) != n) {                       // cycle detected
        std::cout << "\nNO VALID COURSE ORDER EXISTS: the prerequisites contain a cycle.\n"
                  << "Only " << order.size() << " of " << n << " courses could be ordered; no plan is printed.\n"
                  << "Courses that can never be taken (in or behind the cycle):";
        for (int i = 0; i < n; ++i) if (remaining[i] > 0) std::cout << " " << courses[i].code;
        std::cout << "\n";
        return 2;
    }

    std::cout << "\nValid course order:\n  ";
    for (std::size_t i = 0; i < order.size(); ++i) std::cout << (i ? ", " : "") << courses[order[i]].code;
    std::cout << "\n\nEarliest semester for each course:\n";
    int last = 0;
    for (int u : order) {
        std::cout << "  " << courses[u].code << "  semester " << semester[u] << "   (" << courses[u].title << ")\n";
        last = std::max(last, semester[u]);
    }
    std::cout << "Minimum number of semesters: " << last << "\n";
    return 0;
}
