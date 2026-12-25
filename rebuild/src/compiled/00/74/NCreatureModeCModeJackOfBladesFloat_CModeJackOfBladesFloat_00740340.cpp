// NCreatureMode::CModeJackOfBladesFloat::CModeJackOfBladesFloat(CThing& thing) -- CModeStandBase(thing), own vtable, the "JACK_OF_BLADES_FLOAT" filter, two null emitter pointers
// Leaf: ??0CModeJackOfBladesFloat@NCreatureMode@@QAE@AAVCThing@@@Z
// Respell (agent BEH57, 2026-12-07, R56-3): the made-up self ??0CModeJackOfBladesFloat@NCreatureMode@@QAE@PAVCThing@@@Z (CThing*) is the PDB
//   ??0CModeJackOfBladesFloat@NCreatureMode@@QAE@AAVCThing@@@Z (Ego_r + FableWin; CThing&): the parameter only, the base is still given the same pointer. Narrow
//   port on R37-2 / R51-C terms (local models unchanged; strict headers fail as at HEAD). Same bytes.
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00740340 (`ret 4`). Vtable 0x01267D10 = NCreatureMode::CModeJackOfBladesFloat (rtti-vtables.tsv).
// Callees: CModeStandBase::CModeStandBase(CThing*) @ 0x00861E00 (manifest label "CTCCreatureNavigation" is propagated;
// 0x008621A0 CModeStandBase::OnActivate sits beside it), CCharString @ 0x0099EBF0 / 0x0099E4B0 / operator= 0x0099EFB0 /
// ~ 0x0099EAE0, CRC @ 0x004014A0, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10 / SetPItem @ 0x00A01B90.
// Shape: the filter (vtable 0x01267568) is built from an implicit CCharString conversion of the literal (temporary
// re-addressed with lea, destroyed after the filter); its CRC is ONE `p ? .. : ..` pair of guards that VC folds into a
// single null test; then the remaining init-list members in declaration order.
// Layout (retail): CModeStandBase 0x68, Filter +0x68 (CAnimFilterOfGroup 0xc), members after it as declared below
// (PDB order and sizes; CIntelligentPointer<CThing> is 8 bytes, vptr 0x01238C6C + item).
// Class (account C, 2026-12-24): the shared engine/NCreatureMode_CModeJackOfBladesFloat.h in place of the local copies; the class table 0x01267d10 has retail's 12 slots.
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_MODE_JACK_OF_BLADES_FLOAT_PASS33
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "engine/NCreatureMode_CModeJackOfBladesFloat.h"
namespace NCreatureMode {
CModeJackOfBladesFloat::CModeJackOfBladesFloat(CThing& thing)
    : CModeStandBase(thing), Filter("JACK_OF_BLADES_FLOAT")
{
}
}
