#ifndef FABLE_ENGINE_CTCPERCEIVETHING_AWARENESS_SIZE_H
#define FABLE_ENGINE_CTCPERCEIVETHING_AWARENESS_SIZE_H
#ifdef FABLE_RETAIL_AWARENESS_SIZE_OWNER_PASS32
#include "engine/CTCPerceiveThing.h"
// Fidelity: scaffolding, not retail. The 00643B3B owner uses optimize("s",on).
// Inline-budget: the speed copy is 27 bytes and the size copy is 25.
// As in 0095EF80, emit the definition after the caller. The block ends with
// optimize("", on); do not precede this include with a row-head pragma.
#if defined(_MSC_VER)
#pragma optimize("s", on)
#endif
inline bool CTCPerceiveThing::IsAwareOfThing() const
{
    return AwarenessTimer != 0.0f;
}
#if defined(_MSC_VER)
#pragma optimize("", on)
#endif
#endif
#endif
