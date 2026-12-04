// Leaf: ??0PerEffectInfo@CTCDivineWrath@@QAE@ABU01@@Z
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

// The original spell module also emits this registered 105-byte push_back.
// Its normal construction path emits the 65-byte inline record copy.
namespace std {
template void vector<CTCDivineWrath::PerEffectInfo>::push_back(const value_type&);
}
