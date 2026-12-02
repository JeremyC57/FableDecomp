// CNavQuadTree::CNavigationLayer::CNavigationLayer(const CNavigationLayer& other) -- copy constructor of a navigation layer: node array, line lists, then the switchable line-list map
// Leaf: ??0CNavigationLayer@CNavQuadTree@@QAE@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A85010, 55 bytes, thiscall `ret 4`, returns `this`.
// Identity (label correction): the catalog's "pair<CCharString,NQuestManager::CRuntimeQuestPersistence::CPersistInfo>" is
//   propagated. The same three copy constructors and the +0xD byte appear inlined in the TU's
//   `_Construct<CNavQuadTree::CNavigationLayer>` (0x00A85360) and push_back (0x00A85E40), next to CNavQuadTree::CopyAllLayers (0x00A85420).
//   Ego_r.pdb CNavQuadTree::CNavigationLayer: Nodes (CArray<CANavQuadTreeNode*>), LineLists
//   (vector<list<C2DLineF>>), SwitchableLineLists (CVectorMap<unsigned __int64, list<C2DLineF>, CKeyPairCompareLess<..>>);
//   with TLC's 12-byte STLport vectors they sit at +0, +0xC, +0x18, and the map's Dirty flag at +0x18+0xD.
// Callees (STLport vector copy constructors, reached through CArray's implicit copy): vector<CANavQuadTreeNode*> @ 0x00A80B80,
//   vector<list<C2DLineF>> @ 0x00A83170, vector<pair<unsigned __int64, list<C2DLineF>>> @ 0x00A83A30.
// Shape: the class's IMPLICIT copy constructor (Ego_r.pdb declares none): memberwise copy; the CVectorMap's implicit copy constructor
//   is inlined on its own `this` (ebx), so its data vector is copied out of line, its empty comparator costs nothing and Dirty is a byte
//   move through cl. Retail's copy is the pick-any COMDAT every user TU emits (0x00A85360 / 0x00A85E40 expand it inline and still emit
//   it); the linker kept this one.
// wfr3 C10 (2026-12-02, R-WFM2-DUP owner port): moved off the row-local CNavQuadTree / CNavigationLayer model with an out-of-line
//   (NoDuplicates) user copy constructor onto engine/CNavQuadTree.h (FABLE_RETAIL_CNAVQUADTREE) + engine/CArray.h + engine/CVectorMap.h +
//   stlport/fable_containers.h (FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY): the implicit copy constructor, emitted as a pick-any (Any)
//   COMDAT through the harness below (the RN-WN3A-3 form for an implicit special member), so the user TUs' pick-any copies no longer
//   collide with a NoDuplicates owner at link.
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_CNAVQUADTREE
#include "stlport/fable_containers.h"
#include "engine/CArray.h"
#include "engine/CVectorMap.h"
#include "engine/CNavQuadTree.h"
namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the implicit copy constructor (this row's leaf) as the pick-any COMDAT the
// retail user TUs carry. Internal to this TU.
void EmitCNavigationLayerCopy(void* where, const CNavQuadTree::CNavigationLayer& other)
{
    new (where) CNavQuadTree::CNavigationLayer(other);
}
}
