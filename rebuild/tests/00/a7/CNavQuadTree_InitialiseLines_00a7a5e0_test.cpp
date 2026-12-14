// behaviour test for 0x00A7A5E0 CNavQuadTree::InitialiseLines: the line-list vector is resized to (MapWidth * 0.125) x (MapHeight * 0.125)
// trees (truncated), then UpdateLines runs once with the same lists and lines over the box (0, 0, wide, high).
#include <stdio.h>
#include <string.h>
#include "../src/compiled/00/a7/CNavQuadTree_InitialiseLines_00a7a5e0.cpp"

static int g_ResizeCount;
static unsigned int g_ResizeTo;
static int g_UpdateCount;
static const void* g_Lists;
static const void* g_Lines;
static long g_Box[4];

namespace std {
template<> void vector<list<C2DLineF> >::resize(size_type n) { ++g_ResizeCount; g_ResizeTo = (unsigned int)n; }
}
void CNavQuadTree::UpdateLines(std::vector<std::list<C2DLineF> >& line_lists, const std::vector<C2DLineF>& lines, const C2DBoxI& update_area) const
{
    ++g_UpdateCount; g_Lists = &line_lists; g_Lines = &lines;
    g_Box[0] = update_area.TLX; g_Box[1] = update_area.TLY; g_Box[2] = update_area.BRX; g_Box[3] = update_area.BRY;
}

// InitialiseLines is private: an explicit instantiation names it (access is not checked there, C++03 14.7.2/8).
typedef void (CNavQuadTree::*InitialiseLinesFn)(std::vector<std::list<C2DLineF> >&, const std::vector<C2DLineF>&) const;
static InitialiseLinesFn g_Initialise;
template<InitialiseLinesFn F> struct BindInitialise { BindInitialise() { g_Initialise = F; } static BindInitialise instance; };
template<InitialiseLinesFn F> BindInitialise<F> BindInitialise<F>::instance;
template struct BindInitialise<&CNavQuadTree::InitialiseLines>;

static int run(float w, float h, unsigned int want_n, long want_w, long want_h)
{
    static unsigned char storage[sizeof(CNavQuadTree)];
    memset(storage, 0, sizeof(storage));
    CNavQuadTree* tree = (CNavQuadTree*)storage;
    *(float*)(storage + 0x10) = w;                       // MapWidth
    *(float*)(storage + 0x14) = h;                       // MapHeight
    std::vector<std::list<C2DLineF> >* lists = (std::vector<std::list<C2DLineF> >*)(storage + 0x40);
    std::vector<C2DLineF>* lines = (std::vector<C2DLineF>*)(storage + 0x60);
    g_ResizeCount = g_UpdateCount = 0;
    (tree->*g_Initialise)(*lists, *lines);
    return g_ResizeCount == 1 && g_ResizeTo == want_n && g_UpdateCount == 1 && g_Lists == lists && g_Lines == lines
        && g_Box[0] == 0 && g_Box[1] == 0 && g_Box[2] == want_w && g_Box[3] == want_h;
}

int main()
{
    int ok = run(48.0f, 32.0f, 24, 6, 4) && run(100.0f, 20.0f, 24, 12, 2) && run(7.0f, 64.0f, 0, 0, 8);
    printf(ok ? "NAV_QUAD_TREE_INITIALISE_LINES_TEST PASS\n" : "NAV_QUAD_TREE_INITIALISE_LINES_TEST FAIL\n");
    return ok ? 0 : 1;
}
