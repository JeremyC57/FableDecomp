// Leaf: ?push_back@?$vector@UPerEffectInfo@CTCUnholyPower@@V?$allocator@UPerEffectInfo@CTCUnholyPower@@@std@@@std@@QAEXABUPerEffectInfo@CTCUnholyPower@@@Z
// Flags: /Gr
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCUNHOLYPOWER_CANCELFORCUTSCENE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_SPELL_EFFECT_COPY_PASS31
#define FABLE_RETAIL_CTCUNHOLYPOWER_IMPLICIT_INFO_DTORS
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "engine/CThing.h"
#include "engine/CTCUnholyPower.h"

namespace std {
template void vector<CTCUnholyPower::PerEffectInfo>::push_back(const value_type&);
}
