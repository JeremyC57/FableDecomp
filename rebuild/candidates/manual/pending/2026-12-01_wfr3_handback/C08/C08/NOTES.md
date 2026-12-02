# C08 (wfr3 closure pool, porter W3C08): notes

## Result
- 36 units probed: **5 ported**, 10 header_lane, 21 held, 0 not_naming (VERDICTS.tsv).
- One land_scripted run dir, `batches/C08/`, 5 rows: 0046f4f0 (u5), 004e1e06 (u9), 00710b80 (u26), 004d1fe0 (u8), 0082cd00 (u34).
- Tracker dry run (one run, base then new in one session, both REPO_STABLE with the same stamp; `evidence/trkdiff_C08.txt`):
  9 records change, exactly EXPECTED_MOVES.tsv (written before the run, `evidence/expected_written_before_run.txt`) plus the predicted narrowing:
  - 6 split_fixable -> agree_pdb: 0x0046F565, 0x004E201F, 0x007101A0, 0x00710700, 0x004D07A0, 0x0082C980 (the 6 pool targets of the 5 units).
  - 2 split_unknown -> split_fixable: 0x004D0830, 0x004D08A0 (u8's other two tag vectors: the CTagVector stand-in becomes the Ego_r /
    FableWin spelling; their own selves are still stand-ins: FOLLOWUPS C08-F12).
  - 1 narrowing, no status move: 0x0045BAAA 3 -> 2 spellings (u34 drops the SMember0C_30 stand-in).
  - 0 new splits. agree_pdb 32,911 -> 32,917; split_fixable 3,616 -> 3,612; split_unknown 6,160 -> 6,158.

