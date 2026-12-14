// CTCSolidToThing::AddThingNotSolidTo(const CThing* thing) -- append the thing to the not-solid-to list unless it is already there
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00770FA0, length 78 bytes (28 callers).
// Callees: CTCSolidToThing::IsSolidToThing(const CThing*) @ 0x00770DE0 (true when the list is empty or does not hold the
// thing), CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10, SetPItem @ 0x00A01B90,
// vector<CIntelligentPointer<CThing const> >::push_back(const T&) @ 0x007398B0, ~CBaseIntelligentPointer @ 0x00A01C10.
// Vtable 0x01237F1C = CIntelligentPointer (rtti-vtables.tsv): the inlined derived constructor's store.
// Layout: Ego_r.pdb CTCSolidToThing (0x1c bytes): NotSolidToThings (vector<CIntelligentPointer<CThing const> >) +0x0c.
// Shape: an 8-byte stack CIntelligentPointer built by its inline converting constructor (base constructor, own
// vtable, SetPItem), pushed by reference and destroyed through the base destructor (the compiler-generated derived
// destructor drops the vtable reset).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00770fa0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ?AddThingNotSolidTo@CTCSolidToThing@@QAEXPBVCThing@@@Z
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_DIRECT
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/targeting_algorithms.h"
class CThing;
#include "engine/CThing.h"
#define FABLE_RETAIL_CTCSOLIDTOTHING
#define FABLE_RETAIL_CTCSOLIDTOTHING_ISSOLIDTOTHING
#define FABLE_RETAIL_CTCSOLIDTOTHING_ORIGINAL_MEMBERS
#include "engine/CTCSolidToThing.h"

void CTCSolidToThing::AddThingNotSolidTo(const CThing* thing)
{
    if (IsSolidToThing(thing))
        NotSolidToThings.push_back(CIntelligentPointer<const CThing>(thing));
}
