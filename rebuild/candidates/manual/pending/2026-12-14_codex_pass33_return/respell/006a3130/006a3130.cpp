// Leaf: ??$__uninitialized_copy@PAUCThingGraphicArgPasser@CScreenEffectPriorityStack@NScreenEffect@@PAU123@@std@@YIPAUCThingGraphicArgPasser@CScreenEffectPriorityStack@NScreenEffect@@PAU123@00ABU__false_type@0@@Z
// Flags: /O2 /Oy /W3
// Inline-budget: the 006A3950 and 006A3A70 vector insertions call these
// helpers out of line and expand the element copy inside each helper.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_ARGPASSER
#include "engine/NScreenEffect_CScreenEffectPriorityStack.h"
typedef NScreenEffect::CScreenEffectPriorityStack::CThingGraphicArgPasser Entry;
template Entry* __fastcall std::__uninitialized_copy(Entry*, Entry*, Entry*, const std::__false_type&);
