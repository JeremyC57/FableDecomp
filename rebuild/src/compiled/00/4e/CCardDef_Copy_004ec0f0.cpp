//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   CCardDef::Copy  0x004ec0f0
//   __fastcall void CCardDef::Copy(CCardDef* this, CDefClassBase const* src)
//   Modeled as __fastcall with an edx dummy so `src` lands on the stack (true __fastcall shape).
//   base-class Copy (non-virtual direct call @ 0x431ed0), __fastcall(this, src)
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/007d75a0/respell/004ec0f0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?Copy@CCardDef@@UAEXPBVCDefClassBase@@@Z
// Flags: /O1 /Oy /W3
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CCardDef.h"

void CCardDef::Copy(const CDefClassBase* definition)
{
    const CCardDef& other=*static_cast<const CCardDef*>(definition);
    CParentDefClassBase::operator=(other);
    CardName=other.CardName;
    CardVal=other.CardVal;
}
