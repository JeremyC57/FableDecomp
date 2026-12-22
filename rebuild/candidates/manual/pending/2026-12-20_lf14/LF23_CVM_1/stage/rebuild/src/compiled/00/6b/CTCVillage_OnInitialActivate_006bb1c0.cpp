// public: void __thiscall CVectorMap<unsigned long, class CCountedPointer<class CFaction>, class CKeyPairCompareLess<unsigned long, class CCountedPointer<class CFaction>>>::Update(void)
// Leaf: ?Update@?$CVectorMap@KV?$CCountedPointer@VCFaction@@@@V?$CKeyPairCompareLess@KV?$CCountedPointer@VCFaction@@@@@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006BB1C0; RELOCATION_MATCH.
// Name (PDB name set; NR1 name research, reviewed 2026-12-22): body is the CVectorMap Update shape (if(Dirty) sort of first..last, then Dirty=0 at +0xD); it calls std::sort instance 0x006BB140, which fixes T; T from CFactionManager
//   ctor 0x006B97E0 (P1). Ego_r types CFactionManager+0 Factions with this map; introsort callee 0x006BB040 landed with the same pair; exact spelling is in a PDB name set.
//   Was the stand-in spelling ?OnInitialActivate@@YIXPAVCTCVillage@@@Z.
// Model: the compile context of the landed row 0x006B97E0 (its preprocessor lines) and one explicit instantiation of the member from engine/CVectorMap.h
//   (LF23 cvmgen2; generated at aef4a587e3). No header is changed.
#define FABLE_RETAIL_CVECTORMAP_SORT
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER_NOINSTANTIATED
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_INLINE
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CWORLD_PEEKDEFINITIONMANAGER
#define FABLE_RETAIL_CFACTIONMANAGER_CTOR
#define FABLE_RETAIL_CFACTION_SETRELATIONS_INLINE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_TREE_BOUNDS_BODY_PASS22
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CBASICSTRING_LESS_BODY
#define FABLE_RETAIL_STLP_DISTANCE_INPUT_NOINLINE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CFACTION_CTOR_NAME
#define FABLE_RETAIL_CDEFSTRING_GETCRC
#define FABLE_RETAIL_CDEFSTRINGTABLE_GETSTRINGCRC
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_CVECTORMAP_INSERT_KEYVALUE
#define FABLE_RETAIL_CVECTORMAP_INSERT_VALUE_TYPE
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CCHARSTRING_GETASCHARARRAY_NULLRETURN
#define FABLE_RETAIL_CCRC_ORIGINAL_TYPED_LOOP_PASS27
#define FABLE_RETAIL_CRC32TAB_PASS29
#include "fable_assert.h"
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CDefString.h"
#include "engine/CFactionDef.h"
#include "engine/CFaction.h"
#include "engine/CFactionManager.h"
#include "engine/CWorld.h"
#include "engine/CVectorMap.h"
template void CVectorMap<unsigned long, CCountedPointer<CFaction>, CKeyPairCompareLess<unsigned long, CCountedPointer<CFaction> > >::Update();
