// NCreatureMode::CModeBriarRoseConcentrate::CModeBriarRoseConcentrate(CThing*, CThingCreatureBase*, bool) -- mode ctor: "POWER_UP" filter, PTarget = target, Imposter = flag, Timer left unset
// Leaf: ??0CModeBriarRoseConcentrate@NCreatureMode@@QAE@AAVCThing@@AAVCThingCreatureBase@@_N@Z
// Naming (agent BEH standbase run, 2026-12-06; T3 nf314): the row-local model now spells CModeStandBase::CModeStandBase(CThing&) 0x00861E00 = ??0CModeStandBase@@QAE@AAVCThing@@@Z, as both PDB name sets do (was the `CThing*` / global-namespace spelling; NAME_FIXES). Rename only: the object equals HEAD's under that map.
// Naming (NF157, 2026-11-20; PRIORITY q11876 / q11882): in place in the row's local model: the constructor takes both things by reference, as
//   Ego_r.pdb 0x00830DF0 and FableWin.pdb 0x0280A420 spell this 3-argument overload
//   (??0CModeBriarRoseConcentrate@NCreatureMode@@QAE@AAVCThing@@AAVCThingCreatureBase@@_N@Z; was PAV/PAV pointer stand-ins). The row's local
//   CModeStandBase (0x00861E00) and PTarget stand-ins still take pointers, so the body passes &thing / &target (same bytes). Its only landed
//   caller 0x008C1C30 already binds this spelling (NF147, engine/NCreatureMode_CModeBriarRoseConcentrate.h _CTOR).
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) @ 0x008E78C0, 216 bytes (`ret 0Ch`). Vtable 0x01268548 (NCreatureMode::CModeBriarRoseConcentrate).
// Callees: CModeStandBase::CModeStandBase(CThing*) 0x00861E00; CCharString(const char*, long) 0x0099EBF0,
// CCharString() 0x0099E4B0, operator= 0x0099EFB0, ~CCharString 0x0099EAE0; CRC 0x004014A0;
// CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10, CBaseIntelligentPointer::SetPItem 0x00A01B90.
// Layout (PDB CModeBriarRoseConcentrate, 0xA8; retail 0xA4 because the STLport vector is 12 bytes, not the PDB's 16):
// Filter +0x68 (CAnimFilterOfGroup, vtable 0x01267568), Timer +0x74, PTarget +0x78
// (CIntelligentPointer<CThingCreatureBase>, vtable 0x0123E7D8), Imposters +0x80 (vector<CIntelligentPointer<CThing>>),
// Imposter +0x8c (bool), PDef +0x90 (CDefPointer<const CBriarRoseDef>), PBodyEffect +0x94, PSwordEffect +0x9c
// (CIntelligentPointer<CThing>, vtable 0x01238C6C).
// Shape: the overload of 0x00741EE0 that takes the target and the imposter flag; Timer is NOT initialised
// here (no store to +0x74); PTarget goes through the inline one-argument ctor (base ctor, vtable, SetPItem);
// the flag byte is loaded before the vector's zero stores (init-list order); the vector is the STLport _Vector_base +
// _STLP_alloc_proxy model (three zero words from the shared ebx); Imposter / PDef interleave with the next
// member's `lea`.
// Class (account C, 2026-12-24): the shared engine/NCreatureMode_CModeBriarRoseConcentrate.h in place of the local copies; the class table 0x01268548 has retail's 12 slots.
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_CMODEBRIARROSECONCENTRATE_ALLOC_DECLS
#define FABLE_RETAIL_NCREATUREMODE_CMODEBRIARROSECONCENTRATE_CTOR
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/NCreatureMode_CModeBriarRoseConcentrate.h"
namespace NCreatureMode {
CModeBriarRoseConcentrate::CModeBriarRoseConcentrate(CThing& thing, CThingCreatureBase& target, bool imposter)
    : CModeStandBase(thing), Filter("POWER_UP"), PTarget(&target), Imposter(imposter)
{
}
}
