// CScreenEffectPriorityStack::CThingGraphicArgPasser::CThingGraphicArgPasser(CThing* thing, bool bypassSet) -- remember the thing in an intelligent pointer and the bypass flag
// Leaf: ??0CThingGraphicArgPasser@CScreenEffectPriorityStack@NScreenEffect@@QAE@PAVCThing@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A2F00, 39 bytes. Callees: CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10, SetPItem 0x00A01B90; vtable 0x01238C6C = CIntelligentPointer<CThing>.
// Pick-any: the body is the inline constructor of engine/NScreenEffect_CScreenEffectPriorityStack.h; other units (0x0079D360, 0x008A9880) emit it too.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_ARGPASSER
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/NScreenEffect_CScreenEffectPriorityStack.h"

// Fidelity: scaffolding, not retail: the smallest out-of-line use of the inline constructor, with inline expansion switched off for this one
// helper, so that this object emits it as a pick-any COMDAT (the form of the landed 0x0041C780). Nothing calls it.
namespace {
#pragma inline_depth(0)
void ReferenceThingGraphicArgPasserCtor(CThing* thing)
{
    NScreenEffect::CScreenEffectPriorityStack::CThingGraphicArgPasser passer(thing, true);
}
#pragma inline_depth()
}
