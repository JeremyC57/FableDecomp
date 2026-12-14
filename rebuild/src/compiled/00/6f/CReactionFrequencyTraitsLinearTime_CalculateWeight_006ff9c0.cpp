// CReactionFrequencyTraits_LinearTime::CalculateWeight(const CThingAICreature* creature) -- frames since the reaction happened, mapped linearly from [MinWait, MinWait + WaitRange] onto [0, 1]
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006FF9C0, length 114 bytes (vtable 0x01264B64 slot 0).
// Callees: GetWorldFrame @ 0x0049D870 (returns the world frame counter global 0x013B89BC; a static getter).
// Layout (Ego_r.pdb, engine/CReactionFrequencyTraits_LinearTime.h): MinWait +4, WaitRange +8, unsigned long
// FrameHappened +0xc (polymorphic retail model, same names and size, as in the landed ctor 0x006FF9A0).
// Shape: the frame difference is unsigned (`fild ; jge ; fadd [2^32]`) and converted into a named float local
// (otherwise the clamp constants are stored before the call); the weight expression is passed straight
// to an inline reference Clamp(v, lo, hi) whose result and 0.0f/1.0f temporaries live in a 12-byte frame.
// The creature argument is unused.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00677970/respell/006ff9c0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ?CalculateWeight@CReactionFrequencyTraits_LinearTime@@UAEMPBVCThingAICreature@@@Z
#define FABLE_RETAIL_REACTIONFREQUENCYTRAITS_CLASS_CHAIN_PASS24
#define FABLE_RETAIL_OPINION_STRENGTH_PASS26
#include "engine/CReactionFrequencyTraits_LinearTime.h"
#include "engine/CWorld.h"

inline const float& Clamp(const float& v, const float& lo, const float& hi)
{
    if (v < lo)
        return lo;
    if (v > hi)
        return hi;
    return v;
}

float CReactionFrequencyTraits_LinearTime::CalculateWeight(const CThingAICreature* creature)
{
    float elapsed = (float)(CWorld::GetFrame() - FrameHappened);
    return Clamp((elapsed - MinWait) / WaitRange, 0.0f, 1.0f);
}
