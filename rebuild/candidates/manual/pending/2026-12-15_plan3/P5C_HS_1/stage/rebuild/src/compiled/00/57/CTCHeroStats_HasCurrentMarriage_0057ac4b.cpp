// Leaf: ?HasCurrentMarriage@CTCHeroStats@@QBE_NXZ
// CTCHeroStats::HasCurrentMarriage() const -- true when any marriage record is in one of the four "current" marriage states (1..4)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057AC4B, 62 bytes.
// Callee: CTCHeroStats::HasMarriageInState(EMarriageState) @ 0x0057AC29 (landed; returns bool).
//
// Shape: a size-optimised TU: four short-circuit calls with `this` kept in esi, every success jumping to the shared
// `xor eax,eax ; inc eax` tail -- a 32-bit (BOOL/long) result, not `bool` (that would be `mov al,1`); the all-false
// path has its own `xor eax,eax ; pop esi ; ret`.
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_SERIALISE
#define FABLE_RETAIL_CTCHEROSTATS_PERSONALITY
#define FABLE_RETAIL_CTCHEROSTATS_SELFSTATS
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/CTCHeroStats.h"

bool CTCHeroStats::HasCurrentMarriage() const
{
    return HasMarriageInState((EMarriageState)1) || HasMarriageInState((EMarriageState)2) ||
           HasMarriageInState((EMarriageState)3) || HasMarriageInState((EMarriageState)4);
}
