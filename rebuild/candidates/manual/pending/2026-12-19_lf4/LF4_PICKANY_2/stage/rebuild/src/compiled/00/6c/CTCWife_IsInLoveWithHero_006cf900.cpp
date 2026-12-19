// CTCWife::IsInLoveWithHero() const -- courting the hero and at the LOVE opinion attitude
// Leaf: ?IsInLoveWithHero@CTCWife@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006CF900, oracle length 29 bytes.
// Retail bytes:  push esi ; mov esi,ecx ; call IsCourtingHero 0x006CF890 ; test al,al ; je F ; cmp dword ptr [esi+10h],0Ch ; jne F ;
//   mov eax,1 ; pop esi ; ret ; F: xor eax,eax ; pop esi ; ret
// engine/CTCWife.h (retail branch FABLE_RETAIL_CTCWIFE): OpinionAttitude +0x10; engine/EOpinionAttitudeType.h: OPINION_ATTITUDE_TYPE_LOVE = 12.
// Name (LF4 link-first, 2026-12-19): Ego_r.pdb 0x00704010 + FableWin.pdb 0x0248A7F0 ?IsInLoveWithHero@CTCWife@@QBE_NXZ, the spelling the
//   retail callers bind at 0x006CF900 (call sites 0x0064C263, 0x0085113E); was a made-up `int` result on a padded view.
// Form: `inline` out of class on the shared engine/CTCWife.h declaration, the same body the landed callers 0x006CFE80, 0x006CFEC0 and
//   0x006D0630 emit, here as a pick-any COMDAT by the address-taking scaffolding helper (EXTRA_RULES "A caller copy identical to a
//   NODUPLICATES home", the r16 / 0x008C3510 form). All three copies are comdat_cmp IDENTICAL.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCWIFE
#include "engine/EOpinionAttitudeType.h"
#include "engine/CTCWife.h"
inline bool CTCWife::IsInLoveWithHero() const { return IsCourtingHero() && OpinionAttitude == OPINION_ATTITUDE_TYPE_LOVE; }
namespace {   // Fidelity: scaffolding, not retail (emits the inline member's pick-any COMDAT, as its callers' copies; never called; r16's form)
typedef bool (CTCWife::*IsInLoveWithHeroPtr)() const;
IsInLoveWithHeroPtr AddressOfIsInLoveWithHero() { return &CTCWife::IsInLoveWithHero; }
}
