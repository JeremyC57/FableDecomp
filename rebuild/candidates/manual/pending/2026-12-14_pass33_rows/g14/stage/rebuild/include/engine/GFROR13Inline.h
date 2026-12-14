// GFROR13(unsigned long value) -- the inline definition of the engine's rotate-right-by-13 hash step (FableWin.pdb / Ego_r.pdb
// ?GFROR13@@YIJK@Z, __fastcall long(unsigned long)); retail 0x00497890 (18 bytes) is its out-of-line copy. The body is the shared
// engine/GFROR13.h macro (Retail-asm-helper GF_ROR13, with its FABLE_PORTABLE twin), so VC7.1 never inlines it: a user that sees this
// definition calls the copy, which per-row objects emit as a pick-any COMDAT.
// Users (route R-LNK2005-HEADER, pass 33 rows kit g14, 2026-12-14): the owner row 0x00497890 and the Codex pass 33 row 0x009397E0
// CAIStateGroup_SitRoundCampfire::OnReplace (its row-local copy of this text moved here). 0x009397E0 needs the inline definition, not
// the engine/GFRandom.h declaration: declared only, it grades DIFFER(575v571) (pass 33 RECONCILE).
#ifndef FABLE_ENGINE_GFROR13INLINE_H
#define FABLE_ENGINE_GFROR13INLINE_H
#include "rebuild_abi.h"                                // FABLE_FASTCALL
#include "engine/GFROR13.h"

inline long FABLE_FASTCALL GFROR13(unsigned long value)
{
    GF_ROR13(value);
    return static_cast<long>(value);
}

#endif // FABLE_ENGINE_GFROR13INLINE_H
