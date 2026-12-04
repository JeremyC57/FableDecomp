// Leaf: ?_M_insert_overflow@?$vector@UPerEffectInfo@CTCUnholyPower@@V?$allocator@UPerEffectInfo@CTCUnholyPower@@@std@@@std@@IAEXPAUPerEffectInfo@CTCUnholyPower@@ABU34@ABU__false_type@2@I_N@Z
// Flags: /Gr
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCUNHOLYPOWER_CANCELFORCUTSCENE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_SPELL_EFFECT_COPY_PASS31
#define FABLE_RETAIL_CTCUNHOLYPOWER_IMPLICIT_INFO_DTORS
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#include "engine/CThing.h"
#include "engine/CTCUnholyPower.h"

namespace std {
// The parameter names below are looked up in the vector member scope.
template void vector<CTCUnholyPower::PerEffectInfo>::_M_insert_overflow(
    iterator, const value_type&, const __false_type&, size_type, bool);
}
