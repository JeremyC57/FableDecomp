// Behaviour test for CNavigatorManager::OutputWorld @ 0x00A15890: a flood fill from the node under a position, writing nav.data (the
// FablePathVisualiser path first, then nav.data): a header line, then each reachable node once with its covering square and a type --
// 4 switchable, 0 / 2 / 3 by preferability cost (0 / 0x80 / other; the start node's "other" case reads the cost a second time),
// 1 blocked (copied and still expanded), 5 a blocked edge cell (GetNextNeighbour's shared blocked node: copied, recorded as visited,
// not expanded). Every blocked copy is deleted at the end. The body is the row's, over stand-ins for the node classes, a 3x2 grid
// GetNodeAt / GetNextNeighbour (four directions, first-neighbour position checked) and a captured fopen / fprintf / fclose.
#include <stdio.h>
#include <stdarg.h>
#include <string.h>
#include <math.h>
#include <vector>
#include <algorithm>

static const float DELTA_NOTIONAL_ZERO = 1e-4f;
class C2DVector { public:
    float X, Y;
    C2DVector() { }
    C2DVector(float x, float y) : X(x), Y(y) { }
    bool operator==(const C2DVector& v) const { return fabs(X - v.X) <= DELTA_NOTIONAL_ZERO && fabs(Y - v.Y) <= DELTA_NOTIONAL_ZERO; }
};
class C2DBoxF { public: float TLX, TLY, BRX, BRY; };
static int g_cost_calls, g_live, g_copies, g_blocked_returns, g_bad_first, g_fopen_tries, g_closed_ok;
class CANavQuadTreeNode { public:
    C2DVector Position;
    bool Blocked, Switchable, IsCopy;
    unsigned char Cost;
    CANavQuadTreeNode() : Position(0.0f, 0.0f), Blocked(false), Switchable(false), IsCopy(false), Cost(0) { }
    virtual ~CANavQuadTreeNode() { }
    virtual unsigned char GetPreferabilityCost() const { ++g_cost_calls; return Cost; }
    virtual bool IsSwitchable() const { return Switchable; }
    bool IsNavigable() const { return !Blocked; }
    const C2DVector& GetPosition() const { return Position; }
    C2DBoxF GetAreaCovering() const
    {
        C2DBoxF box = { Position.X - 0.5f, Position.Y - 0.5f, Position.X + 0.5f, Position.Y + 0.5f };
        return box;
    }
    bool operator==(const CANavQuadTreeNode& node) const { return Position == node.Position; }
};
class CNavBlockedQuadTreeNode : public CANavQuadTreeNode { public:
    CNavBlockedQuadTreeNode() { }
    CNavBlockedQuadTreeNode(const CNavBlockedQuadTreeNode& node) : CANavQuadTreeNode(node) { IsCopy = true; ++g_live; ++g_copies; }
    ~CNavBlockedQuadTreeNode() { if (IsCopy) --g_live; }
};
template<class From, class To> To GFDebugPDynamicCast(From value, To) { return static_cast<To>(value); }

static const int GW = 3, GH = 2;
static CNavBlockedQuadTreeNode g_grid[GH][GW];
static CNavBlockedQuadTreeNode g_edge;
class CNavigatorManager { public:
    int Dir;
    C2DVector FirstSeen;
    const CANavQuadTreeNode* GetNodeAt(const C2DVector& pos, unsigned char) const
    {
        int x = (int)pos.X, y = (int)pos.Y;
        if (x < 0 || y < 0 || x >= GW || y >= GH)
            return NULL;
        return &g_grid[y][x];
    }
    const CANavQuadTreeNode* GetNextNeighbour(const CANavQuadTreeNode& node, const CANavQuadTreeNode* previous,
                                              const C2DVector& position, bool* blocked)
    {
        static const int dx[4] = { 1, 0, -1, 0 }, dy[4] = { 0, 1, 0, -1 };
        if (previous == NULL)
            Dir = 0;
        else {
            if (!(position == FirstSeen))
                ++g_bad_first;
            ++Dir;
        }
        if (Dir == 4)
            return NULL;
        int x = (int)node.Position.X + dx[Dir], y = (int)node.Position.Y + dy[Dir];
        const CANavQuadTreeNode* next;
        if (x < 0 || y < 0 || x >= GW || y >= GH) {
            g_edge.Position = C2DVector((float)x, (float)y);
            g_edge.Blocked = true;
            next = &g_edge;
            *blocked = true;
        } else {
            next = &g_grid[y][x];
            *blocked = false;
        }
        if (next->Blocked && !next->Switchable)
            ++g_blocked_returns;
        if (Dir == 0)
            FirstSeen = next->Position;
        return next;
    }
    void OutputWorld(const C2DVector& pos, unsigned char nav_layer);
};

