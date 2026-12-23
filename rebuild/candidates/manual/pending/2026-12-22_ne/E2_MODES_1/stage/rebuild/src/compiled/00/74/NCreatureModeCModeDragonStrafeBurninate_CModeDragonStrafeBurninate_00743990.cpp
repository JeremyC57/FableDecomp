// NCreatureMode::CModeDragonStrafeBurninate::CModeDragonStrafeBurninate(CThing*) -- CModeDragonFlying(thing), own vtable, Timer = 0, a null beam-effect pointer, then the inherited filter re-pointed at "STRAFE_BURNINATE"
// Leaf: ??0CModeDragonStrafeBurninate@NCreatureMode@@QAE@AAVCThing@@@Z
// Naming (agent BEH58 rM4, 2026-12-07; R56-3 caller census): the row-local model of the base ctor 0x007437C0 now spells the PDB
//   ??0CModeDragonFlying@NCreatureMode@@QAE@AAVCThing@@@Z (Ego_r + FableWin; that row's new self), and this row's own self is respelt from the
//   made-up `CThing*` form to the PDB ??0CModeDragonStrafeBurninate@NCreatureMode@@QAE@AAVCThing@@@Z (Ego_r + FableWin); signature only, the same
//   pointer passed on (R37-2 / R51-C). Bytes unchanged.
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00743990 (`ret 4`). Vtable 0x01268718 = NCreatureMode::CModeDragonStrafeBurninate.
// Callees: CModeDragonFlying::CModeDragonFlying(CThing*) @ 0x007437C0, CBaseIntelligentPointer::CBaseIntelligentPointer
// @ 0x00A01B10, CCharString(const char*, long) @ 0x0099EBF0, operator= @ 0x0099EFB0, ~CCharString @ 0x0099EAE0,
// CRC @ 0x004014A0.
// Layout (retail): CModeDragonFlying 0x94 (Filter +0x38: Group +0x3c, GroupCRC +0x40), Timer +0x94,
// PBeamWeaponEffect +0x98 (CIntelligentPointer<CThing>, vtable 0x01238C6C).
// Shape: the init list (Timer, the pointer) runs before the body; the body hands an implicit CCharString conversion
// of the literal to the filter's inline SetCurrentGroupName (assign + CRC, no filter vtable store).
// Shared headers (editor ED2, 2026-12-23): CModeDragonStrafeBurninate, CModeDragonFlying, CModeBase, CIntelligentPointer, CCharString and CAnimFilterOfGroup from engine/; were local classes.
//   The class declares no destructor (opt-in): both PDBs flag it as compiler-generated, and slot 0 of table 0x01268718 (0x00743A40) holds it expanded.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CANIMFILTEROFGROUP_SETCURRENTGROUPNAME_INLINE
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#define FABLE_RETAIL_CMODEBASE_CTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_INLINE_DTOR
#define FABLE_RETAIL_DRAGONBASE_LIFETIME_PASS29
#define FABLE_RETAIL_DRAGON_FLYING_PROTECTED_PASS30
#define FABLE_RETAIL_CMODEDRAGONSTRAFEBURNINATE_IMPLICIT_DTOR
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "engine/NCreatureMode_CModeDragonStrafeBurninate.h"

namespace NCreatureMode {

CModeDragonStrafeBurninate::CModeDragonStrafeBurninate(CThing& thing)
    : CModeDragonFlying(thing)
    , Timer(0)
{
    Filter.SetCurrentGroupName("STRAFE_BURNINATE");
}

}
