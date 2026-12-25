// CCreatureAction_JackFloatUp::CCreatureAction_JackFloatUp(CThingCreatureBase*, long) -- base CCombatActionBase(owner, 250, GetSoundPair(owner, "SWORD_SWING")), long member at +0x114
// Leaf: ??0CCreatureAction_JackFloatUp@@QAE@AAVCThingCreatureBase@@M@Z
// Name fix (PLAN3 S2_SIG1), signature on the existing model; bytes unchanged:
//   the self: ??0CCreatureAction_JackFloatUp@@QAE@PAVCThingCreatureBase@@J@Z -> ??0CCreatureAction_JackFloatUp@@QAE@AAVCThingCreatureBase@@M@Z (FableWin)
// Naming (naming wave 22, ccs): the string type is the PDB CCharString (was CCharString_Retail); name-only.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00977290, length 90 bytes (+ int3 padding).
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0 ("SWORD_SWING" @ 0x0127AC80, -1),
// GetSoundPair(CThingCreatureBase*, const CCharString&) @ 0x008561A0 (__fastcall: CSoundPair returned through the
// hidden pointer in ecx, the owner in edx, the string reference pushed), CCombatActionBase::CCombatActionBase
// (CThingCreatureBase*, long, const CSoundPair&) @ 0x00858030, CCharString::~CCharString @ 0x0099EAE0.
// Vtable 0x01297F54 = CCreatureAction_JackFloatUp (rtti-vtables.tsv), so the manifest module CCombatAction_WillEnflameInto is a propagated label and wrong (action code 250 here, 150 in the enflame/heal twins).
// Shape: the string temporary lives in the frame for the whole initialiser expression (destroyed after the
// base call); the sound pair result is built at [esp+8] and its address is pushed as the reference argument, then the vtable
// store and the member store from the second argument (mov ecx,[esp+1Ch]).
// The string argument is a CONVERSION temporary (the literal converts through CCharString(const char*, long = -1)):
// an explicitly written CCharString("...", -1) temporary reuses the constructor's returned eax as the reference and
// stores the member before the vtable, which is 4 bytes shorter than retail.
// Class (account C, 2026-12-25): the shared headers in place of the local copies; the class table has retail's whole list.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_KRAKEN_ROAR
#define FABLE_RETAIL_CCREATUREACTION_JACKFLOATUP_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_JACKFLOATUP_CONSTRUCTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_JackFloatUp.h"
CCreatureAction_JackFloatUp::CCreatureAction_JackFloatUp(CThingCreatureBase& creature, float float_height)
    : CCombatActionBase(creature, 250, GetSoundPair(creature, "SWORD_SWING"))
    , FloatHeight(float_height)
{
}
