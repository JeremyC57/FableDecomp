// Leaf: ??$transform@PAU?$pair@V?$CIntelligentPointer@VCThing@@@@J@std@@V?$back_insert_iterator@V?$vector@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@@2@VCGetThingFromIntelligentPointer@?A0x41805ebe@@@std@@YI?AV?$back_insert_iterator@V?$vector@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@@0@PAU?$pair@V?$CIntelligentPointer@VCThing@@@@J@0@0V10@VCGetThingFromIntelligentPointer@?A0x41805ebe@@@Z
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
typedef std::pair<CIntelligentPointer<CThing>, long> Entry;
typedef std::vector<const CThing*> Output;
typedef std::back_insert_iterator<Output> Inserter;

#pragma optimize("y", off)
#ifndef FABLE_TEST_LINK_SUBJECT
template Inserter FABLE_FASTCALL std::transform(Entry*, Entry*, Inserter, CGetThingFromIntelligentPointer);
#endif

// Fidelity: the native back-inserter assignment keeps its owner frame settings.
#pragma optimize("y", on)