struct FakeFile { int lines; int types[8][8]; int closed; };
static FakeFile g_file;
static FILE* test_fopen(const char* name, const char* mode)
{
    ++g_fopen_tries;
    if (strcmp(mode, "wt") != 0 || strcmp(name, "nav.data") != 0)
        return NULL;
    return (FILE*)&g_file;
}
static int test_fprintf(FILE* file, const char* format, ...)
{
    FakeFile* f = (FakeFile*)file;
    char line[512];
    va_list args;
    va_start(args, format);
    vsprintf(line, format, args);
    va_end(args);
    if (f->lines++ == 0)
        return strcmp(line, "0.0, 0.0, 0.0, 0.0\n") == 0 ? 0 : (f->closed = -100);
    float c[8];
    int type;
    if (sscanf(line, "%f, %f, %f, %f, %f, %f, %f, %f, %d", &c[0], &c[1], &c[2], &c[3], &c[4], &c[5], &c[6], &c[7], &type) != 9)
        return f->closed = -100;
    if (c[0] != c[6] || c[1] != c[3] || c[2] != c[4] || c[5] != c[7] || c[2] - c[0] != 1.0f || c[5] - c[1] != 1.0f)
        return f->closed = -100;
    int x = (int)floor(c[0] + 0.5f) + 1, y = (int)floor(c[1] + 0.5f) + 1;   // the cell, offset by one for the edge ring
    if (f->types[y][x] != -1)
        f->closed = -100;                                                     // a cell written twice
    f->types[y][x] = type;
    return 0;
}
static int test_fclose(FILE* file) { ((FakeFile*)file)->closed++; return 0; }
#define fopen test_fopen
#define fprintf test_fprintf
#define fclose test_fclose

class IsSameNavQuadTreeNode { public:
    const CANavQuadTreeNode* Node;
    IsSameNavQuadTreeNode(const CANavQuadTreeNode* node) : Node(node) { }
    bool operator()(const CANavQuadTreeNode* node) const { return *Node == *node; }
};

