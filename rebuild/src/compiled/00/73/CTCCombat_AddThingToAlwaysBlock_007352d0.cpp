// CTCCombat::AddThingToAlwaysBlock(const CThing* thing) -- remember a thing the creature should always block: wrap it in an intelligent pointer and append it to AlwaysBlockThings unless it is already there
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members Object->Data, Count->Info are the header CCountedPointer's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007352D0, 97 bytes (112 with padding), `ret 4`.
// Label correction: catalog "CombatBlockingData_AddIfNew" -- Ego_r.pdb ?AddThingToAlwaysBlock@CTCCombat@@QAEXPBVCThing@@@Z;
//   caller 0x0089E05E.
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10, ::SetPItem 0x00A01B90, ::~CBaseIntelligentPointer
//   0x00A01C10 (CIntelligentPointer<const CThing> vtable 0x01237F1C), STLport __find(first, last, val,
//   random_access_iterator_tag) 0x007379D0 (__fastcall, unrolled), vector<CIntelligentPointer<const CThing> >::push_back
//   0x007398B0 (out of line).
// Layout: retail CTCCombat::AlwaysBlockThings at +0x54 (STLport vector: start +0x54, finish +0x58).
// Shape: the intelligent pointer is a named local (base ctor, derived vtable, SetPItem); `end()` is read once into edi
//   before the find and compared after it; STLport `find` inlined down to the `__find` call with the iterator tag
//   temporary in the dead argument slot (the tag has a user constructor: a value-initialised empty POD tag adds a
//   `mov byte ptr [esp+1Ch],0`); the derived destructor is implicit (straight base destructor call).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/007352d0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ?AddThingToAlwaysBlock@CTCCombat@@QAEXPBVCThing@@@Z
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
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_COMBAT_BLOCK_ADDITION_PASS33
#include "engine/ECombatAbilityDataType.h"
#include "engine/CTCCombat.h"

void CTCCombat::AddThingToAlwaysBlock(const CThing* thing)
{
    CIntelligentPointer<const CThing> pointer(thing);
    CIntelligentPointer<const CThing>* end = AlwaysBlockThings.end();
    if (std::find(AlwaysBlockThings.begin(), end, pointer)==end)
        AlwaysBlockThings.push_back(pointer);
}
