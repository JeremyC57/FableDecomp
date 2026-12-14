#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
// Leaf: ?GetPerceivedThings@CDrawPerceivers@NPlayerGui@@QAEXAAV?$vector@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@@Z
// Flags: /Gr
#define FABLE_RETAIL_TRAP_PERCEIVED_THINGS_PASS32
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/NPlayerGui_CDrawPerceivers.h"
#define FABLE_RETAIL_POINTER_ACCESS_PASS33
#include "engine/CBaseIntelligentPointerAccess.h"


#pragma optimize("",on)

// Fidelity: the shared list-iterator copies retain their speed-mode owner settings.
// Inline-budget: size mode and frame pointers are limited to the 53-byte retail caller.
#pragma optimize("y", off)
#pragma optimize("s", on)
void NPlayerGui::CDrawPerceivers::GetPerceivedThings(std::vector<const CThing*>& things) {
    for (std::list<CIntelligentPointer<const CThing> >::iterator it = Things.begin(); it != Things.end(); ++it) {
        things.push_back(it->Get());
    }
}

#pragma optimize("", on)