void CNavigatorManager::OutputWorld(const C2DVector& pos, unsigned char nav_layer)
{
    std::vector<const CANavQuadTreeNode*> open_list;
    std::vector<C2DVector> closed_list;
    std::vector<CNavBlockedQuadTreeNode*> blocked_list;
    const CANavQuadTreeNode* start_node = GetNodeAt(pos, nav_layer);
    if (start_node == NULL)
        return;
    FILE* file = fopen("C:\\Documents and Settings\\mducker\\My Documents\\Visual Studio Projects\\FablePathVisualiser\\nav.data", "wt");
    if (file == NULL)
        file = fopen("nav.data", "wt");
    if (file == NULL)
        return;
    fprintf(file, "0.0, 0.0, 0.0, 0.0\n");
    if (start_node->IsSwitchable()) {
        C2DBoxF box = start_node->GetAreaCovering();
        fprintf(file, "%f, %f, %f, %f, %f, %f, %f, %f, %d\n", box.TLX, box.TLY, box.BRX, box.TLY, box.BRX, box.BRY, box.TLX, box.BRY, 4);
        open_list.push_back(start_node);
    } else if (start_node->IsNavigable()) {
        C2DBoxF box = start_node->GetAreaCovering();
        switch (start_node->GetPreferabilityCost()) {
        case 0:
            fprintf(file, "%f, %f, %f, %f, %f, %f, %f, %f, %d\n", box.TLX, box.TLY, box.BRX, box.TLY, box.BRX, box.BRY, box.TLX, box.BRY, 0);
            break;
        case 0x80:
            fprintf(file, "%f, %f, %f, %f, %f, %f, %f, %f, %d\n", box.TLX, box.TLY, box.BRX, box.TLY, box.BRX, box.BRY, box.TLX, box.BRY, 2);
            break;
        default:
            if (start_node->GetPreferabilityCost() != 0x40) {
                // Inferred (see the header): FableWin reports the unexpected cost here in the debug build only.
            }
            fprintf(file, "%f, %f, %f, %f, %f, %f, %f, %f, %d\n", box.TLX, box.TLY, box.BRX, box.TLY, box.BRX, box.BRY, box.TLX, box.BRY, 3);
            break;
        }
        open_list.push_back(start_node);
    } else {
        C2DBoxF box = start_node->GetAreaCovering();
        fprintf(file, "%f, %f, %f, %f, %f, %f, %f, %f, %d\n", box.TLX, box.TLY, box.BRX, box.TLY, box.BRX, box.BRY, box.TLX, box.BRY, 1);
        const CNavBlockedQuadTreeNode* blocked_neighbour = GFDebugPDynamicCast(start_node, (const CNavBlockedQuadTreeNode*)0);
        CNavBlockedQuadTreeNode* blocked_node = new CNavBlockedQuadTreeNode(*blocked_neighbour);
        blocked_list.push_back(blocked_node);
        open_list.push_back(blocked_node);
    }
    while (open_list.size()) {
        const CANavQuadTreeNode* nearest_node = open_list.back();
        closed_list.push_back(nearest_node->GetPosition());
        open_list.pop_back();
        const CANavQuadTreeNode* current_neighbour = NULL;
        C2DVector first_neighbour;
        bool first_time = true;
        bool null_node = false;
        while ((current_neighbour = GetNextNeighbour(*nearest_node, current_neighbour, first_neighbour, &null_node)) != NULL) {
            if (first_time) {
                first_time = false;
                first_neighbour = current_neighbour->GetPosition();
            }
            if (!(current_neighbour->IsNavigable() || current_neighbour->IsSwitchable())) {
                const CNavBlockedQuadTreeNode* blocked_neighbour = GFDebugPDynamicCast(current_neighbour, (const CNavBlockedQuadTreeNode*)0);
                CNavBlockedQuadTreeNode* blocked_node = new CNavBlockedQuadTreeNode(*blocked_neighbour);
                current_neighbour = blocked_node;
                blocked_list.push_back(blocked_node);
            }
            if (std::find(closed_list.begin(), closed_list.end(), current_neighbour->GetPosition()) == closed_list.end()
                && std::find_if(open_list.begin(), open_list.end(), IsSameNavQuadTreeNode(current_neighbour)) == open_list.end()) {
                if (current_neighbour->IsSwitchable()) {
                    C2DBoxF box = current_neighbour->GetAreaCovering();
                    fprintf(file, "%f, %f, %f, %f, %f, %f, %f, %f, %d\n", box.TLX, box.TLY, box.BRX, box.TLY, box.BRX, box.BRY, box.TLX, box.BRY, 4);
                    open_list.push_back(current_neighbour);
                } else if (current_neighbour->IsNavigable()) {
                    C2DBoxF box = current_neighbour->GetAreaCovering();
                    switch (current_neighbour->GetPreferabilityCost()) {
                    case 0:
                        fprintf(file, "%f, %f, %f, %f, %f, %f, %f, %f, %d\n", box.TLX, box.TLY, box.BRX, box.TLY, box.BRX, box.BRY, box.TLX, box.BRY, 0);
                        break;
                    case 0x80:
                        fprintf(file, "%f, %f, %f, %f, %f, %f, %f, %f, %d\n", box.TLX, box.TLY, box.BRX, box.TLY, box.BRX, box.BRY, box.TLX, box.BRY, 2);
                        break;
                    default:
                        fprintf(file, "%f, %f, %f, %f, %f, %f, %f, %f, %d\n", box.TLX, box.TLY, box.BRX, box.TLY, box.BRX, box.BRY, box.TLX, box.BRY, 3);
                        break;
                    }
                    open_list.push_back(current_neighbour);
                } else if (null_node) {
                    C2DBoxF box = current_neighbour->GetAreaCovering();
                    fprintf(file, "%f, %f, %f, %f, %f, %f, %f, %f, %d\n", box.TLX, box.TLY, box.BRX, box.TLY, box.BRX, box.BRY, box.TLX, box.BRY, 5);
                    closed_list.push_back(current_neighbour->GetPosition());
                } else {
                    C2DBoxF box = current_neighbour->GetAreaCovering();
                    fprintf(file, "%f, %f, %f, %f, %f, %f, %f, %f, %d\n", box.TLX, box.TLY, box.BRX, box.TLY, box.BRX, box.BRY, box.TLX, box.BRY, 1);
                    open_list.push_back(current_neighbour);
                }
            }
        }
    }
    if (file)
        fclose(file);
    while (blocked_list.size()) {
        CNavBlockedQuadTreeNode* blocked_node = blocked_list.back();
        blocked_list.pop_back();
        delete blocked_node;
    }
}

