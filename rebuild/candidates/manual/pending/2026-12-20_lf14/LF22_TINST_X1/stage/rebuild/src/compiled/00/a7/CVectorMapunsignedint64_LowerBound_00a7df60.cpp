// public: struct std::pair<unsigned __int64, bool> * __thiscall CVectorMap<unsigned __int64, bool, class CKeyPairCompareLess<unsigned __int64, bool>>::LowerBound(unsigned __int64 const &)
// Leaf: ?LowerBound@?$CVectorMap@_K_NV?$CKeyPairCompareLess@_K_N@@@@QAEPAU?$pair@_K_N@std@@AB_K@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A7DF60; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF22_TINST_X1; best evidence, one source): the retail caller 0x00A78800 (CNavSwitchableLeafNode::SetAsBlocked) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?LowerBound@?$CVectorMap@_KPAVCANavQuadTreeNode@@V?$CKeyPairCompareLess@_KPAVCANavQuadTreeNode@@@@@@QAEPAU?$pa....
// Model: the caller 0x00A78800's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at bcbf7b4e7f).
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CANAVQUADTREENODE
#define FABLE_RETAIL_CANAVQUADTREENODE_ISNAVIGABLE
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE
#define FABLE_RETAIL_CNAVNAVIGABLELEAFNODE_REGION
#define FABLE_RETAIL_CSMALLVECTOR_RESIZE
#define FABLE_RETAIL_CNAVREGION_CONNECTIONS
#define FABLE_RETAIL_CNAVSWITCHABLELEAFNODE
#define FABLE_RETAIL_CNAVSWITCHABLELEAFNODE_SETASBLOCKED
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#include <stdlib.h>
#include "fable_assert.h"
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"
#include "engine/CANavQuadTreeNode.h"
#include "engine/CNavNavigableLeafNode.h"
#include "engine/CNavRegion.h"
#include "engine/CNavSwitchableLeafNode.h"
#include "engine/GFDebugPDynamicCast.h"

template std::pair<unsigned __int64, bool> * CVectorMap<unsigned __int64, bool, CKeyPairCompareLess<unsigned __int64, bool> >::LowerBound(unsigned __int64 const &);
