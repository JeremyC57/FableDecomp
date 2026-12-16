# Plan 3 kit N1_K6O: the 36 binders of 0x009E6530 call it CCharString::FastCompare (K06 group O, first unit)

Staged and gated; nothing is landed. PLAN3 N1 round 8, K04-K06 group O. Built with `respell_batch.py` (prep, hand edits, build), gated on
the origin tip `838836f0f9` (`logs/GATED_AT.txt`, `logs/land_check.log`).

**Tracker moves: 1** (0x009E6530 split_pdb_multi -> agree_pdb; EXPECTED_MOVES.tsv = tracker).

## The ruling: the self is right, the binders are wrong
0x009E6530 (108 B) is `?FastCompare@CCharString@@QBE_NABV1@@Z`. 35 landed binders called it `??MCCharString@@QBE_NABV0@@Z`
(`CCharString::operator<`) and one, 0x009E6FA0, called it `??MSymbolString@@QBE_NABU0@@Z` (a placeholder subclass).

| evidence | source |
|---|---|
| Ego_r.pdb lists `CCharString::FastCompare` in `lib_symbol_map.obj` at 108 B, equal to the retail length. Ego_r has no proc for `CCharString::operator<`: it is inline in release. | Ego_r (`egor_obj_functions.tsv`) |
| FableWin's `CCompareString<T>::operator()` (level_script_base.obj proc 188, lib_symbol_map.obj) calls `?FastCompare@CCharString@@QBE_NABV1@@Z`. Every binder is a CCompareString use: the STLport heap / sort / partition helpers and the CVectorMap lower bounds over CCharString keys. | FableWin (`fw.py`) |
| FableWin's `??MCCharString` body (global_console.obj proc 588) calls `CBasicString<char>::operator<` (retail 0x00429950, a lexical compare). Its FastCompare body (lib_symbol_map.obj proc 252) calls `CBasicString<char>::FastLessThan`. | FableWin |
| The retail body compares the lengths first (`[edx+4]` against `[eax+4]`), then the dwords. That is the FastLessThan shape, not the lexical operator<. | retail bytes (`rdis.py 009e6530 108`) |

So the binders' name is not an inline forwarder that retail folded: operator< reaches a different function (0x00429950). The binders name
the wrong function and are respelt.

- **History.** Eight of the binders carried the comment "was the descriptive FastCompare -- naming wave 20". That wave renamed FastCompare to
  operator< because FableWin has a `??MCCharString` proc. This kit reverts it on the evidence above.
- **Two sources:** Ego_r (FastCompare at the retail size) and FableWin (CCompareString calls FastCompare). Both are PDB names, so no
  descriptive line is needed.

## Rows (36 owners, all at or above 0x00840000; respell in place, no new model)
- **35 rows with a local `CCharString` model.** In each, the model's `bool operator<(const CCharString&) const` declaration becomes
  `bool FastCompare(const CCharString&) const`, and each comparator call (`x.operator<(y)` or `a.first < b.first`) becomes
  `x.FastCompare(y)`. Comments naming the callee are respelt to match.
  - 009E5120 009E51C0 009E67C0 009E6C20 009E6C80 009E6DB0 009E7B40 009E7D30
  - 00A6EFD0 00A6F0F0 00A6F1D0 00A6F290 00A6F2F0 00A6F5B0 00A6F610 00A6F690 00A6F6F0 00A6FA20 00A6FB40
  - 00A70F40 00A72300 00A72380 00A72FA0 00A730E0
  - 00CB7D60 00CB8960 00CBA190 00CBA1F0 00CBA620 00CBA9B0 00CBAC70 00CBB860 00CBC3C0 00CBD0F0 00CBDAD0
- **The placeholder row 0x009E6FA0** (`SymbolString`, a CCharString subclass) binds the winner through the real type's shared header, as the
  brief requires. Its `SymbolString::operator<(const SymbolString&)` is removed, and the compare calls `CCharString::FastCompare` from
  `fable_string.h`, reached through that header's existing per-TU opt-in `FABLE_RETAIL_ANIMATION_EVENTS_LOAD_PASS29` (a declaration only).
  The SymbolString copy ctor placeholder is untouched; it binds a different address (0x0099EC30).
- **Leaf lines.** The strict-leaf regrade read 26 rows' `// Leaf:` lines as LEAF_MISMATCH: bare names such as `_Push_heap` or
  `??$__partial_sort@`, or no line at all (0x00CBA190, 0x00CBA1F0). Each now holds the full mangled leaf, read from the row's own object.
- **Tests.** Three behaviour tests defined the stub out of line as `CCharString::operator<`, so their links failed. They now define
  `CCharString::FastCompare`: 0x009E5120, 0x009E51C0, 0x00A6F290. The other tests link and pass unchanged. Measured: regrade 36 / 36
  RELOCATION_MATCH PASS.
- **Text-only mentions.** Not changed: 15 rows mention 0x009E6530 only in comments, or declare an operator< they never call. None binds the
  address (object census; `who.py`).
- **Census misses.** The 27 rows missing from the census cache were grepped; none names 0x009E6530.

