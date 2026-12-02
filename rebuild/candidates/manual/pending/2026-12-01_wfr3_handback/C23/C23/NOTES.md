# C23 (wfr3 closure pool, porter W3C23): notes

## For the coordinator (hand steps; no lane tool reads them)
1. No claim line `wfr3-C23` exists. land_check pre passes both screens (the batch and this whole folder) and then stops at holds on the
   missing claim line, as for C17 / C19 / C21 (batches/C23/evidence/land_check_shape.txt).
2. T3 line 1026 (nf310, 0x009FA450) is answered by this batch: T3_PULL.tsv `close`. Line 1043 names batch row 0x00A3B730 in column 4 only
   (its Unlock binding, unchanged): `keep`. The T3 file moved during the run (the C22 landing): these were lines 1028 / 1045 at the first
   scan; T3_SCAN_full.txt is the rescan.
3. 0x00A3B730's `// Leaf:` line was the bare `DoRenderSample`; it now spells the full self (no self change), as C21 did for 0x009AD410.
4. u14 (0x006B6590) was ported, fully gated in a first two-row batch, then withdrawn on review: engine/CIDrawEnvironment.h serves the
   nested CIDrawEnvironmentParams::CThemeChannel (unconditionally, with an implicit copy constructor), so the row-local nesting is not an
   R522-7 rename. It is header_lane (FOLLOWUPS C23-F10). The withdrawn batch, with its passing grades and its tracker dry run (0x006B6010
   split_fixable -> agree_pdb, 0x006B6590 split_unknown -> agree_std), is kept as research input in drafts/u14_withdrawn_two_row_batch/.

## Result
- 29 units probed or read (VERDICTS.tsv, one reason each): **1 ported** (u13), 9 header_lane, 19 held, 0 not_naming.
- One land_scripted run dir, `batches/C23/`, 1 row: 0x00A3B730 (u13), its own unit.
- Tracker dry run (base and new in one session, both REPO_STABLE with the stamp 59957732...; the spec carries TABLE / HAND via
  apply_tables; evidence/trkdiff_C23.txt, trk_stable.txt): exactly the one move of EXPECTED_MOVES.tsv, written first
  (evidence/expected_written_before_run.txt): 0x009FA450 split_fixable -> agree_pdb. Nothing else changed; 0 new splits. Counts at that
  base: agree_pdb 33,000 -> 33,001; split_fixable 3,551 -> 3,550.

## Route
- u13, 0x00A3B730 CTextureRenderer::DoRenderSample: the row-local `struct CLockedRect` and `class CTexture { CLockedRect Lock(long,
  unsigned long); void Unlock(unsigned long); }` are gone; the row defines FABLE_RETAIL_CTEXTURE + FABLE_RETAIL_CTEXTURE_LOCK and includes
  engine/CTexture.h and engine/CSurfaceLockedRect.h (the landed 0x00B67270 form). `CSurfaceLockedRect locked = Texture->Lock(0, 0);` reads
  `locked.PMem` (+0xC, was `.Bits`) and `locked.Pitch` (+8). Unlock keeps its spelling. The owner models (CTextureRenderer, CVideoSys) are
  unchanged text; their `CTexture*` members (Texture +0x164, PRenderTexture +0x80) now name the engine CTexture (same pointer layout; the
  C21 0x009AD410 precedent). engine/CTextureRenderer.h declares only the constructor, not DoRenderSample (DEBT C23-D2, FOLLOWUPS C23-F11).
  Rename-only by the object test (evidence/proof_C23.txt: one undefined-symbol map entry, symbols and every non-debug section equal);
  full gates run anyway.

## Gates (batches/C23/evidence; all regraded after the C22 landing moved the repo, base stamp 59957732...)
- vland --recheck-landed HEAD and new: RELOCATION_MATCH / PASS on both sides (vland/). The CTexture SHARED_HEADER_AVAILABLE warning of
  HEAD is gone; CTextureRenderer / CVideoSys stay (owner models, DEBT C23-D2).
- Strict (r449d, strict/): HEADER_POLICY on both sides: not worse.
- objcmp: leaf RAW_EQUAL 481/481, relocation offsets equal, `.drectve` equal (the CTexture.h retail branch's extra includes add no
  /DEFAULTLIB). The Leaf is a symbol the new object defines (exact match; SUMMARY.txt).
