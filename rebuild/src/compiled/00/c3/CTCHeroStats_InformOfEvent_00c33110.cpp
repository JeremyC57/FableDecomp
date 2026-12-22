// CCodaObjectBase::operator delete[](void*) -- the array form frees through CodaFree
// Leaf: ??_VCCodaObjectBase@@SAXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C33110.
// Name: GameCODA SDK, CODAApi.lib SalPlatform.obj: ??3 and ??_V of CCodaObjectBase are two 5-byte `jmp _CodaFree` bodies; ??3 is the landed 0x00C33100. Called from the clean-up of
//   `new CSalSw2DVoice[n]` / `new CSalSw3DVoice[n]`.
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#include "engine/CCodaObjectBase.h"

namespace {   // Fidelity: scaffolding, not retail (the smallest use of the inline operator, so that this object emits it; never called)
void (__cdecl* const Use)(void*) = &CCodaObjectBase::operator delete[];
void (__cdecl* Get())(void*) { return Use; }
}
