// NPlayerGui::CDrawPerceivers::RemovePerceivingThing(CThing& thing) -- find the thing in Things (+0x3C) and erase its entry when present
// Leaf: ?RemovePerceivingThing@CDrawPerceivers@NPlayerGui@@QAEXAAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0064639C, 69 bytes; frame-pointer size TU. Reached through the thunk 0x00437900 of CPlayerGui.
// Callees: std::find 0x00655CDC (`__fastcall`, forwards to __find 0x0065575F with an input-iterator tag), list::erase(iterator) 0x006550E2.
// Name: Ego_r.pdb / FableWin.pdb; 0x00437900 already binds it.
// B_SH_FIND_LONG (2026-12-22): the row-local list model is gone; the shared std::list, std::find and engine/NPlayerGui_CDrawPerceivers.h are used. Bytes unchanged.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_FIND_INPUT_NOINLINE_FORWARDER
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#include "engine/CThing.h"
#include "engine/NPlayerGui_CDrawPerceivers.h"
#pragma optimize("s", on)      // after the headers: _List_iterator_base::operator!= (no template) keeps its speed body 0x0041C7C0

void NPlayerGui::CDrawPerceivers::RemovePerceivingThing(CThing& thing)
{
    std::list<CIntelligentPointer<const CThing> >::iterator it = std::find(Things.begin(), Things.end(), &thing);
    if (it != Things.end())
        Things.erase(it);
}