- name_gate HEAD -> new: FAIL(8) -> FAIL(5). Better.
- purity: genuine on both sides; no __asm / naked / _emit / volatile (purity.tsv).
- pk_all --leaf on the new object: 0 NEQ, no pick-any copies (pk/). vt/dtor definitions 0 -> 0 (syms/).
- Definer link (expected counts written first, link_C23_expected.txt): C23 0 / 0, C23def 0 / 0 (the PDB reference resolves against the
  definer 0x009FA450's HEAD object), C23plant 1 / 1 (DoRenderSample, NoDuplicates). All as stated.
- Callee pairs: differential (callee/00a3b730_diff.txt) exactly the one target pair; absolute (rederive.tsv) the stand-in line GONE, the
  PDB pair tabled under 0x00A68910 (NF517: no add); the other four pairs tabled under other witnesses, unchanged.
- Layout: no modelled layout change (a local changes type between two 16-byte records with Pitch +8 / bits +0xC): laymove does not apply.
- Old-spelling census (census/oldspelling_census.txt, every landed source, header and test): the mangled token appears nowhere;
  `CLockedRect` is only in 0x00A3B730 and its self-contained test. So 1 delete, no add, no rewitness (TABLE_CHANGES.tsv);
  HAND_TABLE_CHANGES.tsv is header only.
- apply_table --dry on a sandbox copy cmp-equal to the repo table (refreshed after the C22 landing): delete 1, misses 0, multi-target 21 -> 21.
- Hash-keyed lists (hash_lists.txt): the row's row_sha1 and address are in none of datum_witnesses / einit_anchors / einit_thunks; no landed
  file includes or names the batch source.
- T3 (T3_SCAN_full.txt: the row and every relocation target, every column, with and without 0x): lines 1026 and 1043 only. The row is in
  no T3 column 2 / 3, HEADER_QUEUE line, HOLDS file or open claim.
- Staleness: orig/ is cmp-equal to the repo source and head/payload.json is the recheck.py payload, both retaken after the C22 landing at
  the base stamp 59957732...; the deleted table line is present in the repo table.
- Tests: none edited (DEBT C23-D1, R-WFB1-TEST).

## Not ported (VERDICTS.tsv has one reason each)
- T3 / HEADER_QUEUE line numbers in VERDICTS.tsv and FOLLOWUPS.tsv are from a rescan after the C22 landing (holdscan at stamp
  59957732...: every one of the 13 lander holds is still in T3 column 2 / 3 or HEADER_QUEUE; no new lock or open claim on any binder).
- header_lane, exact declaration in FOLLOWUPS.tsv: u1 (C23-F1), u6 (F3), u7 (F4), u8 (F5), u12 (F6), u14 (F10), u22 (F7), u27 (F8),
  u29 (F9).
- held:
  - binders in T3 columns 2 / 3 or HEADER_QUEUE: u3, u4, u5, u15, u16, u17, u18, u19, u20, u24, u25, u26, u28;
  - folded / propagated ??4CTavernTableDef name (one PDB name, three retail addresses; each binder calls another class's function): u9,
    u10, u11;
  - the binder's own self is a stand-in needing research: u21, u23;
  - u2: probed and RELOCATION_MATCH, but the draft retypes the row-local owner's pointer members where engine/CAIStateGroup_TavernServer.h
    serves the owner and declares GetJug: a whole-row port (FOLLOWUPS C23-F2); drafts/00967180.cpp kept as research input.

## Process notes
- Tools are C21's, copied with the folder name changed (tools/). Added: link23.sh (two-row run), link23b.sh (one-row run).
- LANDING_IN_PROGRESS existed once at the start (the C21 landing); I did reading work only and re-checked before setup. It was checked
  before every lock, orig/ copy, probe, vland, HEAD-object compile, link and tracker step afterwards. The C22 landing happened between
  two checks during the gate run: the repo stamp moved (116a0734... -> 59957732...), so the sandbox oracles, orig/, the head payload, every
  grade, the link, the tracker base + new and the T3 scan were all redone at the new stamp.
- At most two compile jobs at a time (the chain and one hobj compile overlapped once). The tracker runs are not compiles.
- Locks (LOCKS.txt): 0x00A3B730, 0x006B6590 and 0x00967180 were taken before their drafts and all released at the end.
- No rm, rmdir, sleep, kill, git, or writes outside this folder. Compile dirs, sandboxes, objects and tracker dumps were removed with
  clean.py; at most one tracker dump existed at a time.
- drafts/ holds the batch row, the u2 draft (00967180.cpp), the u14 drafts (006b6590.cpp, 006b6590_try1_stlport.cpp) and the withdrawn
  two-row batch.
