# run r1_nav_link (agent FIX2, 2026-12-10): 0x00A7A650 CNavQuadTree::LinkToNeighbouringMaps DIFFER(275v264) -> RELOCATION_MATCH PASS

**Needs at landing:** rows/00a7a650.cpp and tests/00a7a650_test.cpp at the row's existing paths
(00/a7/CNavQuadTree_LinkToNeighbouringMaps_00a7a650.cpp and its _test). SELF_SYMBOLS 1 status line. No header, table, catalog,
descriptive, relabel, T3 or tracker change. Base: wt_BEH69 = main c9feb40cdc. Independent of every other run.

## C++ spelling (1 grade)
The row moves off the local overlay struct and the made-up `Vector_MakeHeap_SoundPair` / `FableNavEdgeEpsilon` onto the shared
engine/CNavQuadTree.h (FABLE_RETAIL_CNAVQUADTREE with the existing CONNECTMAPEDGES and NAV_ACTIVATE_MAP_PASS30 declarations):
`if(!NavigationLayers.empty()) { Initialising=true; C2DBoxF quad_tree_area(MapPos, C2DExtentsF(MapWidth, MapHeight));`
four edge calls at +/-0.25f (top / bottom Horizantal, left / right Vertical, the retail argument pairs); `ConnectorNodes.Update(); }
Initialising=false;`
- The 16-byte frame is Ego_r.pdb's only local, quad_tree_area (C2DBoxF): retail keeps TLX, TLY, BRX, BRY in the four slots.
- The retail sort at the end (0x00A84CF0, `cmp [esi+85h]` Dirty, the 1-byte Compare pushed, Dirty cleared) is CVectorMap::Update
  (FABLE_RETAIL_CVECTORMAP_INSERT's inline body) with std::sort __fastcall (FABLE_RETAIL_STLP_SORT_FASTCALL); 0x00A84CF0's own row
  names the caller as this function.
- The old test's 0.5 epsilon global was wrong: 0x0123078C is 0.25f (the sibling ConnectHorizantalMapEdge row names it).

## Inferred
- The 0.25f literal (FableWin's debug body has a local half_smallest_node_size; Ego_r's release record keeps only quad_tree_area).
- candidates/nav_quad_tree_transition_points_compiled.h stays: still included by landed 0x00A77500 and 0x00A77480.
- Test: includes the row, defines the two edge functions as recorders and a generic __fastcall std::sort recorder, and drives a raw
  map buffer at the retail offsets (Initialising +6, MapPos +7, NavigationLayers +0x1C, ConnectorNodes +0x78, Dirty +0x85).
