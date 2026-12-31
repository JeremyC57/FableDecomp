// Leaf: ??0CNavQuadTreeMap@@QAE@ABV0@@Z
// CNavQuadTreeMap::CNavQuadTreeMap(const CNavQuadTreeMap&) -- the implicit copy constructor: the counted quad-tree pointer (its count goes up), the map index,
//   the map area member by member, and the section name
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A16960, length 80 bytes.
// Identity: 0x20 bytes are copied, {CCountedPointer at +0, five longs, CCharString at +0x1C} = CNavQuadTreeMap of Ego_r.pdb; list<CNavQuadTreeMap>::insert
//   0x00A17480 calls it. FableWin.pdb has the name (one PDB), among the functions its object emits on demand.
// Callee: CCharString::CCharString(const CCharString&) 0x0099EC30.
// Unit (Option S): the compiler writes this constructor and it has no text of its own. The unit of its caller 0x00A17480 emits it.
#include "../src/compiled/00/a1/stdlistCNavQuadTreeMap_insert_00a17480.cpp"
