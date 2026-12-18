// CTCHeroStats::GetMoralityCategory() const -- bucket the morality percentage into seven equal bands (0 = most evil .. 6 = most good)
// Leaf: ?GetMoralityCategory@CTCHeroStats@@QBE?AW4EMorality@@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057A6B8, length 120 bytes. Size-optimised TU (`#pragma optimize("s", on)`:
// `push N ; pop eax` returns, unaligned start), as the landed neighbours GetMoralityPercentage 0x0057A690 / Drink 0x0057A82A.
// Callees: CTCHeroStats::GetMoralityPercentage() const @ 0x0057A690 (float on the x87 stack).
// Names: Ego_r.pdb / FableWin.pdb ?GetMoralityCategory@CTCHeroStats@@QBE?AW4EMorality@@XZ (the return enum is EMorality, as the caller
// 0x0089A000 GetHeroMoralityCategory spells it); the row is on the shared engine/CTCHeroStats.h (MORALITYCATEGORY opt-in, kit P2_HS_2),
// was a local class with an EMoralityCategory stand-in enum.
// Shape: a chain of `if (m < k/7) return n;` tests (`fcom ; fnstsw ; test ah,5 ; jp`), the value popped (`fstp st(0)`) on each
// early return and consumed by the final `fcomp`; the band limits 1/7 .. 6/7 are float literals (pool 0x01230788, 0x0124F310,
// 0x0124F30C, 0x0124F308, 0x0124F304, 0x0124F300).
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_MORALITYCATEGORY
#include "engine/CTCHeroStats.h"

EMorality CTCHeroStats::GetMoralityCategory() const
{
    float morality = GetMoralityPercentage();
    if (morality < 0.142857149f)
        return (EMorality)0;
    if (morality < 0.285714298f)
        return (EMorality)1;
    if (morality < 0.428571433f)
        return (EMorality)2;
    if (morality < 0.571428597f)
        return (EMorality)3;
    if (morality < 0.714285731f)
        return (EMorality)4;
    if (morality < 0.857142866f)
        return (EMorality)5;
    return (EMorality)6;
}