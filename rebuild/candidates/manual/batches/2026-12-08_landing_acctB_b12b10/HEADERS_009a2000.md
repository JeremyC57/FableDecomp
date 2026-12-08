# Header overlay for 0x009A2000 CStreamingFontBank::Preload (B12B run 10)
Both files are the CURRENT repo headers with one add-only section each (default branch token-identical; pin_asserts: 0 pinned, no asserts moved).

- engine/StreamingFontCache.h: `FABLE_RETAIL_STREAMING_FONT_CACHE_PRELOAD` (inside the PASS22 guard, after the LRU_PASS31 block):
  anonymous-namespace statics textureCacheMem 0x013BDA24 / textureCacheMemOffset 0x013BDA4C (spellings the landed 0x009A3640 /
  0x009A1660 bind), GFontTextureCacheUpdateFlag 0x013C5A70 and GFontTextureCacheUpdateMask 0x013BD808 (Ego_d PUB32
  ?GFontTextureCacheUpdateFlag@?A0xfe46a155@@3_NA / ?GFontTextureCacheUpdateMask@?A0xfe46a155@@3PAEA; FableWin module
  lib_streaming_font_bank.obj S_LDATA32 same names, flag directly before the pending ring head / tail as retail 0x013C5A70 before
  0x013C5A74 / 0x013C5A78; mask 0x21C before textureCacheMem in both), and the inline __fastcall helpers GetCacheMemoryOffset /
  GetCacheEntryCoordX / GetCacheEntryCoordY (FableWin ?GetCacheMemoryOffset@?A0xfe46a155@@YIPAEAAUStreamingFontCacheBufferData@1@G@Z
  0x02FB4670 = cacheIndex * entrySize + textureCacheMem; ...CoordX 0x02FB83E0 = cacheIndex % width; ...CoordY 0x02FB8410 = cacheIndex /
  width; parameters data / cacheIndex from FableWin S_BPREL32). Retail has no out-of-line copy: Preload computes them in place.
- engine/PendingLoadedGlyph.h: `FABLE_RETAIL_PENDINGLOADEDGLYPH_GLOBALS`: namespace NStreamingFontBankGlobals { g_MaxPendingLoadedGlyphs
  = 512; g_PendingLoadedGlyphs[512] 0x013C82F8; g_HeadPendingLoadedGlyphs 0x013C5A74; g_TailPendingLoadedGlyphs 0x013C5A78 }.
  Ego_d PUB32 ?g_PendingLoadedGlyphs@NStreamingFontBankGlobals@@3PAUPendingLoadedGlyph@@A, ?g_HeadPendingLoadedGlyphs@...@@3KA,
  ?g_TailPendingLoadedGlyphs@...@@3KA, ?g_MaxPendingLoadedGlyphs@...@@3KB; FableWin S_GDATA32 the same, head / tail read by Preload
  (0x02FB7AA4) and zeroed by CSystemManager::Uninitialise 0x02F8A2F9 / 0x02F8A303 where retail 0x009A60D0 zeroes 0x013C5A74 / 0x013C5A78.
  512: FableWin `div 0x200`, retail `and 0x1FF`, 0x0122A610 destroys 512 records. The const is declared with its value (internal
  linkage here) so it folds as in the module TU; Ego_d's public symbol shows the original definition had external linkage. No row
  references the symbol.
