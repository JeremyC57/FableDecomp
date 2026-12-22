// Leaf: ?RemovePerceivingThing@CDrawPerceivers@NPlayerGui@@QAEXAAVCThing@@@Z
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_EQUAL_RAW
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_ERASE_DECL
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
