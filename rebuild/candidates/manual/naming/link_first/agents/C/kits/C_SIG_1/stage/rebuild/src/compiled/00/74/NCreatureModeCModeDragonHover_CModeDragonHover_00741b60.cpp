// NCreatureMode::CModeDragonHover::CModeDragonHover(CThing* thing) -- CModeStandBase(thing), own vtable, the "HOVER" filter, a null target pointer, UseHeadTurning = true
// Leaf: ??0CModeDragonHover@NCreatureMode@@QAE@AAVCThing@@@Z
// Naming (agent BEH standbase run, 2026-12-06; T3 nf314): the row-local model now spells CModeStandBase::CModeStandBase(CThing&) 0x00861E00 = ??0CModeStandBase@@QAE@AAVCThing@@@Z, as both PDB name sets do (was the `CThing*` / global-namespace spelling; NAME_FIXES). Rename only: the object equals HEAD's under that map.
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00741B60 (`ret 4`). Vtable 0x0126845C = NCreatureMode::CModeDragonHover (rtti-vtables.tsv).
// Callees: CModeStandBase::CModeStandBase(CThing*) @ 0x00861E00 (manifest label "CTCCreatureNavigation" is propagated;
// 0x008621A0 CModeStandBase::OnActivate sits beside it), CCharString @ 0x0099EBF0 / 0x0099E4B0 / operator= 0x0099EFB0 /
// ~ 0x0099EAE0, CRC @ 0x004014A0, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10 / SetPItem @ 0x00A01B90.
// Shape: the filter (vtable 0x01267568) is built from an implicit CCharString conversion of the literal (temporary
// re-addressed with lea, destroyed after the filter); its CRC is ONE `p ? .. : ..` pair of guards that VC folds into a
// single null test; then the remaining init-list members in declaration order.
// Layout (retail): CModeStandBase 0x68, Filter +0x68 (CAnimFilterOfGroup 0xc), members after it as declared below
// (PDB order and sizes; CIntelligentPointer<CThing> is 8 bytes, vptr 0x01238C6C + item).
class CThing;
class CBaseObject;

#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#include "fable_string.h"
#include "engine/CAnimFilterOfGroup.h"

class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"


struct CModeStandBase {                    // retail sizeof 0x68 (CModeBase 0x1c + the stand-mode members)
    virtual void v00();
    unsigned char _body[0x64];
    CModeStandBase(CThing& thing);         // 0x00861E00
};

namespace NCreatureMode {

class CModeDragonHover : public CModeStandBase { public:   // vtable 0x0126845C
    CAnimFilterOfGroup  Filter;            // +0x68
    CIntelligentPointer<CThing> PTarget;           // +0x74
    bool                UseHeadTurning;    // +0x7c
    virtual void v00();
    CModeDragonHover(CThing& thing);
};

CModeDragonHover::CModeDragonHover(CThing& thing)
    : CModeStandBase(thing)
    , Filter("HOVER")
    , UseHeadTurning(true)
{
}

}