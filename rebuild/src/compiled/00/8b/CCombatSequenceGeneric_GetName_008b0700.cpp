// CCombatSequenceGeneric::GetName() const -- the def's instantiation name looked up in the def string table, returned by value; vftable 0x01261D74 slot 2
// Leaf: ?GetName@CCombatSequenceGeneric@@UBE?AVCCharString@@XZ
// HP13 (2026-11-29, RHP12-2): moved from a flat stand-in onto engine/CCombatSequenceGeneric.h (FABLE_RETAIL_CCOMBATSEQUENCEGENERIC + the HP11
//   _VIRTUALS override list, vftable 0x01261D74), its base engine/CCombatSequenceBase.h and the new engine/CCombatSequenceDef.h (Ego_r.pdb
//   layout at retail offsets; Def is the CDefPointer<const CCombatSequenceDef> at +0x28). Self from Ego_r.pdb + FableWin.pdb.
// Callees: CDefClassBase::GetInstantiationName, vslot 10 (`call [eax+28h]`, Ego_r.pdb ?GetInstantiationName@CDefClassBase@@UBE?AVCDefString@@XZ;
//   CParentDefClassBase overrides it), CDefStringTable::GetString @ 0x009D49B0 on the global table @ 0x013CA828 (CCharString by value into a
//   frame temporary), CCharString::CCharString(const CCharString&) @ 0x0099EC30 into the hidden result, CCharString::~CCharString @ 0x0099EAE0.
//   VC7.1 has no NRVO, so the named local is copied into the result and destroyed.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_FORCEINLINE_GETSTRING
#include "fable_string.h"
#include "engine/CDefString.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFPOINTER_ORIGINAL_DIRECT_DEREF_PASS26    // operator-> returns Object directly (FableWin.pdb ??C body): no Get copy
#define FABLE_RETAIL_CCOMBATSEQUENCEDEF
#define FABLE_RETAIL_CCOMBATSEQUENCEBASE
#define FABLE_RETAIL_CCOMBATSEQUENCEGENERIC
#define FABLE_RETAIL_CCOMBATSEQUENCEGENERIC_VIRTUALS
#include "stlport/fable_map.h"                              // std::map for the OnCreateSpecial slot (_VIRTUALS)
#include "engine/CDefPointer.h"
#include "engine/CCombatSequenceDef.h"
#include "engine/CCombatSequenceBase.h"
#include "engine/CCombatSequenceGeneric.h"

CCharString CCombatSequenceGeneric::GetName() const
{
    CCharString name = Def->GetInstantiationName().GetString();
    return name;
}
