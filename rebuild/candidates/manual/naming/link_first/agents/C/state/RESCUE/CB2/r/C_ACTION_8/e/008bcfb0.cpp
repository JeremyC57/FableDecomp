// CCreatureAction_TeleportOut::CCreatureAction_TeleportOut(CThingCreatureBase&, CThing&, C3DVector&, bool) -- base CCombatActionBase(owner, thing, 250, zeroed CSoundPair), own vtable, the target position and flag, then the name "ST_TELEPORT_OUT"
// Leaf: ??0CCreatureAction_TeleportOut@@QAE@AAVCThingCreatureBase@@AAVCThing@@AAVC3DVector@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008BCFB0, length 135 bytes (+ int3 padding).
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase*, CThing*, long, const CSoundPair&) @ 0x00857F30, CCharString::CCharString(const char*, long)
// @ 0x0099EBF0 (literal 0x0127E494 "ST_TELEPORT_OUT"), CCombatActionBase::SetCombatAnimation(const CCharString&) @ 0x008574D0, CCharString::~CCharString @ 0x0099EAE0.
// Own vtable 0x0127E344 (rtti-vtables.tsv).
// Shape: `ret 10h`; as the three-argument overload 0x008BCF20 with the thing argument forwarded to the four-argument base constructor; TargetPos
// goes through C3DVector's memberwise copy constructor (fixed-offset stores; an implicit copy re-bases with `lea`).
// Leaf: ??0CCreatureAction_TeleportOut@@QAE@PAVCThingCreatureBase@@PAVCThing@@ABVC3DVector@@_N@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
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
CCreatureAction_TeleportOut::CCreatureAction_TeleportOut(CThingCreatureBase& owner, CThing& thing, C3DVector& target, bool instant)
    : CCombatActionBase(owner, thing, 250, CSoundPair())
    , TeleportPos(target)
    , CreateEffects(instant)
{
    {
        CCharString name("ST_TELEPORT_OUT", -1);
        SetCombatAnimation(name);
    }
}
