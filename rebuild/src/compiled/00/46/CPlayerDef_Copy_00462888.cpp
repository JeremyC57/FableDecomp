//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   CCardDef::Copy  0x004ec0f0
//   __fastcall void CCardDef::Copy(CCardDef* this, CDefClassBase const* src)
//   Modeled as __fastcall with an edx dummy so `src` lands on the stack (true __fastcall shape).
//   base-class Copy (non-virtual direct call @ 0x431ed0), __fastcall(this, src)
//   Stand-in (owner rule 2026-11-05): Copy for CPlayerDef::Copy; RTTI vtable slot ?Copy@CPlayerDef@@UAEXPBVCDefClassBase@@@Z + PDB name set (fablewin).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00462888 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?Copy@CPlayerDef@@UAEXPBVCDefClassBase@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_PLAYER_DEF_COPY_PASS33
#define FABLE_RETAIL_CRGBCOLOUR
#include "engine/CPlayerDef.h"
#ifdef _MSC_VER
#pragma optimize("s",on)
#endif

void CPlayerDef::Copy(const CDefClassBase* other)
{
    const CPlayerDef& player = *static_cast<const CPlayerDef*>(other);
    CParentDefClassBase::operator=(player);
    CharacterDef = player.CharacterDef;
    Colour = player.Colour;
}