#undef fopen
#undef fprintf
#undef fclose

static void Reset()
{
    for (int y = 0; y < GH; ++y)
        for (int x = 0; x < GW; ++x) {
            CNavBlockedQuadTreeNode& n = g_grid[y][x];
            n.Position = C2DVector((float)x, (float)y);
            n.Blocked = false; n.Switchable = false; n.Cost = 0;
        }
    g_grid[0][0].Cost = 7;                                 // other cost -> 3
    g_grid[0][1].Cost = 0x80;                              // -> 2
    g_grid[0][2].Blocked = true; g_grid[0][2].Switchable = true;   // -> 4
    g_grid[1][0].Blocked = true;                           // -> 1, expanded
    g_grid[1][1].Cost = 0;                                 // -> 0
    g_grid[1][2].Cost = 5;                                 // -> 3
    memset(&g_file, 0, sizeof(g_file));
    memset(g_file.types, -1, sizeof(g_file.types));
    g_cost_calls = g_live = g_copies = g_blocked_returns = g_bad_first = g_fopen_tries = 0;
}
static int Count(int type)
{
    int n = 0;
    for (int y = 0; y < 8; ++y)
        for (int x = 0; x < 8; ++x)
            n += g_file.types[y][x] == type;
    return n;
}
int main()
{
    int ok = 1;
    CNavigatorManager manager;
    // 1. start at (0,0), cost 7: the default case reads the cost twice; the whole grid and its ten edge cells are written once.
    Reset();
    manager.OutputWorld(C2DVector(0.2f, 0.3f), 0);
    ok &= g_fopen_tries == 2 && g_file.closed == 1 && g_file.lines == 17;
    ok &= g_file.types[1][1] == 3 && g_file.types[1][2] == 2 && g_file.types[1][3] == 4;
    ok &= g_file.types[2][1] == 1 && g_file.types[2][2] == 0 && g_file.types[2][3] == 3;
    ok &= Count(5) == 10 && g_file.types[0][0] == -1;
    ok &= g_cost_calls == 2 + 3;                           // start (twice) + (1,0), (1,1), (2,1) once each
    ok &= g_copies == g_blocked_returns && g_copies > 10 && g_live == 0 && g_bad_first == 0;
    // 2. start on the blocked cell (0,1): written as 1, its copy expanded; every cell still reached.
    Reset();
    manager.OutputWorld(C2DVector(0.5f, 1.5f), 0);
    ok &= g_file.types[2][1] == 1 && g_file.types[1][1] == 3 && g_file.lines == 17 && g_file.closed == 1;
    ok &= g_cost_calls == 4 && g_copies == g_blocked_returns + 1 && g_live == 0 && g_bad_first == 0;
    // 3. start on the switchable cell (2,0): written as 4.
    Reset();
    manager.OutputWorld(C2DVector(2.5f, 0.5f), 0);
    ok &= g_file.types[1][3] == 4 && g_file.types[1][1] == 3 && g_file.lines == 17 && g_cost_calls == 4 && g_live == 0;
    // 4. no node under the position: nothing is opened.
    Reset();
    manager.OutputWorld(C2DVector(-3.0f, 0.5f), 0);
    ok &= g_fopen_tries == 0 && g_file.lines == 0;
    printf(ok ? "00a15890_TEST PASS\n" : "00a15890_TEST FAIL\n");
    return ok ? 0 : 1;
}