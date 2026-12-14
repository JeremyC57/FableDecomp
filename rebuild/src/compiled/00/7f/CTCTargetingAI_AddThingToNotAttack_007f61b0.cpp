// CTCTargetingAI::AddThingToNotAttack(CThing* thing) -- append the thing to the "things not to attack" list unless it is already on it
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007F61B0, length 78 bytes (caller 0x00747D3B).
// Callees: CTCTargetingAI::IsThingValidTarget(const CThing&) const @ 0x007F6170 (landed: true unless the thing is on the list),
// CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10, SetPItem @ 0x00A01B90,
// list<CIntelligentPointer<CThing> >::push_back(const T&) @ 0x004BA4E0, ~CBaseIntelligentPointer @ 0x00A01C10.
// Vtable 0x01238C6C = CIntelligentPointer (rtti-vtables.tsv).
// Label correction: the chunk calls this CTCSolidToThing::AddThingNotSolidTo (propagated from the byte-identical shape
// at 0x00770FA0); CTCSolidToThing is 0x1c bytes, while the list here is read at +0x48 = PDB CTCTargetingAI
// ThingsToNotAttack, and the guard is the landed CTCTargetingAI::IsThingValidTarget.
// NF537 (2026-11-30; unit 007f6170): the callee respelled with 0x007F6170's self to Ego_r.pdb / FableWin.pdb
//   ?IsThingValidTarget@CTCTargetingAI@@QBE_NABVCThing@@@Z (was the made-up ?IsThingAttackable@CTCTargetingAI@@QBE_NPBVCThing@@@Z); the call
//   passes the reference (`IsThingValidTarget(thing)`, the same pushed address).
// Shape: as CTCSolidToThing::AddThingNotSolidTo 0x00770FA0 -- an 8-byte stack CIntelligentPointer built by its inline
// converting constructor, pushed by reference and destroyed through the base destructor.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/007f61b0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?AddThingToNotAttack@CTCTargetingAI@@QAEXAAVCThing@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_DECL_PASS26
#define FABLE_RETAIL_CTCTARGETINGAI_ATTACK
#include "engine/CThing.h"
#include "engine/CTargetingDef.h"
#include "engine/CTCTargetingAI.h"

void CTCTargetingAI::AddThingToNotAttack(CThing& thing)
{
    if (IsThingValidTarget(thing))
        ThingsToNotAttack.push_back(&thing);
}
