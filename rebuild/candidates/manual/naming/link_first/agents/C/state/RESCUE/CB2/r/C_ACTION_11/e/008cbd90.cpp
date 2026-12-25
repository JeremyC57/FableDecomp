// CCreatureAction_SummonerLightningOrbInto::CCreatureAction_SummonerLightningOrbInto(CThingCreatureBase*, CThing*) -- base CCombatActionBase(owner, thing, 150, zeroed CSoundPair), own vtable, an empty orb pointer, then the name "LIGHTNING_ORB_INTO" through the setter
// Leaf: ??0CCreatureAction_SummonerLightningOrbInto@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CBD90, length 116 bytes (+ int3 padding).
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase*, CThing*, long, const CSoundPair&) @ 0x00857F30, CBaseIntelligentPointer::CBaseIntelligentPointer
// @ 0x00A01B10 (the member at +0x114; the inline CIntelligentPointer constructor then stores vtable 0x01238C6C), CCharString::CCharString(const char*, long)
// @ 0x0099EBF0 (literal 0x012830D0 "LIGHTNING_ORB_INTO"), CCombatActionBase::SetCombatAnimation(const CCharString&) @ 0x008574D0 (landed naming; the manifest
// "CTCInGameMenu::SetPDef" label is propagated), CCharString::~CCharString @ 0x0099EAE0. Own vtable 0x012830EC (rtti-vtables.tsv).
// Shape: `ret 8`; the landed 0x008CBCF0 constructor shape (sound-pair temporary zeroed from eax, a scoped named CCharString in the 8-byte frame)
// plus the default-constructed intelligent pointer member, whose vtable store is scheduled after the string constructor's pushes.
// The PDB header (CCreatureAction_SummonerLightningOrbInto.h) flattens the base; modelled locally (CCombatActionBase is 0x114 bytes in retail).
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
#define FABLE_RETAIL_CCREATUREACTION_SUMMONERLIGHTNINGORBINTO_CLASS
#define FABLE_RETAIL_VT_CCREATUREACTION_SUMMONERLIGHTNINGORBINTO
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_SummonerLightningOrbInto.h"
CCreatureAction_SummonerLightningOrbInto::CCreatureAction_SummonerLightningOrbInto(CThingCreatureBase& creature, CThing& target)
    : CCombatActionBase(creature, target, 150, CSoundPair())
{
    {
        CCharString name("LIGHTNING_ORB_INTO", -1);   // scoped named local (a bare temporary would reuse eax, GOTCHAS)
        SetCombatAnimation(name);
    }
}
