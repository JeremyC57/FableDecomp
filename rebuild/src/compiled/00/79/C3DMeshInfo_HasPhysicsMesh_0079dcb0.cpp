// CTCPhysicalShieldSpell::IsShieldActive() -- whether the shield's duration timer is still running (DurationTimer != 0)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0079DCB0 (xor / test / setne on +0x1C).
// Leaf: ?IsShieldActive@CTCPhysicalShieldSpell@@QAE_NXZ
// Name (NF493 / NF492, PROVEN): Ego_r.pdb + FableWin.pdb ?IsShieldActive@CTCPhysicalShieldSpell@@QAE_NXZ (2 trusted callers; all 4 named
//   callers are its donor callers; extent IN tc_will_shield). Was ?IsSet@T@@QAE_NXZ on a stand-in struct T.
// Header port (HP3, 2026-11-29): defined on engine/CTCPhysicalShieldSpell.h's retail class (DurationTimer +0x1C: CTCBase 0x0C, PDef +0x0C,
//   SpellLevel +0x10, ShieldFadeOutTimer +0x14, CurShieldFadeOutTimer +0x18), whose retail branch declares it under the opt-in
//   FABLE_RETAIL_CTCPHYSICALSHIELDSPELL_ISSHIELDACTIVE.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCPHYSICALSHIELDSPELL_ISSHIELDACTIVE
#include "engine/CTCPhysicalShieldSpell.h"
bool CTCPhysicalShieldSpell::IsShieldActive()
{
    return DurationTimer != 0;
}
