// CStreamingFontBank::Preload(const CWideString& str, bool async) const -- retire finished glyph uploads from the pending ring, then make every printable character of the text resident in the streaming font texture cache (streaming it in when its slot holds another glyph), touching the slot and its coarser / finer mip cells; false while anything is still loading
// Grade: RELOCATION_MATCH (982 bytes) -- B12B run 10, v/f1.cpp (d2 rebased onto the shared headers, for-scope loops respelled to the landed precedent)
// Loop form: FableWin 0x02FB7900 shows its for-scope `xor ; je ; jmp` (`if(false){} else for`) on both mip-block for loops (0x02FB80DC, 0x02FB8102); the same form here.
// Deviation (accepted by the coordinator 2026-12-08: same field, same behaviour): FableWin also keeps `const CStreamingGlyph* pglyph = &pglyphlookup->indices` and reads the glyph index
//   through it in the compare and the store; with that local VC7.1 loads the entry word before the lookup word at 0x009A219A (DIFFER 7 hunks,
//   v/c2.cpp; include-order permutations e2-e4 the same), so the row reads pglyphlookup->indices in place.
// Leaf: ?Preload@CStreamingFontBank@@UBE_NABVCWideString@@_N@Z
// Flags: /O2 /Oy
// CStreamingFontBank::Preload(const CWideString& str, bool async) const -- retire finished glyph uploads from the pending ring, then
// for every printable character of the text look up its glyph and make sure it is resident in the font texture cache (stream it in
// when the cached slot holds another glyph), refreshing the use stamp of the slot and of the coarser / finer mip cells; false while
// anything is still loading.
// Retail: Fable.exe (TLC, VC7.1) @ 0x009A2000, 982 bytes, `ret 8` (vtable slot 4 of 0x0129AB54). Text read as unsigned short as in the landed 0x009A14E0 / 0x009A25D0.
// Callees: GFGetSystemManager 0x009A4EC0, CBankFileAsyncData::IsFinished 0x009D54E0, CWideString::GetAsCharArray 0x0099AF10,
//   CStreamingFontBank::GlyphLookup 0x009A1140, InsertNewStreamingFontCacheEntry 0x009A1020 / UpdateUseStreamingFontCacheEntry
//   0x009A0F90 (anonymous-namespace __fastcall), CStreamingFontDataBank::StreamGlyph 0x00A5F010,
//   CCountedPointer<CBankFileAsyncData>::operator= 0x009A4440 / ~CCountedPointer 0x009A4400.
// Form: FableWin.pdb Preload (module lib_streaming_font_bank.obj): parameters str / async; locals fontManager, result, pending
//   (unsigned long& to CFontManager::NumberAsyncGlyphsPending), pstr, saveLoadFontGlyphsAsynchronously; drain block {cacheData&,
//   pendingGlyph&, pentry&}; text block {glyphData&, pglyphlookup, letter, cachePos} (FableWin also pglyph, glyphAdjustment: see Deviation) > {cacheData&, pentry*} >
//   {pendingGlyph&, cachePos2, dest} and the mip block {data, x, y, sizexy} with {newIndex} / {sy} {sx} {newIndex}.
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CSYSTEMMANAGER_FONTMANAGER
#define FABLE_RETAIL_CFONTMANAGER_ASYNC
#define FABLE_RETAIL_CFONTMANAGER_GETASYNC
#define FABLE_RETAIL_FONT_PENDING_PASS29
#define FABLE_RETAIL_PENDINGLOADEDGLYPH_GLOBALS
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CFONTBANK
#define FABLE_RETAIL_CFONTBANK_BASE
#define FABLE_RETAIL_CSTREAMINGFONTBANK
#define FABLE_RETAIL_CSTREAMINGFONTBANK_GLYPHLOOKUP
#define FABLE_RETAIL_GLYPH_LOOKUP_PASS29
#define FABLE_RETAIL_CSTREAMINGFONTDATABANK
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WATER
#define FABLE_RETAIL_CCOUNTEDPOINTER_ASSIGN_DECL_ONLY
#define FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY
#define FABLE_RETAIL_PASS22_STREAMING_FONT_CTOR
#define FABLE_RETAIL_STREAMING_FONT_CACHE_LRU_PASS31
#define FABLE_RETAIL_STREAMING_FONT_CACHE_PRELOAD
#include <string.h>
#include "fable_string.h"
#include "engine/CSystemManager.h"
#include "engine/CDisplayManager.h"
#include "engine/CFontManager.h"
#include "engine/CBankFileAsyncData.h"
#include "engine/CStreamingFontDataBank.h"
#include "engine/CStreamingFontBank.h"
#include "engine/StreamingFontCache.h"
#include "engine/CStreamingGlyphLookup.h"
#include "engine/PendingLoadedGlyph.h"
#pragma intrinsic(memset)

using namespace NStreamingFontBankGlobals;

