#ifdef FABLE_RETAIL_FONT_PENDING_PASS29
#ifndef FABLE_ENGINE_PENDINGLOADEDGLYPH_PASS29_H
#define FABLE_ENGINE_PENDINGLOADEDGLYPH_PASS29_H
#include "engine/CCountedPointer.h"
#include "engine/CBankFileAsyncData.h"
struct PendingLoadedGlyph {
    CCountedPointer<CBankFileAsyncData> data;
    bool big;
    unsigned long index;
};
#ifdef FABLE_RETAIL_PENDINGLOADEDGLYPH_GLOBALS
// Retail opt-in (B12B, row 0x009A2000 CStreamingFontBank::Preload): the pending-glyph ring. Ego_d.pdb PUB32
// ?g_PendingLoadedGlyphs@NStreamingFontBankGlobals@@3PAUPendingLoadedGlyph@@A (the global PendingLoadedGlyph above),
// ?g_HeadPendingLoadedGlyphs@NStreamingFontBankGlobals@@3KA, ?g_TailPendingLoadedGlyphs@NStreamingFontBankGlobals@@3KA and
// ?g_MaxPendingLoadedGlyphs@NStreamingFontBankGlobals@@3KB; FableWin.pdb S_GDATA32 the same three, head / tail adjacent after
// GFontTextureCacheUpdateFlag as retail 0x013C5A74 / 0x013C5A78 after 0x013C5A70. The maximum is 512 (FableWin Preload `div 0x200`,
// retail `and 0x1FF`, 512 records destroyed by 0x0122A610); declared here with its value so it folds as in the module TU (Ego_d's
// public symbol shows the original definition had external linkage; no row references the symbol).
namespace NStreamingFontBankGlobals {
const unsigned long g_MaxPendingLoadedGlyphs = 512;
extern PendingLoadedGlyph g_PendingLoadedGlyphs[g_MaxPendingLoadedGlyphs];   // 0x013C82F8
extern unsigned long g_HeadPendingLoadedGlyphs;                          // 0x013C5A74
extern unsigned long g_TailPendingLoadedGlyphs;                          // 0x013C5A78
}
#endif
#endif
#endif
