// NAnimationEvents::CManager::GetEvents(void* a, void* b) -- when the flag at +0x3d is set, the first pass (@ 0x006F91E0, on `this` with ecx passed straight through); then the second pass (@ 0x006F9B50)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006F9BB0, length 40 bytes.
// Callees: the two passes @ 0x006F91E0 and @ 0x006F9B50, both members on `this` taking (a, b); the manifest labels ("CManager::GetEmbeddedEventNames" and a Game_ helper)
// are propagated. Shape: the arguments are kept in ebx/edi, the flag byte is tested through al, the first call relies on ecx still holding `this`, the second
// reloads it from esi. The chunk label "CEnginePrimitiveManager2DAnimatedMeshes::RenderSubPrimitive" is propagated (the 0x006Fxxxx module is game code); the
// class is named by address.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/006f9bb0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetEvents@CManager@NAnimationEvents@@UBEXKAAV?$vector@U?$pair@VCCharString@@M@std@@V?$allocator@U?$pair@VCCharString@@M@std@@@2@@std@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_EMBEDDED_ANIMATION_EVENTS_PASS33
#define FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29
#define FABLE_RETAIL_CSMALLVECTOR_CONST_ACCESS
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/NAnimationEvents_CManager.h"

void NAnimationEvents::CManager::GetEvents(unsigned long anim, std::vector<std::pair<CCharString,float> >& events) const
{
    if (UseEmbeddedEvents)
        GetEmbeddedEvents(anim,events);
    GetExtraEvents(anim,events);
}