## Route (every ported row)
The binder's row-local model of its own class and of the 12-byte STLport vector are replaced by the class's engine header (which already
had the retail layout and declares the binder's own member) and stlport/fable_containers.h, with the vector member declared only, as
retail calls it out of line: FABLE_RETAIL_STLP_VECTOR_ASSIGN (operator=: u5, u9, u34) or FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY (copy
ctor: u8, u26). No header edit, no overlay; the lander's pre stage grades HEAD as is. Each row now has a full `// Leaf:` self line.

## Gates (batches/C08/evidence)
- vland --recheck-landed HEAD and new: 5/5 RELOCATION_MATCH / PASS (vland/).
- Strict r449d: HEAD 5 HEADER_POLICY (SHARED_HEADER_AVAILABLE warnings) -> new 5 PASS, no warnings (vland/strict_C08{h,n}.log).
- objcmp: every leaf RAW_EQUAL with relocation offsets equal; `.drectve` equal on all 5 (SUMMARY.txt). Every Leaf is a symbol its new
  object defines.
- name_gate: HEAD FAIL (3/7/7/10/4) -> new PASS on all 5 (name_gate/SUMMARY.txt).
- purity: genuine on both sides; no __asm / naked / _emit / volatile (purity.tsv).
- pk_all --leaf on each new object: neq 0 (HEAD 0 too). Gained copies (u26 22, u8 ~45 STLport / CArray / CVectorMap helpers, u34
  ??4CMinimapData@@QAEAAV0@ABV0@@Z) are all pick-any NOADDR with leafref n, reach n (R524-1); none is in reloc_bindings / self_symbols.
  VTDEF equal on 4 rows; 004d1fe0 gains ??_G?$pair@MVCCharString@@@std@@QAEPAXI@Z (pick-any NOADDR n/n; std::pair's own, no vftable).
- Definer link (expected counts written first, link_C08_expected.txt): C08 HEAD 0 / new 0; C08plant (second copy of 0046f4f0) HEAD 1 /
  new 1 on ??4CSkyDef@@QAEAAV0@ABV0@@Z. No landed self outside the run is defined by the new objects (66 names checked).
- Callee pairs: differential (callee/*_diff.txt: only the stand-in -> PDB vector spellings change; CCharString / CWideString / CSurface /
  CTexture / CDefClassBase / CParentDefClassBase spellings unchanged) and absolute against the new dry-run records (callee_abs.txt:
  14 SELF, 3 TABLE, 0 NOT_BOUND).
- Layout (laymove r3, layout/): 40 lines, all numeric, all SAME_OFFSET (every touched member and each sizeof, HEAD local v header class).
- Old-spelling census (oldspelling_census.tsv): every dropped token checked over all landed sources (non-comment lines), and the four
  other sources that name a token were compiled at HEAD (vland_census_head.log, all RELOCATION_MATCH): 0070c800 / 0070c330 define only
  CVectorShort::operator[]; 00719e80 references only the CTagVector operator= tokens; 00889650 emits ??4SMember0C_8 but bound to
  0x00888EE0 (a pre-existing RELOC_CONFLICT with 0x0082CD00's line, which disappears). Hence 8 replaces + 1 delete, no rewitness.
- Table: TABLE_CHANGES 8 replace (new pairs untabled before) + 1 delete (??4SMember0C_30 -> 0x0045BAAA: the new pair is already tabled
  under 0x0046CE2D, NF517). apply_table --dry: misses 0; multi-target 21 -> 21. HAND_TABLE_CHANGES header only.
- T3 (T3_SCAN_full.txt, every column, with and without 0x, rows and relocation targets): 13 lines, 7 close, 6 pull_and_restore (T3_PULL.tsv).
- land_check by import: screen OK, results OK, holds: only my own locks (released at the end) and the claim state (land_check_shape.txt).
- Hash-keyed lists: no HEAD sha1 hit (hash_lists.txt). orig/ equals the repo for all 5 rows at hand-back (orig_cmp.txt).
- Tests: none edited; the HEAD tests are self-contained mocks (DEBT C08-D1, R-WFB1-TEST).

## Not ported (VERDICTS.tsv has one reason each)
- header_lane (10): the binder IS a member its engine header does not declare (u1, u6, u19, u21, u25, u27, u29), or the header lacks a
  typed member / declaration the binder needs (u2, u10, u18). FOLLOWUPS.tsv gives each exact declaration; every one of
  them is in a PDB set (u27's in FableWin only).
- held (21): binder self research (u3, u7, u11, u12, u20, u23, u24, u30, u32, u33, u4), HOLDS.tsv (u28, u31), folded address (u14,
  RULINGS_NEEDED C08-R1), callee identity (u16), self move + vftable change (u17), research-sized whole-row migrations (u13, u15, u22,
  u35, u36).

## Process notes
- **Missed marker check (once):** the first sandbox build (setup489.sh, a catalog + oracles copy into work/rsroot) ran while
  LANDING_IN_PROGRESS (wfn4-N2) existed. Nothing was graded from it: rsroot was cleared with clean.py and rebuilt after the marker
  cleared (work/ops_log.txt). Every later sandbox build, orig/ copy, lock, probe and vland chain checked the marker first; the census
  compile and the tracker run check it inside their scripts. The definer link and laymove runs (read-only on the repo, outputs in my
  folder) were started without a marker check; no landing was in progress at either time.
- **Stale sandbox caught at the end:** wfm4-OPIN landed after the second rsroot build, so its copied catalog / oracles were stale. rsroot
  was rebuilt a third time and the vland pair, strict, name_gate, g569 gates, apply_table --dry and head/payload.json were re-derived
  from it (the pk_all, link, laymove and tracker runs read the live repo and stand). rows/0082cd00.cpp's stale HEAD comment ("no shared
  header") was corrected before that rerun.
- **Cross-pool overlap:** pools/C*.tsv name none of the 5 rows; C09 u28 targets 0x00454886 with binders 0x004EC174 / 0x00517200. This
  batch only switches 0x004E1E06's call to the already-tabled PDB pair (??4?$vector@JV..., witness 0x00AFE660); 0x00454886's spellings
  and its CLongVector / SArray0C lines are unchanged (no change in the dry run), so C09 u28 is untouched.
- **Operations slip:** one command line carried a stray `rm -f /dev/null`; the harness refused the whole command and nothing ran. No
  other rm, no sleep / kill, no git.
- One tracker dump at a time: the base dump was compacted and cleaned before the new run (tools/trkrun.sh).
