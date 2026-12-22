// public: void __thiscall CVectorMap<long, class CCountedPointer<class CNavConnectorNode>, class CKeyPairCompareLess<long, class CCountedPointer<class CNavConnectorNode>>>::Update(void)
// Leaf: ?Update@?$CVectorMap@JV?$CCountedPointer@VCNavConnectorNode@@@@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCNavConnectorNode@@@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A85340; RELOCATION_MATCH.
// Name (PDB name set; NR1 name research, reviewed 2026-12-22): body is the CVectorMap Update shape (if(Dirty) sort of first..last, then Dirty=0 at +0xD); it calls std::sort instance 0x00A84CF0, which fixes T; T from
//   CNavQuadTree::LinkToNeighbouringMaps 0x00A7A650 (P1, landed). callees 0x00A847C0 (map STD) and 0x00A84380 carry pair<long,CCountedPointer<CNavConnectorNode> >; exact
//   spelling is in a PDB name set.
//   Was the stand-in spelling ?OnInitialActivate@@YIXPAVCTCVillage@@@Z.
// Model: the compile context of the landed row 0x00A7A650 (its preprocessor lines) and one explicit instantiation of the member from engine/CVectorMap.h
//   (LF23 cvmgen2; generated at aef4a587e3). No header is changed.
#define FABLE_RETAIL_CVECTORMAP_SORT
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
#include "engine/CVectorMap.h"
template void CVectorMap<long, CCountedPointer<CNavConnectorNode>, CKeyPairCompareLess<long, CCountedPointer<CNavConnectorNode> > >::Update();
