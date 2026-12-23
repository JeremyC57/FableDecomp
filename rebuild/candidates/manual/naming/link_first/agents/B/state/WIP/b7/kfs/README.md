# B_FINDSYMBOL_1: CSymbolMap::FindSymbol gets one body, inline in its class

Account B link-first kit (B7). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_FINDSYMBOL_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at __BASE__. Gated at the commit in `logs/GATED_AT.txt`.

**Problem.** 0x006FA4E0 `NAnimationEvents::CManager::Load` matches only when the compiler sees the body of `CSymbolMap::FindSymbol` (with a declaration alone it has 1448 bytes, retail 1444). So the row defined that function itself, as a second strong definition beside the home 0x009E5170, and a link stopped with LNK2005.

**Rows (3).**
- 0x009E5170 `CSymbolMap::FindSymbol`, the home: the body now comes from the class header. A helper in an unnamed namespace takes the member's address and makes the compiler emit it, the form of 0x008C3510.
- 0x006FA4E0 `NAnimationEvents::CManager::Load`: its own body of FindSymbol is gone, the header's is used.
- 0x00490BE0 `CSubtitleRenderer::GetGraphicFromEmbeddedTag`: one line less (FABLE_RETAIL_CCHARSTRING_LESS_INLINE). `CCharString::operator<` is only declared, so the 40-byte copy of the 39-byte home 0x0042A990 goes and its map lookup calls the home. No other function of the object changes.

**Header (add-only).** `engine/CSymbolMap.h`: opt-in FABLE_RETAIL_CSYMBOLMAP_FINDSYMBOL_BODY, off by default, defines the member below the class as `inline` with `__declspec(noinline)`. The text is the one both rows had. Only the two rows set it.

**Homes: 0x009E5170** changes from strong to pick-any (rule 3: an inline member of the class header, emitted by its own row). Only 0x006FA4E0 emits another copy.

**Copies.** The copies of FindSymbol 0x009E5170 and of LowerBound 0x009E6910 in 0x006FA4E0 are IDENTICAL to the homes (comdat_cmp.py). `logs/ALLCOPIES.txt`.

**EXPECTED_MOVES (__NM__).** __MOVES__

**Tests.** Unchanged, all three PASS (`logs/kit_tests.log`).

**Left.** 33 landed copies of `CCharString::operator<` still differ from 0x0042A990; only 0x00CBFB7D refers to its own (README of B_CHARLESS_1).

## Landing

- Queue subject: land: B_FINDSYMBOL_1, CSymbolMap::FindSymbol 0x009E5170 is one inline body of its class, and NAnimationEvents::CManager::Load no longer defines it a second time
- Body: 3 rows, one add-only opt-in in engine/CSymbolMap.h. After B_FASTCOMPARE_1 (its text of 0x006FA4E0) and after B_CHARLESS_1 (0x00490BE0 now calls operator<, whose home 0x0042A990 that kit lands).
