// public: void __thiscall CVectorMap<unsigned __int64, class std::list<class C2DLineF, class std::allocator<class C2DLineF>>, class CKeyPairCompareLess<unsigned __int64, class std::list<class C2DLineF, 
// Leaf: ?Sort@?$CVectorMap@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@V?$CKeyPairCompareLess@_KV?$list@VC2DLineF@@V?$allocator@VC2DLineF@@@std@@@std@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A857D0; RELOCATION_MATCH.
// Name (PDB name set; NR1 name research, reviewed 2026-12-22): body is the CVectorMap Sort shape (sort of first..last, then Dirty=0 at +0xD); it calls std::sort instance 0x00A853A0, which fixes T; T from CNavQuadTree::Initialise
//   0x00A7A8D0 (P1, landed). 0x00A853A0 itself is landed as sort<pair<unsigned __int64,list<C2DLineF> >*>; exact spelling is in a PDB name set.
//   Was the stand-in spelling ?CGuiVarTransferBool_TransferToGui@@YIXPAVCGuiVarTransferBool@@@Z.
// Model: the compile context of the landed row 0x00A853A0 (its preprocessor lines) and one explicit instantiation of the member from engine/CVectorMap.h
//   (LF23 cvmgen2; generated at aef4a587e3). No header is changed.
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/C2DLineF.h"
#include "engine/CVectorMap.h"
#include "engine/CVectorMap.h"
template void CVectorMap<unsigned __int64, std::list<C2DLineF, std::allocator<C2DLineF> >, CKeyPairCompareLess<unsigned __int64, std::list<C2DLineF, std::allocator<C2DLineF> > > >::Sort();
