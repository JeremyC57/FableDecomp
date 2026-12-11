#ifndef FABLE_ENGINE_GFDEBUGPDYNAMICCAST_H
#define FABLE_ENGINE_GFDEBUGPDYNAMICCAST_H
// FableWin.pdb ??$GFDebugPDynamicCast@...@@YI... (one debug COMDAT per From / To pair, e.g. 0x0189CDB0 CTCBase* -> CTCInGameMenu*): the
// checked pointer cast of the debug build. The release path is the plain static cast (no retail copy; every caller expands it).
// Its own header so that rows outside the CThing family share the one definition (engine/CThing.h includes it).
#if defined(FABLE_RETAIL_GFDEBUGPDYNAMICCAST_ASSERT) && !defined(FABLE_RETAIL_COIN_GOLF_CAST_RESULT_PASS32)
// Retail opt-in (wfB3, row 0x00BA2350): the debug body's one ASSERT kept as the release dead arm (fable_assert.h). FableWin.pdb's
// GFDebugPDynamicCast COMDATs are ~90 /Od instructions longer than the cast alone (tools fwsize "assert?" gap = one expanded ASSERT);
// the dead arm emits no bytes but its record ids order the row's inline SetRenderState operands (measured: NOTES.md wfB3).
// Inferred: one assert; its argument (the cast value) is FITTED.
#include "fable_assert.h"
template<class From,class To> inline To __fastcall GFDebugPDynamicCast(From value,To) { FABLE_RETAIL_ASSERT(value); return static_cast<To>(value); }
#elif defined(FABLE_RETAIL_COIN_GOLF_CAST_RESULT_PASS32)
// Coin Golf expands the two CTCBase pointer casts. Both original debug PDBs
// name original_val, new_type and new_val. Retail keeps the static conversion.
template<class From, class To>
inline To __fastcall GFDebugPDynamicCast(From original_val, To new_type)
{
    To new_val = static_cast<To>(original_val);
    return new_val;
}
#else
template<class From,class To> inline To __fastcall GFDebugPDynamicCast(From value,To) { return static_cast<To>(value); }
#endif
#endif
