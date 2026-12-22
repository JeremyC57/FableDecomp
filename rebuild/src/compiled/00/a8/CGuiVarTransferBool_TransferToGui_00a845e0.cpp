// public: void __thiscall CVectorMap<unsigned __int64, class CANavQuadTreeNode *, class CKeyPairCompareLess<unsigned __int64, class CANavQuadTreeNode *>>::Sort(void)
// Leaf: ?Sort@?$CVectorMap@_KPAVCANavQuadTreeNode@@V?$CKeyPairCompareLess@_KPAVCANavQuadTreeNode@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A845E0; RELOCATION_MATCH.
// Name (PDB name set; NR1 name research, reviewed 2026-12-22): body is the CVectorMap Sort shape (sort of first..last, then Dirty=0 at +0xD); it calls std::sort instance 0x00A841F0, which fixes T; T from CNavQuadTree::LoadFromFile
//   0x00A7AF60 (P1). landed binding from 0x00A7AF60 is sort<pair<unsigned __int64,CANavQuadTreeNode*>*>; exact spelling is in a PDB name set.
//   Was the stand-in spelling ?CGuiVarTransferBool_TransferToGui@@YIXPAVCGuiVarTransferBool@@@Z.
// Model: the compile context of the landed row 0x00A7AF60 (its preprocessor lines) and one explicit instantiation of the member from engine/CVectorMap.h
//   (LF23 cvmgen2; generated at aef4a587e3). No header is changed.
#define FABLE_RETAIL_NAV_REGION_PACK_ID_PASS32
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DCOORDI_TOFLOAT
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CANAVQUADTREENODE_LOADSLOTS
#define FABLE_RETAIL_CNAVQUADTREE
#define FABLE_RETAIL_CNAVBLOCKEDQUADTREENODE
#define FABLE_RETAIL_CNAVQUADTREENODE
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE
#define FABLE_RETAIL_CNAVSWITCHABLELEAFNODE
#define FABLE_RETAIL_CNAVIGATIONPOSITION_CTORS
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "engine/CCachedFile.h"
#include "engine/CNavQuadTree.h"
#include "engine/CNavBlockedQuadTreeNode.h"
#include "engine/CNavQuadTreeNode.h"
#include "engine/CNavSwitchableLeafNode.h"
#include "engine/CASuspendableProcess.h"
#include "engine/C2DBoxI.h"
#include "engine/GFGetTime.h"
#include "engine/CVectorMap.h"
template void CVectorMap<unsigned __int64, CANavQuadTreeNode *, CKeyPairCompareLess<unsigned __int64, CANavQuadTreeNode *> >::Sort();
