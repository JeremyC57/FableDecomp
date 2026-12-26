// Leaf: ??0CCreatureAction_SummonerFlameSlice@@QAE@AAVCThingCreatureBase@@AAVCThing@@@Z
// CCreatureAction_SummonerFlameSlice::CCreatureAction_SummonerFlameSlice(CThingCreatureBase&, CThing&) -- base CCombatActionBase(owner, target, 150, zeroed CSoundPair), own vtable (0x01264214), a default CIntelligentPointer at +0x114
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CBCA0, length 80 bytes.
// Callees: CCombatActionBase::CCombatActionBase(CThingCreatureBase&, CThing&, long, const CSoundPair&) @ 0x00857F30,
// CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10 (then the CIntelligentPointer vtable 0x01238C6C).
// Shape: the target argument is loaded into edx before the frame is set up; the sound pair is zeroed by its inline constructor
// (register-zeroed stack stores); the member pointer is constructed after the vtable store, addressed once in edi. `ret 8`.
// Class (account C, 2026-12-26): the shared headers in place of the local copies; the class table has retail's 81 slots.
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
#define FABLE_RETAIL_CCREATUREACTION_SUMMONERFLAMESLICE_PROTOTYPE
#define FABLE_RETAIL_VT_CCREATUREACTION_SUMMONERFLAMESLICE
#define FABLE_RETAIL_CCREATUREACTION_SUMMONERFLAMESLICE_FINISHACTION
#define FABLE_RETAIL_CCREATUREACTION_SUMMONERFLAMESLICE_CTOR_DECLARED
#define FABLE_RETAIL_CCREATUREACTION_SUMMONERFLAMESLICE_TARGETCTOR
#define FABLE_RETAIL_VT_CCOMBATACTIONBASE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCreatureAction_SummonerFlameSlice.h"
CCreatureAction_SummonerFlameSlice::CCreatureAction_SummonerFlameSlice(CThingCreatureBase& owner, CThing& target)
    : CCombatActionBase(owner, target, 150, CSoundPair())
    , PObstruction()
{
}
