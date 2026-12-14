//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   NPlayerGui::CDrawPerceivers::GetPerceivedThings(std::vector<const CThing*>*) -- append the item of every intelligent pointer in the perceiving list to the output vector
//   Retail: Fable.exe (TLC, VC7.1) function @ 0x0064D3A5, length 53 bytes.
//   Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (on each node's value at +8), vector<const CThing*>::push_back(const CThing* const&) @ 0x0049C450
//   (the landed retail push_back for 4-byte elements; the item is a frame local whose address is passed).
//   Layout: PDB CDrawPerceivers: Things (list) at +0x40, retail +0x3c. Shape: a frame-pointer size TU; the node is compared with the head register
//   on entry and re-read from the member after the calls; the output vector pointer is reloaded from its argument slot for the call.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/0078891d/respell/0064d3a5 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
