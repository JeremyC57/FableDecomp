# B12B run-10 landing, 2026-12-08 (Account B): 0x009A2000 and 0x0040A7F0

**0x009A2000 CStreamingFontBank::Preload** (`?Preload@CStreamingFontBank@@UBE_NABVCWideString@@_N@Z`), RELOCATION_MATCH + test PASS, strict
headers, 15 grades. Rebased from a local-model draft onto the shared headers (no local structs, no __forceinline). What matched: FableWin's
mip block with the inline coordinate helpers and one `pentry` pointer reassigned to the fresh slot; `MemOffset * 1024` (`<< 10` drops
retail's `and 0x7FFFFF`); FableWin's for-scope macro on both mip loops (`// Loop form:`). The three precedence brackets were not needed
and were dropped. `// Deviation` (accepted by the coordinator): FableWin keeps a `const CStreamingGlyph* pglyph` local; with it VC7.1 loads
the entry word first (DIFFER, 7 hunks; include orders and FableWin's unused locals change nothing), so the row reads
`pglyphlookup->indices` in place -- same field, same behaviour.
Opt-ins: engine/StreamingFontCache.h FABLE_RETAIL_STREAMING_FONT_CACHE_PRELOAD (the anonymous-namespace cache globals incl. the new
GFontTextureCacheUpdateMask 0x013BD808, and FableWin's inline cache helpers); engine/PendingLoadedGlyph.h FABLE_RETAIL_PENDINGLOADEDGLYPH_GLOBALS
(NStreamingFontBankGlobals; g_MaxPendingLoadedGlyphs is an internal const here, Ego_d shows external linkage, no row references it).
Pick-any: InsertNew 0x009A1020 and UpdateUse 0x009A0F90 EQ; the other inline copies have no retail address.
Names: four data symbols differ from landed spellings (0x013C5A74 / 0x013C5A78 head / tail, 0x013C5A70, 0x013C82F8); proven from Ego_d PUB32
+ FableWin.pdb, queued in NAME_FIXES_QUEUE (acctB_b12b10) for account A's naming wave.

**0x0040A7F0 CUserProfileManager::ApplyVideoValues**, RELOCATION_MATCH + test PASS, strict headers, 10 grades. Both changes needed: the
CEngineVideoOptions constructor in FableWin's member order (debug ctor 0x018844D0; BitsPerPixel / RefreshRate before VerticalSync, as retail
stores at 0x0040A800; new FABLE_RETAIL_CENGINEVIDEOOPTIONS_CTOR_MEMBER_ORDER nested under the existing ctor opt-in), and `abs` as the C++
`long abs(long)` overload from <math.h> (FableWin calls ?abs@@YIJJ@Z; `// Include-order:` line). FableWin's for-scope macro on the three
mode loops. Same-TU bodies of GetConfigOptionsDefaultsDef 0x004083E0 / ConvertFloatToVideoOptionQuality 0x00406820 kept as R3 debt, as in the
landed siblings 0x00409B70 / 0x0040C790 (declaration-only gives DIFFER(2043v1941)); both copies EQ. Other opt-ins: fable_user_profile.h,
engine/C2DExtentsF.h, engine/NUISystem_CUIScreenUnitConverter.h (HEADERS_0040a7f0.md). Note: CEngineVideoOptions.h now has two constructor
orders (NF249's, citing CEngine 0x00B260B0, has no landed user; this one follows FableWin).
