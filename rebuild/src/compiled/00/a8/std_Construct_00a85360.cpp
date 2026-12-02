// std::_Construct<CNavQuadTree::CNavigationLayer, CNavQuadTree::CNavigationLayer>(p, value) -- STLport 4.6 placement copy-construction of a nav quad-tree layer: node array, line lists vector and the switchable-line-list vector map (vector base + Dirty flag)
// Leaf: ??$_Construct@VCNavigationLayer@CNavQuadTree@@V12@@std@@YIXPAVCNavigationLayer@CNavQuadTree@@ABV12@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A85360, 51 bytes (`__fastcall`: p in ecx, the value in edx; `ret`).
// Identity: STLport 4.6 _construct.h _Construct(p, v) = `new (p) T(v)` over CNavQuadTree::CNavigationLayer (engine/CNavQuadTree.h, retail
//   0x28 bytes): the placement-new null test, then the implicit copy constructor: CArray<CANavQuadTreeNode*> Nodes (vector copy 0x00A80B80)
//   on +0, vector<list<C2DLineF> > LineLists (vector copy 0x00A83170) on +0xC, and CVectorMap<unsigned __int64, list<C2DLineF> >
//   SwitchableLineLists on +0x18 (its vector<pair<unsigned __int64, list<C2DLineF> > > base copy 0x00A83A30, nothing for the empty
//   comparator, the Dirty byte). Its TU-mates are the CNavigationLayer vector members (push_back 0x00A85E40, whose inline construct is
//   this body; _M_insert_overflow 0x00A85B90). No STLport _Construct instance is in a PDB name set (FableWin.pdb's construct helpers
//   take the Dinkumware <T, const T&> arguments); spelled as the landed _Construct rows (<T, T>, the 0x00ADC310 / 0x007AE0C0 recipe).
// wfr3 C10 (2026-12-02): moved off the row-local N00a85360::CArrayNodes / CLineListVector / CSwitchableLineVector / CNavigationLayer models
//   (self `?_Construct@N00a85360@@YIXPAUCNavigationLayer@1@ABU21@@Z`, binding the stand-ins ??0CArrayNodes@N00a85360@@ (0x00A80B80),
//   ??0CLineListVector@N00a85360@@ (0x00A83170) and ??0CSwitchableLineVector@N00a85360@@ (0x00A83A30)) onto engine/CNavQuadTree.h
//   (FABLE_RETAIL_CNAVQUADTREE), engine/CArray.h, engine/CVectorMap.h and stlport/fable_containers.h (FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL);
//   explicit instantiation. The vector copy constructor is declaration-only, so the three copies bind the STLport vector copy-constructor
//   spellings of the members' element types.
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_CNAVQUADTREE
#include "stlport/fable_containers.h"
#include "engine/CArray.h"
#include "engine/CVectorMap.h"
#include "engine/CNavQuadTree.h"
namespace std {
template void __fastcall _Construct<CNavQuadTree::CNavigationLayer, CNavQuadTree::CNavigationLayer>(CNavQuadTree::CNavigationLayer*, const CNavQuadTree::CNavigationLayer&);
}
