// Leaf: ??$transform@PAV?$CIntelligentPointer@VCThing@@@@V?$back_insert_iterator@V?$vector@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@@std@@VCGetThingFromIntelligentPointer@?A0xe3e9daef@@@std@@YI?AV?$back_insert_iterator@V?$vector@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@@0@PAV?$CIntelligentPointer@VCThing@@@@0V10@VCGetThingFromIntelligentPointer@?A0xe3e9daef@@@Z
// Flags: /Gr /Os
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_STLP_BACK_INSERTER
#define FABLE_RETAIL_STLP_REMOVE_COPY_IF
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
// FableWin's tc_trap.obj uses this anonymous functor for both input ranges.
namespace {
class CGetThingFromIntelligentPointer {
public:
    const CThing* operator()(const std::pair<CIntelligentPointer<CThing>, long>& entry) const {
        return entry.first.Get();
    }
    const CThing* operator()(const CIntelligentPointer<CThing>& entry) const {
        return entry.Get();
    }
};
}
#define FABLE_RETAIL_STLP_TRANSFORM_PASS30
#include "stlport/fable_algorithm.h"
typedef CIntelligentPointer<CThing> Entry;
typedef std::vector<const CThing*> Output;
typedef std::back_insert_iterator<Output> Inserter;

#pragma optimize("y", off)
#ifndef FABLE_TEST_LINK_SUBJECT
template Inserter FABLE_FASTCALL std::transform(Entry*, Entry*, Inserter, CGetThingFromIntelligentPointer);
#endif

// Fidelity: the native back-inserter assignment keeps its owner frame settings.
#pragma optimize("y", on)
