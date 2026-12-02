# C19 (wfr3 closure pool, porter W3C19): notes

## For the coordinator (hand steps; no lane tool reads them)
1. Ruling C19-R1 (RULINGS_NEEDED.tsv): T3_PORT_QUEUE line 476 (nf300) lists the whole CPersistTraits family as a FAMILY UNIT
   "all-or-nothing, one family per hand-back", with 0x0057F9E9 among its 15 column-3 targets. This batch closes that one member alone
   (the pool assigned it as a unit). The batch row 0x00581404 is not named in line 476, so the holds stage does not stop on it. If the
   ruling is "whole family only", hold the batch; nothing else depends on it.
2. T3 line 2844 (nf374, 0x00581284 column 2, binder 0x00581404 column 4) is answered by this batch: T3_PULL.tsv `close`.
3. No claim line `wfr3-C19` exists yet. land_check pre was re-run after work/ was cleaned (evidence/land_check_shape.txt): both screens
   pass (the batch, and this whole folder), and it stops only at holds on the missing claim line, as C17 did.

## Result
- 30 units probed or read (VERDICTS.tsv, one reason each): **1 ported** (u5), 2 header_lane (u3, u15), 27 held, 0 not_naming.
- One land_scripted run dir, `batches/C19/`, 1 row: 0x00581404 (u5, unit 00581404).
- Tracker dry run (base then new in one session, both REPO_STABLE with the same stamp; spec with the batch's TABLE / HAND files via
  apply_tables; `evidence/trkdiff_C19.txt`): exactly the three moves of EXPECTED_MOVES.tsv, written first
  (`evidence/expected_written_before_run.txt`): 0x0057F9E9, 0x00581284 and 0x00581404 split_fixable -> agree_pdb. 0 new splits, nothing
  else changed. Counts at that base: agree_pdb 32,988 -> 32,991; split_fixable 3,561 -> 3,558.
- The tracker ran twice: first on the pragmas-first form, then again on the F519-3 form, with the same spec (the Leaf and the callee
  pairs are identical, `diff` of callee/00581404_new.tsv). The repo moved between the two runs: a landing changed the stamp from
  a5db6eb2... to 27ea0830..., and the base counts agree_std 5365 -> 5364 and split_unknown 6147 -> 6148. Within each run, base and new
  share one stamp, and both runs give exactly the three expected moves. The evidence files are the second run.
- End-of-run staleness recheck (evidence/staleness_recheck.txt): the repo stamp equals the second run's; orig/ and the head payload test
  equal the repo; the two old table lines are still there. apply_table --dry, the T3 scan and the mangled-token census were all redone
  after the repo moved, with the same results.

## Route (u5: targets 0x0057F9E9 CPersistTraits<CHeroMarriageInfo>::TransferBinaryIn, 0x00581284 vector<CHeroMarriageInfo>::resize(n))
- 0x00581404 GFSerialiseVectorBinaryIn<CHeroMarriageInfo>: the row-local CMemoryDataInputStreamReader adapter, the allocator-less
  std::vector and the local CPersistTraits template are gone. The row is the landed 0x00475DFA recipe: the shared
  FABLE_RETAIL_GFSERIALISEVECTORBINARYIN body of engine/CPersistTraits.h over engine/CMemoryDataInputStream.h (retail stream models),
  stlport/fable_containers.h with FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL (resize(n) out of line) and engine/CHeroMarriageInfo.h,
  plus one explicit instantiation. The size-TU pragmas `optimize("y", off)` + `("s", on)` come AFTER the includes (F519-3,
  GOTCHAS). A first form with them before the includes (HEAD / 0x00475DFA placement) also graded RELOCATION_MATCH; a probe of the
  F519-3 placement read RELOCATION_MATCH too, so the hand-back uses F519-3 and every gate below was rerun on it.
- The calls bind the targets' PDB selves (their Leaf lines; both in Ego_r and FableWin):
  ?TransferBinaryIn@?$CPersistTraits@VCHeroMarriageInfo@@@@QAEXAAVCMemoryDataInputStream@@AAVCHeroMarriageInfo@@@Z and
  ?resize@?$vector@VCHeroMarriageInfo@@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@QAEXI@Z.
- The binder's self moves to the PDB spelling (Ego_r / FableWin)
  ??$GFSerialiseVectorBinaryIn@VCHeroMarriageInfo@@@@YIXAAVCMemoryDataInputStream@@AAV?$vector@VCHeroMarriageInfo@@V?$allocator@VCHeroMarriageInfo@@@std@@@std@@@Z,
  which its only caller 0x0058165D already binds (RESULTS old / new, SELF_SYMBOLS.tsv). No header edit, no overlay, no test edit, no relabel.

## Gates (batches/C19/evidence)
- vland --recheck-landed HEAD and new: RELOCATION_MATCH / PASS on both sides (vland/). HEAD had two SHARED_HEADER_AVAILABLE warnings
  (CDataInputStream, CPersistTraits); new has none. Strict (r449d): HEAD HEADER_POLICY -> new RELOCATION_MATCH (strict/).
- objcmp: leaf RAW_EQUAL 137/137, relocation offsets equal; the two relocations renamed (objcmp/00581404.txt); `.drectve` equal
  (SUMMARY.txt). The Leaf is defined by the new object (exact match).
