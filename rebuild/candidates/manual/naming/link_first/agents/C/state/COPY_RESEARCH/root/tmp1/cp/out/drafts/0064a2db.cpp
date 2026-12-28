// 0064a2db NPlayerGui::CDrawPerceivers::AddPerceivingThing
// Flags: /O1 /Oy-
// Leaf: ?AddPerceivingThing@CDrawPerceivers@NPlayerGui@@QAEXAAVCThing@@@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// B_SH_FIND_LONG (2026-12-22): ported from its local list model to the shared headers, as 0x0064639C; its copy of std::find 0x00655CDC now equals the home. Bytes unchanged.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_FIND_INPUT_NOINLINE_FORWARDER
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_DECL_PASS26
#include "fable_compiler.h"
#pragma optimize("ty", on)
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
template<> inline CIntelligentPointer<const CThing>::CIntelligentPointer(const CThing* pointer) { SetPointer(pointer); }   // 0x0056C860, speed code
class CThing;   // the next declaration: gives this type's deleting destructor 0x0048A4F0 the speed mode
#pragma optimize("s", on)
#pragma optimize("y", off)
#include "stlport/fable_algorithm.h"
#include "engine/NPlayerGui_CDrawPerceivers.h"

void NPlayerGui::CDrawPerceivers::AddPerceivingThing(CThing& thing)
{
    if (std::find(Things.begin(), Things.end(), &thing) == Things.end()) {
        CIntelligentPointer<const CThing> pointer(&thing);
        Things.push_back(pointer);
    }
}
