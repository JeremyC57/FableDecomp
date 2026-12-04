// Leaf: ?push_back@?$vector@UPerEffectInfo@CTCDivineWrath@@V?$allocator@UPerEffectInfo@CTCDivineWrath@@@std@@@std@@QAEXABUPerEffectInfo@CTCDivineWrath@@@Z
// Flags: /Gr
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_SPELL_EFFECT_COPY_PASS31
#define FABLE_RETAIL_CTCDIVINEWRATH_IMPLICIT_INFO_DTORS
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "engine/CThing.h"
#include "engine/CTCDivineWrath.h"

namespace std {
template void vector<CTCDivineWrath::PerEffectInfo>::push_back(const value_type&);
}
