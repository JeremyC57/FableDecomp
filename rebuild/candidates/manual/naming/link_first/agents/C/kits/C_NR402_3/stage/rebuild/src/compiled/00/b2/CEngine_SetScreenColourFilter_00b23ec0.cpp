// Leaf: ?SetScreenColourFilter@CEngine@@UAEXABVCEngineColourFilterSettings@@@Z
// NF557 (2026-11-30, NF554-1 slot-named row): ported onto engine/CEngine.h (declaration line 182, virtual, slot 61; opt-in FABLE_RETAIL_CENGINE
//   + FABLE_RETAIL_CENGINE_OVERRIDES) with the PDB parameter class engine/CEngineColourFilterSettings.h (0x20 bytes, asserted); Ego_r.pdb /
//   FableWin.pdb ?SetScreenColourFilter@CEngine@@UAEXABVCEngineColourFilterSettings@@@Z. Second check: Ego_r's twin 0x009AE2C0 tests the
//   same +0x0C lock byte and copies 8 dwords to +0x10 (`ret 4`). Was ?SetScreenColourFilter@CEngine@@QAEXABUSScreenColourFilter@@@Z.
// CEngine::SetScreenColourFilter(const CEngineColourFilterSettings&) -- hand the 32-byte filter settings to the colour-filter component (0x01436E40), which copies them unless its ForceColourFilter (+0x0C) is set
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B23EC0, length 35 bytes.
// Callees: none. Shape: a 32-byte POD assignment is `mov ecx,8 ; rep movsd` (esi = the argument, edi = Settings +0x10); ForceColourFilter is tested first
// and the registers are only saved on the copy path. A virtual member whose `this` is unused (`ret 4`).
#define FABLE_RETAIL_CENGINE
#define FABLE_RETAIL_CENGINE_OVERRIDES
#include "engine/CEngineInterpolationInfo.h"
#include "engine/CEngineColourFilterSettings.h"
#include "engine/CEngine.h"
#define FABLE_RETAIL_CENGINESCREENEFFECTCOLOURFILTER
#define FABLE_RETAIL_CENGINESCREENEFFECTCOLOURFILTER_MEMBERS
#include "engine/CEngineScreenEffectColourFilter.h"

namespace NEngineInternal { extern CEngineScreenEffectColourFilter* GPScreenEffectColourFilter; }   // 0x01436E40

// ?SetFilterSettings@CEngineScreenEffectColourFilter@@QAEXABVCEngineColourFilterSettings@@@Z: Fable.exe has no copy of its own, expanded here.
inline void CEngineScreenEffectColourFilter::SetFilterSettings(const CEngineColourFilterSettings& settings)
{
    if (!ForceColourFilter)
        Settings = settings;
}

void CEngine::SetScreenColourFilter(const CEngineColourFilterSettings& filter)
{
    NEngineInternal::GPScreenEffectColourFilter->SetFilterSettings(filter);
}