- Not rename-only: the defined pick-any sets differ (syms/00581404_diff.txt), so the full gates were run.
- name_gate: HEAD FAIL (7) -> new PASS (name_gate/SUMMARY.txt).
- purity: genuine on both sides; no __asm / naked / _emit / volatile (purity.tsv).
- pk_all --leaf (F519-3 objects): neq 0 on both sides. The new object's five pick-any copies (CDataInputStream::Read / ReadType<long> / ReadSLONG,
  vector::begin / operator[]) are all NOADDR with leafref n, reach n (pk/pk_n_00581404.txt), so they may land (R524-1). HEAD's five
  local-adapter copies are gone.
- Defined vt/dtor symbols 0 / 0. Undefined symbols: exactly the two pair swaps.
- Definer link (expected counts written first, link_C19_expected.txt):
  - C19: 0 / 0 duplicates; the stand-ins and the PDB spellings stay unresolved, as stated.
  - C19def (+ the HEAD objects of 0x0057F9E9 and 0x00581284): 0 / 0 duplicates; new: both PDB references resolve; HEAD: the two
    stand-ins stay unresolved. As stated.
  - C19plant came out 0 / 0, NOT the 1 / 1 I stated. The leaf is an explicit template instantiation in a COMDAT with selection Any on
    both sides (comdatsel.txt), so a second copy is a silent pick-any. The note saying so, and the replacement control C19plant2 with
    its expected count, were written before C19plant2 ran. C19plant2 (the NoDuplicates 0x0057F9E9 object planted twice) gave 1 / 1,
    as stated. The link catches duplicates.
  - All four link sets were rerun on the F519-3 objects with fresh HEAD definer objects; the outputs are identical (diff -q).
- Callee pairs: differential (callee/00581404_diff.txt: exactly the two target pairs) and absolute (rederive.tsv: the two stand-in
  lines are GONE; the two PDB pairs are NEW and untabled -> TABLE_CHANGES adds; ReadWithSrcChunkOverflow is tabled under another
  witness, NF517).
- Layout (laymove r3, layout/laymove.tsv + lay_spec.tsv), SAME_OFFSET on every line: vector _M_start / _M_finish / _M_end_of_storage
  0 / 4 / 8 and sizeof 12 (STLport's _Vector_base), CPersistTraits<CHeroMarriageInfo> DefaultVal +0 and sizeof 24, the stream object
  sizeof 28 (local reader adapter v engine CMemoryDataInputStream).
- Old-spelling census (census/oldspelling_census.txt): neither old mangled token is in any landed source, header or test, and the only
  source declaration or call of either old form is 0x00581404 itself. So: 2 deletes and 2 adds, no rewitness (TABLE_CHANGES.tsv);
  HAND_TABLE_CHANGES.tsv is header only.
- apply_table --dry on a sandbox copy that is cmp-equal to the repo table: delete 2, add 2, misses 0, multi-target 21 -> 21
  (apply_table_dry.txt).
- Hash-keyed lists (hash_lists.txt): neither row_sha1 nor the address is keyed in datum_witnesses / einit_anchors / einit_thunks, and no
  landed file includes the batch source.
- T3 (T3_SCAN_full.txt: every column, with and without 0x, rows and relocation targets): lines 476 (family, keep / narrow, ruling
  C19-R1) and 2844 (close) only.
- Tests: none edited. The HEAD test is a self-contained behaviour model (DEBT C19-D1, R-WFB1-TEST).

## Not ported (VERDICTS.tsv has one reason each)
- header_lane: u3 (FOLLOWUPS C19-F1, engine/CSoundDef.h CSoundBankEntry() out-of-line declaration) and u15 (C19-F2, engine/CPlayerGui.h
  ForceOpen / ForceClose).
- Probed and held:
  - u2: two probes, DIFFER 141 v 148. The cause was not read (the object I listed afterwards was not the graded one); the draft is kept
    (C19-F6).
  - u4: one probe, DIFFER 212 v 237. The cause was not read; the draft is kept.
- Census holds:
  - u1 / u7: the 0x0045E011 stand-in has three landed emitters, 0x0067C020 / 0x0067C110 / 0x0067C200 (C19-F4).
  - u10: 13 landed declarations of the free TransferIn stand-in (C19-F3).
- u6: the resize row 0x005C2AA9 has a stand-in self, so it must move with the binder (C19-F5).
- The rest:
  - binder selves that are stand-ins: u9, u13, u14, u17, u19, u20, u25, u27, u28, u29, u30;
  - whole-row or class migrations: u11, u12, u18, u26;
  - the owner's two-view-CScriptThing Revisit item: u21–u24;
  - T3 column 2 on the binder: u8, u16.

## Process notes
- Tools are C17's, copied with the folder name changed (tools/). Added: holdscan.py (T3 / HEADER_QUEUE / claims / locks / table screen of
  the pool) and link19.sh.
- I checked LANDING_IN_PROGRESS before every lock, orig/ copy, probe, vland, HEAD-object compile, link and tracker step; it never
  existed. At most one compile job ran at a time. The tracker dumps were compacted, then cleaned; at most one dump existed at a time.
- Locks: 0x00581404, 0x00463F9C and 0x00475AA6 were taken before their drafts and all released at the end (LOCKS.txt).
- No rm, rmdir, sleep, kill, git, or writes outside this folder. Compile dirs, sandboxes, objects and tracker dumps were removed with
  clean.py. A retail disassembly listing used for the u2 / u4 diffs lived only in work/ and was truncated, then removed.
- drafts/ keeps the two DIFFER drafts (00463f9c.cpp, 00475aa6.cpp) as research input; they are not hand-back rows.