## Gates (`logs/land_check.log`; last line `KIT_N1_K6O_GATES_PASS`)
| gate | result |
|---|---|
| 0e / 1e header policy | 39 staged sources and tests, 0 gained warnings, 0 notes; HDR_AS_HEAD 26 rows |
| 3 tables | 2 deletes, 0 misses. Multi-target before 44, after 44, new none. Step 3c (self_symbols at 2+ addresses): 1,027 -> 1,027 |
| 3d orphans | 2 symbols lose their last address (`??MCCharString@@QBE_NABV0@@Z`, `??MSymbolString@@QBE_NABU0@@Z`); 0 landed candidate objects; 0 not cleared. **See the finding below** |
| 3b residual binders | 0 (RESIDUAL_OK.tsv: 1 text-grep hit answered by the object census) |
| 4 regrade | 36 / 36 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf) |
| 5 pk_all | EQ 16, NOADDR 164, NEQ 0 gained (NEQ_AMBIG included); debt copies changed 0; owners' unchanged HEAD NEQ copies 3 |
| 6 vtgate2 | 0 objects with a vftable |
| 6b | 0 clashes, 0 HEAD debt, selection change 0, new selves 0 |
| 7c objeq_rename | 36 / 36 OBJEQ_RENAME PASS |
| 7b owner link | 36 new owner objects: LNK2005 / LNK1169 lines 0 (HEAD side 0). LNK2005 symbols or definers gained 0. LNK1169: none on either side |
| 8 tracker | moves 1 == expected 1; 0 addresses gain a spelling outside EXPECTED_MOVES |

- **N1_TOOLS3 lines.**
  - Debt copies changed: 0.
  - No-home: 0 booked, 0 listed, 0 stopping.
  - Orphan census: 2 symbols, 0 candidates. That count is a tool gap; see the finding below.
- **Table changes (TABLE_CHANGES.tsv):**
  - delete `??MCCharString@@QBE_NABV0@@Z 009e6530` (witness 0x009E5120);
  - delete `??MSymbolString@@QBE_NABU0@@Z 009e6530` (witness 0x009E6FA0).
  - After the kit, no landed row binds either spelling at any address. This was checked on the census, with the kit applied.
- **RENAME.tsv** holds the 36 call-reference pairs. It is the map step 7c proved; there is no class rename.
- **Rows at or above 0x00840000: all 36.** They belong to the K04-K06 group O cross-cutting family assigned to N1. None of the 72 pending
  `S1_*` / `S2_*` kits on origin names any of them in FILES.tsv, OWNERS.tsv or rows.txt, nor does any `hold_*` list.

## Finding: the orphan census cannot see operator symbols (`??M...`), and `??MCCharString` has 125 landed emitters
- **The miss.** Step 3d reported 0 candidate objects for `??MCCharString@@QBE_NABV0@@Z`. orphan_check.py picks candidates by identifier
  tokens (the class for `??0` / `??1` / `??4` / `??_G` / `??_E` / `??_7`, otherwise the function name and its class). For an operator
  symbol it gets no tokens, so it compiles nothing.
- **The emitters.** A probe compiled the 213 landed rows that opt into `FABLE_RETAIL_CCHARSTRING_LESS_INLINE` (fable_string.h's inline
  `CCharString::operator<`, the retail-inline body that calls 0x00429950). Result (`logs/MCCHARSTRING_EMITTERS.tsv`): 125 objects define
  `??MCCharString@@QBE_NABV0@@Z` as a pick-any COMDAT, 87 do not, and 1 (0x00490BE0) did not compile in the probe.
  - One of the 125 is 0x00A2F740 (T3 acctB_b13b1). Its copy was read as pick-any debt against the wrong home, 0x009E6530.
- **No census binds them.** None of these copies is bound by any census pair, because the graded leaves inline the compare.
- **After this kit,** they are unbound copies of an operator that retail never emits out of line. There is no retail address to book.
- **The kit stays staged** with this stated. The coordinator rules whether the copies are listed as no-home debt, or need a NOHOME booking
  (T3_ADD line), before or after landing.
- **Tools item for N1:** give orphan_check.py the class token for `??M` / `??4` / `??8` / `??9` / `??A` / `??R` symbols.

## T3 lines
- **Fixed by this kit (strike after landing; coordinator):** `nf382 0x009E6530 unit` ("joint unit with the ??MCCharString binders"). The
  binders are respelt and need no unit.
- **To reword (coordinator):** `acctB_b13b1 0x009E6530`. 0x00A2F740's `??MCCharString` copy is not debt against 0x009E6530, which is
  FastCompare. It is one of the 125 no-home header-inline copies above.
- **Row addresses grepped:** only `nf296 0x00CB7D60` mentions a kit row. It concerns that row's self (FindScriptBinding against
  IsEntityScriptBound), not this callee, and stays open.
- **Added (T3_ADD.tsv, 1 line):** `0x009E6530 no-home naming item`, the `??MCCharString` copies above.

## Not in this kit
- **0x0082CAC0**, group O's second unit, a self rename (CEditPrimitiveStats -> CMinimapData copy ctor), goes in its own kit.

## Landing block
- Queue subject: `land: the 36 binders of 0x009E6530 call it CCharString::FastCompare, its Ego_r name at the retail size, instead of operator< (PLAN3 kit N1_K6O)`
- Queue body: K04-K06 group O. Ego_r lists CCharString::FastCompare at 108 B (= retail) and no proc for operator<. FableWin's
  CCompareString::operator() calls FastCompare, while its operator< reaches CBasicString<char>::operator< (0x00429950). 35 local CCharString
  models respell the declaration and call in place; the SymbolString placeholder row 0x009E6FA0 calls fable_string.h's FastCompare. 26 bare
  leaf lines are completed and 3 test stubs renamed. Two reloc_bindings deletes. Tracker: 0x009E6530 split_pdb_multi -> agree_pdb (1 move).
  LNK2005 gained 0.
