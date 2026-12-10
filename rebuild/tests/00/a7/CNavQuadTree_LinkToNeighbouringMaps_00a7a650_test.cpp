// behaviour test for 0x00A7A650 CNavQuadTree::LinkToNeighbouringMaps: with no navigation layers only Initialising is cleared; otherwise
// the four edge calls (top, bottom through ConnectHorizantalMapEdge; left, right through ConnectVerticalMapEdge) get the edge
// coordinate +/- 0.25 with Initialising set, the connector nodes are sorted once when Dirty (and Dirty cleared), and Initialising ends 0.
#include <stdio.h>
#include <string.h>
#include "../src/compiled/00/a7/CNavQuadTree_LinkToNeighbouringMaps_00a7a650.cpp"

struct EdgeCall { int Kind; float ThisMap; float Adjacent; const CNavigatorManager* Manager; bool Initialising; };
static EdgeCall g_Calls[8];
static int g_CallCount;
static int g_SortCount;
static void* g_SortFirst;
static void* g_SortLast;

void CNavQuadTree::ConnectHorizantalMapEdge(float this_map_y, float adjacent_map_y, const CNavigatorManager& nav_manager)
{
    EdgeCall c = { 1, this_map_y, adjacent_map_y, &nav_manager, Initialising };
    if (g_CallCount < 8) g_Calls[g_CallCount] = c;
    ++g_CallCount;
}
void CNavQuadTree::ConnectVerticalMapEdge(float this_map_x, float adjacent_map_x, const CNavigatorManager& nav_manager)
{
    EdgeCall c = { 2, this_map_x, adjacent_map_x, &nav_manager, Initialising };
    if (g_CallCount < 8) g_Calls[g_CallCount] = c;
    ++g_CallCount;
}
namespace std {
template<class _RandomAccessIter, class _Compare> void __fastcall sort(_RandomAccessIter first, _RandomAccessIter last, _Compare)
{
    ++g_SortCount; g_SortFirst = (void*)first; g_SortLast = (void*)last;
}
}

static unsigned char g_Tree[sizeof(CNavQuadTree)];
static void SetWord(int off, unsigned long v) { memcpy(g_Tree + off, &v, 4); }
static void SetFloat(int off, float v) { memcpy(g_Tree + off, &v, 4); }

static int Check(int i, int kind, float a, float b, const CNavigatorManager* m)
{
    return g_Calls[i].Kind == kind && g_Calls[i].ThisMap == a && g_Calls[i].Adjacent == b && g_Calls[i].Manager == m && g_Calls[i].Initialising;
}

int main()
{
    CNavQuadTree* tree = reinterpret_cast<CNavQuadTree*>(g_Tree);
    const CNavigatorManager* manager = reinterpret_cast<const CNavigatorManager*>(0x4321);
    memset(g_Tree, 0, sizeof(g_Tree));
    g_Tree[6] = 1;                                   // Initialising
    g_Tree[0x85] = 1;                                // ConnectorNodes.Dirty (ignored without layers)
    tree->LinkToNeighbouringMaps(*manager);
    if (g_CallCount != 0 || g_SortCount != 0) return 1;
    if (g_Tree[6] != 0 || g_Tree[0x85] != 1) return 2;

    SetFloat(0x07, 10.0f); SetFloat(0x0b, 20.0f);    // MapPos (byte-packed C2DVector at +7)
    SetFloat(0x10, 100.0f); SetFloat(0x14, 200.0f);  // MapWidth, MapHeight
    SetWord(0x1c, 0x1000); SetWord(0x20, 0x1028);    // NavigationLayers begin / end (one layer)
    SetWord(0x78, 0x5000); SetWord(0x7c, 0x5018);    // ConnectorNodes begin / end
    tree->LinkToNeighbouringMaps(*manager);
    if (g_CallCount != 4) return 3;
    if (!Check(0, 1, 20.25f, 19.75f, manager)) return 4;
    if (!Check(1, 1, 219.75f, 220.25f, manager)) return 5;
    if (!Check(2, 2, 10.25f, 9.75f, manager)) return 6;
    if (!Check(3, 2, 109.75f, 110.25f, manager)) return 7;
    if (g_SortCount != 1 || g_SortFirst != (void*)0x5000 || g_SortLast != (void*)0x5018) return 8;
    if (g_Tree[0x85] != 0 || g_Tree[6] != 0) return 9;

    g_CallCount = 0;                                  // clean map: edges again, no sort
    tree->LinkToNeighbouringMaps(*manager);
    if (g_CallCount != 4 || g_SortCount != 1 || g_Tree[6] != 0) return 10;

    printf("NAV_QUAD_TREE_LINK_NEIGHBOURING_MAPS_TEST PASS\n");
    return 0;
}
