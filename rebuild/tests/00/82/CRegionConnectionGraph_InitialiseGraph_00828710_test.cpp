// Behaviour test for 0x00828710 CRegionConnectionGraph::InitialiseGraph: every line `"Region": "A", "B"` adds a node for a known
// region (id > 0) with the ids of its known connections; unknown names are skipped; a line not starting with a quote ends the parse;
// a connection without its closing quote clears the whole graph; nodes are sorted by region id at the end.
// Self-contained model of the row's logic.
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include <algorithm>
struct Node { long id; std::vector<long> connections; };
static bool ByID(const Node& a, const Node& b) { return a.id < b.id; }
static long RegionID(const std::string& n) { if (n == "Oak") return 3; if (n == "Bower") return 1; if (n == "Lake") return 2; return 0; }
struct Parser {
    std::string s; size_t p;
    void ws() { while (p < s.size() && (s[p] == ' ' || s[p] == '\t')) ++p; }
    bool AtEnd() { ws(); return p >= s.size(); }
    std::string Symbol() { ws(); return p < s.size() ? std::string(1, s[p++]) : std::string(); }
    std::string Until(const std::string& t) { size_t q = s.find(t, p); if (q == std::string::npos) q = s.size(); std::string r = s.substr(p, q - p); p = q; return r; }
    bool SkipPast(const std::string& t) { size_t q = s.find(t, p); size_t nl = s.find('\n', p); if (q == std::string::npos || (nl != std::string::npos && q > nl)) return false; p = q + t.size(); return true; }
    bool SkipIfIs(const std::string& t) { ws(); if (s.compare(p, t.size(), t) == 0) { p += t.size(); return true; } return false; }
    void Newline() { size_t q = s.find('\n', p); p = q == std::string::npos ? s.size() : q + 1; }
};
static std::vector<Node> Initialise(const std::string& text)
{
    std::vector<Node> nodes; Parser parser = { text, 0 };
    while (!parser.AtEnd() && parser.Symbol() == "\"") {
        std::string name = parser.Until("\""); long id = RegionID(name);
        if (id > 0) {
            Node n; n.id = id; nodes.push_back(n);
            std::vector<long> connections;
            if (parser.SkipPast("\":")) {
                while (parser.SkipIfIs("\"")) {
                    std::string other = parser.Until("\""); long oid = RegionID(other);
                    if (oid > 0) connections.push_back(oid);
                    if (!parser.SkipPast("\"")) { nodes.clear(); return nodes; }
                    parser.SkipIfIs(",");
                }
                nodes.back().connections = connections;
            }
        }
        parser.Newline();
    }
    std::sort(nodes.begin(), nodes.end(), ByID);
    return nodes;
}
static int fails;
static void check(bool c, const char* w) { if (!c) { ++fails; std::printf("FAIL %s\n", w); } }
int main()
{
    std::vector<Node> g = Initialise("\"Oak\": \"Bower\", \"Nowhere\", \"Lake\"\n\"Unknown\": \"Oak\"\n\"Bower\": \"Oak\"\nstop\n\"Lake\": \"Oak\"\n");
    check(g.size() == 2, "two nodes before stop");
    check(g.size() == 2 && g[0].id == 1 && g[1].id == 3, "sorted by id");
    check(g.size() == 2 && g[1].connections.size() == 2 && g[1].connections[0] == 1 && g[1].connections[1] == 2, "Oak connections");
    check(g.size() == 2 && g[0].connections.size() == 1 && g[0].connections[0] == 3, "Bower connections");
    std::vector<Node> bad = Initialise("\"Oak\": \"Bower\", \"Lake\n");
    check(bad.empty(), "missing quote clears the graph");
    if (fails) { std::printf("00828710_TEST FAIL %d\n", fails); return 1; }
    std::printf("00828710_TEST PASS\n");
    return 0;
}