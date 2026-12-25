// CCreatureAction_TeleportOut::CCreatureAction_TeleportOut(CThingCreatureBase&) -- base CCombatActionBase(owner, 250, zeroed CSoundPair), own vtable, the name "ST_TELEPORT", then the creature's current position as the target
// Leaf: ??0CCreatureAction_TeleportOut@@QAE@AAVCThingCreatureBase@@@Z
// Naming (NF457, r454b): the constructor takes `CThingCreatureBase&`, ??0CCreatureAction_TeleportOut@@QAE@AAVCThingCreatureBase@@@Z as both PDB name sets (Ego_r + FableWin) spell it (was ??0CCreatureAction_TeleportOut@@QAE@PAVCThingCreatureBase@@@Z); a reference passes the same pointer, so the object is unchanged.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008BCEA0, length 127 bytes (+ int3 padding).
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, long, const CSoundPair&) @ 0x00858030, CCharString::CCharString(const char*, long)
// @ 0x0099EBF0 (literal 0x0127E488 "ST_TELEPORT"), CCombatActionBase::SetCombatAnimation(const CCharString&) @ 0x008574D0, CCharString::~CCharString @ 0x0099EAE0,
// CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (PCreature at +8), CThing::GetPos @ 0x004C73D0. Own vtable 0x0127E344 (rtti-vtables.tsv).
// Shape: `ret 4`; the landed 0x008CBCF0 constructor shape (sound pair zeroed from eax, scoped named CCharString in the 8-byte frame), then a body
// assignment of the whole C3DVector (TargetPos +0x114 addressed through `lea ecx,[esi+114h]`: a struct assignment).
// The PDB header (CCreatureAction_TeleportOut.h) flattens the base; modelled locally (CCombatActionBase is 0x114 bytes in retail).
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
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#define FABLE_RETAIL_CCREATUREACTION_TELEPORT
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_TeleportOut.h"
CCreatureAction_TeleportOut::CCreatureAction_TeleportOut(CThingCreatureBase& owner)
    : CCombatActionBase(owner, 250, CSoundPair())
{
    {
        CCharString name("ST_TELEPORT", -1);
        SetCombatAnimation(name);
    }
    TeleportPos = PCreature.Get()->GetPos();
}
