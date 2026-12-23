# B_FINDSYMBOL_1: CSymbolMap::FindSymbol gets one body, inline in its class

Account B link-first kit (B7). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_FINDSYMBOL_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at 59d4f0d49b. Gated at the commit in `logs/GATED_AT.txt`.

**Problem.** 0x006FA4E0 `NAnimationEvents::CManager::Load` matches only when the compiler sees the body of `CSymbolMap::FindSymbol` (with a declaration alone it has 1448 bytes, retail 1444). So the row defined that function itself, as a second strong definition beside the home 0x009E5170, and a link stopped with LNK2005.

**Rows (3).**
- 0x009E5170 `CSymbolMap::FindSymbol`, the home: the body now comes from the class header. A helper in an unnamed namespace takes the member's address and makes the compiler emit it, the form of 0x008C3510.
- 0x006FA4E0 `NAnimationEvents::CManager::Load`: its own body of FindSymbol is gone, the header's is used.
- 0x00490BE0 `CSubtitleRenderer::GetGraphicFromEmbeddedTag`: one line less (FABLE_RETAIL_CCHARSTRING_LESS_INLINE) and one line more, the existing opt-in FABLE_RETAIL_STLP_TREE_MFIND_DECL. `CCharString::operator<` and the tree's `_M_find` are only declared. So the 40-byte copy of the 39-byte home 0x0042A990 goes, which code used, and so does the 75-byte copy of the 92-byte home 0x0042B467, which code used too. The row calls the home of `_M_find`. No other function of the object changes. No differing copy that code uses is left in this row.

**Header (add-only).** `engine/CSymbolMap.h`: opt-in FABLE_RETAIL_CSYMBOLMAP_FINDSYMBOL_BODY, off by default, defines the member below the class as `inline` with `__declspec(noinline)`. The text is the one both rows had. Only the two rows set it.

**Homes: 0x009E5170** changes from strong to pick-any (rule 3: an inline member of the class header, emitted by its own row). Only 0x006FA4E0 emits another copy.

**Copies.** The copies of FindSymbol 0x009E5170 and of LowerBound 0x009E6910 in 0x006FA4E0 are IDENTICAL to the homes (comdat_cmp.py). `logs/ALLCOPIES.txt`. Step 6b compares 2 landed copies outside the kit: 2 are IDENTICAL to their homes.

**Differing copies in the edited rows** (every copy of the three objects compared with retail; none is new, none of these is used):

| Row | Differing copies left | Referred to in the object |
|---|---|---|
| 0x00490BE0 | `??9_Rb_tree_base_iterator` 0x0041C830 (21 bytes), `map<CCharString,long>::find` 0x0042BEF2 (22 bytes) | by nothing |
| 0x006FA4E0 | `~CAFile` 0x0099A300 (5 bytes), `~list<CStringParserCommentBoundaries>` 0x004046B0 (5 bytes) | by nothing |
| 0x009E5170 | none | |

Removed from 0x00490BE0, both used at HEAD: the 40-byte copy of `CCharString::operator<` 0x0042A990 and the 75-byte copy of `_M_find` 0x0042B467.

**EXPECTED_MOVES (0).** None: no name changes.

**Tests.** Unchanged, all three PASS (`logs/kit_tests.log`).

**`_M_find` 0x0042B467 (92 bytes) in other landed rows.** 0x00490BE0 now calls it. Its home and name do not change. Used differing copies of it stand in 0x00603000 (83 bytes), 0x0064A639 (75), 0x00595CC1 (73), 0x0041E6D3 (73) and 0x00CBFB7D (73), as at HEAD; the kit B_CUTSCENECOPY_1 removes all but the one in 0x0041E6D3, which stands in another kit.

**Left.** 28 landed copies of `CCharString::operator<` still differ from 0x0042A990 (README of B_CHARLESS_1); only 0x00CBFB7D refers to its own. A cure for that row is found and follows in a kit of its own, because it edits stlport/fable_map.h.

## Landing

- Queue subject: land: B_FINDSYMBOL_1, CSymbolMap::FindSymbol 0x009E5170 is one inline body of its class, and NAnimationEvents::CManager::Load no longer defines it a second time
- Body: 3 rows, one add-only opt-in in engine/CSymbolMap.h. After B_FASTCOMPARE_1 (its text of 0x006FA4E0) and after B_CHARLESS_1, whose README names 0x00490BE0.
