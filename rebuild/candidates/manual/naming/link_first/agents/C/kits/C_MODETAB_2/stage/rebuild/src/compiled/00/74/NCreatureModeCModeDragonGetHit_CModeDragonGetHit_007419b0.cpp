// NCreatureMode::CModeDragonGetHit::CModeDragonGetHit(CThing*) -- CModeStandBase(thing), own vtable, the "GET_HIT" animation-group filter, a null target pointer, Timer = 0
// Leaf: ??0CModeDragonGetHit@NCreatureMode@@QAE@AAVCThing@@@Z
// Naming (agent BEH standbase run, 2026-12-06; T3 nf314): the row-local model now spells CModeStandBase::CModeStandBase(CThing&) 0x00861E00 = ??0CModeStandBase@@QAE@AAVCThing@@@Z, as both PDB name sets do (was the `CThing*` / global-namespace spelling; NAME_FIXES). Rename only: the object equals HEAD's under that map.
// Naming (NF455, r454b): the constructor takes `CThing&`, ??0CModeDragonGetHit@NCreatureMode@@QAE@AAVCThing@@@Z as both PDB name sets spell it (was ??0CModeDragonGetHit@NCreatureMode@@QAE@PAVCThing@@@Z); a reference passes the same pointer, so the object is unchanged.
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) @ 0x007419B0, 135 bytes (`ret 4`). Vtable 0x012683E4 = NCreatureMode::CModeDragonGetHit.
// Callees: CModeStandBase::CModeStandBase(CThing*) @ 0x00861E00 (manifest "CTCCreatureNavigation" is propagated),
// CCharString @ 0x0099EBF0 / 0x0099E4B0 / operator= 0x0099EFB0 / ~ 0x0099EAE0, CRC @ 0x004014A0,
// CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10.
// Layout (retail, PDB offsets -4 nowhere here): base 0x68, Filter +0x68 (CAnimFilterOfGroup, vtable 0x01267568),
// PTarget +0x74 (CIntelligentPointer<CThing>, vtable 0x01238C6C), Timer +0x7c.
// Shape: the filter is built from an implicit CCharString conversion of the literal (the temporary is re-addressed
// with lea and destroyed after the filter); the intelligent pointer's base ctor then its vtable store; Timer last.
// Class (account C, 2026-12-24): the shared engine/NCreatureMode_CModeDragonGetHit.h in place of the local copies; the class table 0x012683e4 has retail's 12 slots.
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "engine/NCreatureMode_CModeDragonGetHit.h"
namespace NCreatureMode {
CModeDragonGetHit::CModeDragonGetHit(CThing& thing)
    : CModeStandBase(thing), Filter("GET_HIT"), Timer(0)
{
}
}
