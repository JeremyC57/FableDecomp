// public: virtual __thiscall CIntelligentPointer<class CThing>::~CIntelligentPointer<class CThing>(void)
// Leaf: ??1?$CIntelligentPointer@VCThing@@@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0043E0A0.
// Free-function forwarder VC7.1 tail-calls (`jmp rel32`): same signature, no cleanup.
#pragma inline_depth(0)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CThing;
namespace {
void DestroyOne(CIntelligentPointer<CThing>* pointer)
{
    pointer->CIntelligentPointer<CThing>::~CIntelligentPointer();
}
}
