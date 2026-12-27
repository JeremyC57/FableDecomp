// CCreatureDef::~CCreatureDef() -- frees the radius-weight map, the DialogueVoices vector, the PhonemeAnim map and the two vectors of longs, releases the four counted pointers, then runs the destructors of the bases
// Leaf: ??1CCreatureDef@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006768F0, 352 bytes, thiscall, ends in `jmp` to CResource::~CResource 0x009FC550. Called by the deleting
//   destructor 0x006768D0. Class tables: CCreatureDef 0x0125B43C, CDefPointeeBase 0x01230BA0 (the store of the expanded base destructor).
// Callees: _Rb_tree::_M_erase for map<EHeroTrainableStatType, float> 0x004506ED and map<CCharString, long> 0x0043020A, free 0x00BFEA14,
//   operator delete 0x00BFE9BC (the CCPPointerInfo blocks), CCPPointerInfo::DeleteFunc (__fastcall, through the pointer).
// Shape: the body is empty: the code is the destruction of the members and of the bases, whose destructors are expanded here.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CDEFCLASSBASE_CTOR_SUBDEF_FRIEND
#define FABLE_RETAIL_CSUBDEFCLASSBASE_CTOR_INLINE
#define FABLE_RETAIL_CCREATUREDEF_TRANSFER
#define FABLE_RETAIL_CCREATUREDEF_DEF_OVERRIDES
#define FABLE_RETAIL_CCREATURESTATSDEF_DEF_VIRTUALS
#define FABLE_RETAIL_CCREATURESTATSDEF_RTTI_DECLS
#define FABLE_RETAIL_CCREATUREDEF_DTOR
#define FABLE_RETAIL_CFLOATRANGE_ORIGINAL_CTOR_PASS22
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_DECL_ONLY
#define FABLE_RETAIL_CPERSISTTRAITS_CREATURE_FULL_TYPES_PASS22
#include "fable_string.h"
#include "engine/CCreatureDef.h"
#include "engine/CCreatureStatsDef.h"
#include "engine/CWoundMorphs.h"
#include "engine/CRandomAppearanceMorph.h"
#include "engine/CExpressionSet.h"

// The destructor of the stat weights is written by the compiler where it is first used. Fable.exe has it from a file that is compiled for
//   size (0x00453687: a jump to the destructor of its tree); built here first in that mode, the copy is the same.
#pragma optimize("s", on)
namespace {   // Fidelity: scaffolding, not retail
void DestroyStatWeight(CHeroAbilityStatWeight* weight) { weight->CHeroAbilityStatWeight::~CHeroAbilityStatWeight(); }
}
#pragma optimize("", on)

CCreatureDef::~CCreatureDef()
{
}

#pragma optimize("s", on)   // the map members that VC7.1 writes at the end of the file have the size form in Fable.exe (0x00430022, 0x0043020A, 0x004506ED)