bool CStreamingFontBank::Preload(const CWideString& str, bool async) const
{
    bool result = true;
    CFontManager* const fontManager = GFGetSystemManager()->GetFontManager();
    unsigned long& pending = fontManager->NumberAsyncGlyphsPending;
    while (g_HeadPendingLoadedGlyphs != g_TailPendingLoadedGlyphs) {
        PendingLoadedGlyph& pendingGlyph = g_PendingLoadedGlyphs[g_HeadPendingLoadedGlyphs];
        if (!pendingGlyph.data.IsNull() && !pendingGlyph.data->IsFinished())
            break;
        StreamingFontCacheBufferData& cacheData = pendingGlyph.big
            ? static_cast<StreamingFontCacheBufferData&>(g_StreamingFontCacheBufferData2)
            : static_cast<StreamingFontCacheBufferData&>(g_StreamingFontCacheBufferData);
        StreamingFontCacheEntry& pentry = cacheData.entries[pendingGlyph.index];
        pentry.loading = 0;
        pendingGlyph.data.Reset(0);
        GFontTextureCacheUpdateFlag = true;
        GFontTextureCacheUpdateMask[pendingGlyph.index] = 1;
        pending--;
        g_HeadPendingLoadedGlyphs = (g_HeadPendingLoadedGlyphs + 1) % g_MaxPendingLoadedGlyphs;
    }
    const bool saveLoadFontGlyphsAsynchronously = fontManager->GetLoadFontGlyphsAsynchronously();
    fontManager->SetLoadFontGlyphsAsynchronously(async);
    const unsigned short* pstr = str.GetAsCharArray();
    while (*pstr) {
        unsigned short letter = *pstr;
        pstr++;
        if (letter == '\n' || letter == ' ' || letter == 0xa0)
            continue;
        CStreamingGlyphLookup* pglyphlookup = GlyphLookup(letter);
        if (!pglyphlookup)
            continue;
        const CStreamingGlyphData& glyphData = pglyphlookup->data;
        const unsigned short cachePos = pglyphlookup->cachePos;
        {
            StreamingFontCacheBufferData& cacheData = glyphData.BigChar
                ? static_cast<StreamingFontCacheBufferData&>(g_StreamingFontCacheBufferData2)
                : static_cast<StreamingFontCacheBufferData&>(g_StreamingFontCacheBufferData);
            StreamingFontCacheEntry* pentry = &cacheData.entries[cachePos];
            if (pentry->glyphIndex != pglyphlookup->indices.GlyphIndex) {
                pglyphlookup->cachePos = InsertNewStreamingFontCacheEntry(cacheData);
                {
                    const unsigned short cachePos2 = pglyphlookup->cachePos;
                    pentry = &cacheData.entries[cachePos2];
                    pentry->glyphIndex = pglyphlookup->indices.GlyphIndex;
                    pentry->loading = 1;
                    void* dest = GetCacheMemoryOffset(cacheData, cachePos2);
                    memset(dest, 0, cacheData.entrySize);
                    GFontTextureCacheUpdateFlag = true;
                    GFontTextureCacheUpdateMask[cachePos2] = 1;
                    PendingLoadedGlyph& pendingGlyph = g_PendingLoadedGlyphs[g_TailPendingLoadedGlyphs];
                    pendingGlyph.data = data_bank->StreamGlyph(dest, glyphData.MemOffset * 1024 + textureCacheMemOffset,
                                                               cacheData.entrySize, false);
                    pendingGlyph.big = glyphData.BigChar;
                    pendingGlyph.index = cachePos2;
                    if (!pendingGlyph.data.IsNull() && !pendingGlyph.data->IsFinished()) {
                        g_TailPendingLoadedGlyphs = (g_TailPendingLoadedGlyphs + 1) % g_MaxPendingLoadedGlyphs;
                        pending++;
                        result = false;
                    } else {
                        pentry->loading = 0;
                    }
                }
            } else {
                if (pentry->loading)
                    result = false;
                UpdateUseStreamingFontCacheEntry(cacheData, cachePos);
            }
            {
                StreamingFontCacheBufferData* data = cacheData.nextBigger;
                unsigned long x = GetCacheEntryCoordX(cacheData, cachePos);
                unsigned long y = GetCacheEntryCoordY(cacheData, cachePos);
                unsigned long sizexy;
                while (data) {
                    x >>= 1;
                    y >>= 1;
                    {
                        const unsigned long newIndex = y * data->width + x;
                        UpdateUseStreamingFontCacheEntry(*data, (unsigned short)newIndex);
                        data->entries[newIndex].glyphIndex = 0;
                    }
                    data = data->nextBigger;
                }
                data = cacheData.nextSmaller;
                x = GetCacheEntryCoordX(cacheData, cachePos);
                y = GetCacheEntryCoordY(cacheData, cachePos);
                sizexy = 1;
                while (data) {
                    x <<= 1;
                    y <<= 1;
                    sizexy <<= 1;
                    if(false){} else for (short sy = 0; sy < sizexy; ++sy) {
                        if(false){} else for (short sx = 0; sx < sizexy; ++sx) {
                            const unsigned long newIndex = (sy + y) * data->width + x + sx;
                            UpdateUseStreamingFontCacheEntry(*data, (unsigned short)newIndex);
                            data->entries[newIndex].glyphIndex = 0;
                        }
                    }
                    data = data->nextSmaller;
                }
            }
        }
    }
    fontManager->SetLoadFontGlyphsAsynchronously(saveLoadFontGlyphsAsynchronously);
    return result;
}