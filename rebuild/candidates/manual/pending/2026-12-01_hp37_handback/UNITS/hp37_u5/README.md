# Unit hp37_u5 = unit 00a5f6a0 (item 4b, F-HP36-1; HEAD 6a897337fb, base lhp37b)

Rows (3): 0x00A5F6A0 CStreamingFontBankStateBlock::CreateCRC, 0x00A62580 CShaderBankStateBlock::CreateCRC, 0x00A63890 CFontBankStateBlock::CreateCRC.
Selves -> the FableWin + Ego_r `?CreateCRC@<C>@@UAEKXZ` spellings (virtual slot 2). Body `return CalcCRC(&State, sizeof(State));` onto the landed
HP36 u1 opt-in FABLE_RETAIL_CBANKSTATEBLOCK_CALCCRC_OUTOFLINE (callee 0x00A00950 ?CalcCRC@CBankStateBlock@@IAEKPAXK@Z, the 0x00A00940 form).

Headers (HEADERS/, HEADERS.diff; on the 6a897337fb copies; add-only behind new opt-ins, the generated model unchanged in the #else branch):
- engine/CStreamingFontBankStateBlock.h: `FABLE_RETAIL_CSTREAMINGFONTBANKSTATEBLOCK`, the Ego_r class `: public CBankStateBlock` (vftable 0x0129D594;
  virtual dtor, GetDefault slot 1, CreateCRC slot 2, protected Set slot 3; `unsigned char State[0x10]` at +4; sizeof 0x14 asserted).
  The three old asserts are pinned FABLE_STATIC_ASSERT_AT(18 / 19 / 20) (pin_asserts.txt). Includers: 1 row (0x00A5EE20).
- engine/CFontBankStateBlock.h: `FABLE_RETAIL_CFONTBANKSTATEBLOCK`, same shape (vftable 0x0129DA5C, State[0xc], sizeof 0x10). 3 asserts pinned.
  Includers: none.
- engine/CShaderBankStateBlock.h: NEW header (none in the repo). Same retail class (vftable 0x0129D630, State[0x8], sizeof 0xc), plus the
  flat model in the #else branch. Includers: none.

Gates (evidence/):
- vland HEAD v new (overlay on the new side only): non-strict RELOCATION_MATCH 3/3 both sides. Strict: 0x00A5F6A0 / 0x00A63890 go from
  HEADER_POLICY to RELOCATION_MATCH. 0x00A62580 is RELOCATION_MATCH on both sides. SHARED_HEADER_AVAILABLE warns 2 -> 0 (vland/).
- objcmp: leaf raw-equal 12 / 12 on all three. The only symbol changes are the self (QAEHXZ -> UAEKXZ) and the callee (Helper -> CalcCRC).
  No ??_7 and no pick-any copy in the new objects (nm/).
- .drectve EQUAL 3/3. pk (--tsv --merge-anon --fold-eg --leaf=<self>): no copies, no NEQ.
- Layout (repo layout/laymove.py, mode `complete`): 3 pairs crcData -> State at +4, SAME_OFFSET (layout/LAYMOVE_u5.tsv).
  The HEAD rows used a local 8-byte view and an immediate length (0x10 / 8 / 0xc). The new rows use sizeof(State), which equals the
  immediate, and that immediate sits in the raw-equal leaf. No row uses the class's sizeof (no `new`, no by-value object).
  LAYMOVE_u5_sizeof_info.tsv is for information only: class sizeof 8 v 0x14 / 0xc / 0x10 (the HEAD view was partial).
- Definer link (EXPECT.txt; extras 0x00A00950 / 0x00A00940 / 0x00A25040 / 0x00B433A0 / 0x00A5EE20): 0 duplicates in either set, 0 added.
  Control: +1, exactly ?CreateCRC@CStreamingFontBankStateBlock@@UAEKXZ.
- Equiv (equiv_check.py, exact assert names): closure 1 row (0x00A5EE20); 0 real differences; token tree 1 / 1.
- name_gate (S sandboxed, base lhp37b): FAIL(4) -> PASS on all three (ng/SUMMARY.txt).
- Table (table/): pairs differ HEAD v new only by Helper -> CalcCRC, same target 0x00A00950; vftables equal. witness501s control on HEAD
  reproduces 3 / 3. derive on new finds 0 missing: CalcCRC -> 00a00950 is already tabled under 0x00A00940.
  TABLE_CHANGES: 3 deletes (the Helper stand-ins). apply_table --dry: misses 0, multi-target 21 = 21.
- Census (census/old_spellings_text.txt): the Helper spellings appear only in the three table lines and the unit's own HEAD sources and
  self-contained tests. The old QAEHXZ selves appear only in self_symbols (SELF_SYMBOLS respells them).
- Hash-keyed lists: 0 lines (hashlists.txt).
- T3: no line names a unit row, 0x00A00950 or 0x00A00940 (t3scan.txt). T3_PULL / T3_CLOSED are empty.
- Tracker (sandbox base = coordinator base, 0 diffs): 0x00A5F6A0 / 0x00A62580 / 0x00A63890 rtti_identified -> agree_pdb; 0x00A00950
  split_fixable -> agree_pdb. agree_pdb 32,652 -> 32,656; 0 NEW_SPLIT (trkdiff.txt).
  DEPARTURE: EXPECT.txt was written after the tracker run. The expectation came from my pre-run notes and is labelled as such in the file.
- Tests: the three HEAD tests (orig/*_test.cpp) are self-contained. They define their own local structs and never include or link the row.
  They are left unchanged, and vland ran them with the new rows.
- Locks: taken at 6a897337fb with the marker absent; released at hand-back (LOCKS.txt).
