// NCreatureMode::CModeJackOfBladesScream::SetSwordObject(CThing*) -- PSword pointed at the sword, InitialSwordPos = the sword's position
// Leaf: ?SetSwordObject@CModeJackOfBladesScream@NCreatureMode@@QAEXAAVCThing@@@Z
// Naming (NF157, 2026-11-20; PRIORITY q11884): the sword is a reference, as Ego_r.pdb 0x008186E0 and FableWin.pdb 0x0284C0B0 spell it
//   (?SetSwordObject@CModeJackOfBladesScream@NCreatureMode@@QAEXAAVCThing@@@Z; was PAVCThing); the body takes its address for the row's
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D7370, 109 bytes (`ret 4`).
// Callees: CBaseIntelligentPointer: ctor 0x00A01B10, SetPItem 0x00A01B90, GetPItem 0x00A01B50, ~ 0x00A01C10;
// CThing::GetPos @ 0x004C73D0.
// Layout: Ego_r.pdb CModeJackOfBladesScream (offsets equal retail): Filter +0x68, PSword +0x74 (CIntelligentPointer<CThing>,
// vtable 0x01238C6C), InitialSwordRHS +0x7c, SwordFalling +0x94, SwordFallTimer +0x98, PEmitter +0x9c,
// SwordFallPos +0xa4, InitialSwordPos +0xb0.
// Shape: `PSword = CIntelligentPointer<CThing>(sword)` (8-byte frame temporary, inline operator= that takes GetPItem() into a local BEFORE SetPItem: retail calls GetPItem before forming the member address; the direct `SetPItem(other.GetPItem())` puts the `lea edi` first),
// then the position copied word by word through the pointer's inline operator-> (the member address stays in edi).
// Class (account C, 2026-12-24): the shared engine/NCreatureMode_CModeJackOfBladesScream.h and the shared CThing, CIntelligentPointer in place of the local copies.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_GETRIGHT_OUTOFLINE
#define FABLE_RETAIL_CRIGHTHANDEDSET_SET
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/NCreatureMode_CModeJackOfBladesScream.h"
void NCreatureMode::CModeJackOfBladesScream::SetSwordObject(CThing& sword)
{
    PSword = CIntelligentPointer<CThing>(&sword);
    InitialSwordPos = PSword->GetPos();
}
