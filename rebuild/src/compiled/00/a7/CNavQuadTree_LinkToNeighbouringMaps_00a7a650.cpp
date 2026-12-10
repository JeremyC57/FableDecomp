// CNavQuadTree::LinkToNeighbouringMaps(const CNavigatorManager& nav_manager) -- when the map has navigation layers, mark it as initialising,
// build its area box (MapPos, MapPos + (MapWidth, MapHeight)), connect each of the four map edges to the neighbouring maps a quarter unit
// either side of the edge (top and bottom through ConnectHorizantalMapEdge, left and right through ConnectVerticalMapEdge), then sort the
// connector nodes if they are dirty; always clear the initialising flag at the end
// Leaf: ?LinkToNeighbouringMaps@CNavQuadTree@@QAEXABVCNavigatorManager@@@Z
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A7A650, 264 bytes, `ret 4`.
// Identity: Ego_r.pdb 0x00BC0690 / FableWin.pdb 0x03291D30 ?LinkToNeighbouringMaps@CNavQuadTree@@QAEXABVCNavigatorManager@@@Z.
//   Parameter and local names: Ego_r.pdb (nav_manager; quad_tree_area, a C2DBoxF, the 16-byte frame).
// Callees: ConnectHorizantalMapEdge 0x00A793D0 (twice), ConnectVerticalMapEdge 0x00A79680 (twice), the ConnectorNodes sort
//   std::sort<pair<long, CCountedPointer<CNavConnectorNode> >*, CKeyPairCompareLess<..> > 0x00A84CF0 (__fastcall; CVectorMap::Update
//   expanded: Dirty test, sort with the stored Compare, Dirty cleared). Data: 0.25f 0x0123078C.
// Inferred: the quarter-unit offset is spelled as the literal 0.25f (retail loads the shared 0.25f constant 0x0123078C at all eight
//   sites); FableWin's debug body keeps a local half_smallest_node_size, which Ego_r.pdb (the release record) does not.
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXF_EXTENTS
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CNAVQUADTREE
#define FABLE_RETAIL_CNAVQUADTREE_CONNECTMAPEDGES
#define FABLE_RETAIL_NAV_ACTIVATE_MAP_PASS30
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"
#include "engine/C2DExtentsF.h"
#include "engine/C2DBoxF.h"
#include "engine/CNavQuadTree.h"
#include "engine/CNavConnectorNode.h"

void CNavQuadTree::LinkToNeighbouringMaps(const CNavigatorManager& nav_manager)
{
    if (!NavigationLayers.empty())
    {
        Initialising = true;
        C2DBoxF quad_tree_area(MapPos, C2DExtentsF(MapWidth, MapHeight));
        ConnectHorizantalMapEdge(quad_tree_area.TLY + 0.25f, quad_tree_area.TLY - 0.25f, nav_manager);
        ConnectHorizantalMapEdge(quad_tree_area.BRY - 0.25f, quad_tree_area.BRY + 0.25f, nav_manager);
        ConnectVerticalMapEdge(quad_tree_area.TLX + 0.25f, quad_tree_area.TLX - 0.25f, nav_manager);
        ConnectVerticalMapEdge(quad_tree_area.BRX - 0.25f, quad_tree_area.BRX + 0.25f, nav_manager);
        ConnectorNodes.Update();
    }
    Initialising = false;
}
