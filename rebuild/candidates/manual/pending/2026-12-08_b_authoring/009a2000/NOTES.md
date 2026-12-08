# 0x009A2000 CStreamingFontBank::Preload -- RUN 9 (B12B): bytes solved on the LOCAL-MODEL draft (b3 RELOCATION_MATCH), NOT landable yet; 4 grades
Lessons applied: FableWin statement / block form first (S_BPREL32 blocks from FableWin.4k.pdb module 1045 lib_streaming_font_bank.obj,
  exp/sym1045.txt); VC6 for-scope macro on the for loops only (FableWin xor/je/jmp at 0x02FB80DC / 0x02FB8102).
- b0 (draft) DIFFER(1004v982) h36; b1 (while loops for bigger / smaller + for-macro on dy/dx) identical h36.
- b2 DIFFER(982v982) h7: FableWin's mip block is ONE block {data, x, y, sizexy}: data = cacheData->nextBigger; x / y from the anonymous-
  namespace helpers GetCacheEntryCoordX / GetCacheEntryCoordY (FableWin ?GetCacheEntryCoordX@?A0x..@@YIKAAUStreamingFontCacheBufferData@1@G@Z,
  pos % width / pos / width, inline in retail); while (data) { x >>= 1; y >>= 1; { newIndex = (y * data->width) + x; UpdateUse;
  entries[newIndex].glyphIndex = 0; } data = data->nextBigger; } then data = nextSmaller, x / y recomputed, sizexy = 1; while (data)
  { x <<= 1; y <<= 1; sizexy <<= 1; for (short sy..) for (short sx..) { newIndex = ((sy + y) * data->width) + x + sx; ... } data = next }.
  This fixed the mip-loop colouring (x in ebp, y / scale in the frame) and the +4 frame.
- b3 RELOCATION_MATCH: FableWin reuses ONE entry pointer pentry (block {cacheData, pentry}) and reassigns it to the fresh slot
  (FableWin 0x02FB7E7A) instead of a second reference fresh: retail then reads the lookup's glyph index before the entry word.
CAUTION: b3's match is fg-only, on the draft's non-virtual stand-in CStreamingFontBankX::Preload; the real leaf symbol and vland are
  unproven until the rebase. At the rebase drop or justify the grouping brackets in (y * data->width) + x and ((sy + y) * data->width).
TO LAND (next run): rebase v/b3.cpp onto the shared headers -- it still uses the old local models (CWideString, CSystemManager pad,
  CCountedPointer stand-in CAsyncDataPointer, cache structs, a __forceinline GetCacheMemoryOffset, CStreamingFontBankX). Start from the landed
  siblings' header set (GlyphLookup 0x009A1140: CSystemManager.h, CStreamingFontBank.h, StreamingFontCache.h PASS22 / STORAGE_PASS31 /
  LRU_PASS31 (InsertNew / UpdateUse inline bodies there: check they stay calls), CStreamingGlyphLookup.h). FableWin locals: fontManager,
  result, accum, pending, pstr, saveLoadFontGlyphsAsynchronously, cacheData, pendingGlyph, pentry, glyphData, pglyphlookup, pglyph,
  glyphAdjustment, letter, cachePos, cachePos2, dest, data, x, y, sizexy, newIndex, sy, sx; +0x84 is CSystemManager's CFontManager
  (FableWin GetFontManager / Get/SetLoadFontGlyphsAsynchronously; the draft's CFontPreloadState is descriptive). Bound names to check:
  0x013C5A74 / 0x013C5A78 bound as ?g_RegisteredEntryCursor / ?g_RegisteredEntryLast (look wrong for the pending ring head / tail:
  NAME_FIXES candidate once FableWin's globals are read), 0x013C82F8 ?g_PendingLoadedGlyphs@NStreamingFontBankGlobals@@ (SPendingLoadedGlyph),
  0x013C5A70 ?g_FontTextureCacheDirty@@3_NA, 0x013BDA24 textureCacheMem, 0x013BDA4C textureCacheMemOffset, 0x013BD808 unbound.
