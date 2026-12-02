# C15 (wfr3 closure pool, porter W3C15): notes

## For the coordinator (hand steps; no lane tool reads them)
1. rebuild/oracles/datum_witnesses.tsv line 54 (row 004a2d70, datum 013caa28, PClass, HEAD row_sha1 dd0cadb16bca6b8ac744bc6425c6a7e9f3efefc1):
   REPLACE it with the line in DATUM_WITNESSES.tsv (new row_sha1 74bda56d45c3c02020cba253251f3a46b285d54f), not a second line.
2. HEADER_QUEUE F-WH2A-1 (engine/CDriveManager.h, naming lane, 004a2d70 / 009e4bc0): done by this batch, close it.
3. T3_PORT_QUEUE line 618 (nf303 0x009E4BC0, entry 189): close (T3_PULL.tsv; F-WH2A-1 cites it as 658).
4. Rule slip: one `rmdir` of an empty folder-top `evidence/` this session had created (see Process notes).

## Result
- 29 units probed: **1 ported** (u25), 10 header_lane (u1, u3, u4, u5, u6, u7, u9, u17, u26, u28), 18 held, 0 not_naming
  (VERDICTS.tsv, one reason each). Pool re-checked at HEAD: every unit's non-PDB spelling is still in reloc_bindings.tsv under the listed binder.
- One land_scripted run dir, `batches/C15/`, 1 row: 0x004A2D70 (u25), unit 004a2d70 (UNITS.tsv).
- Tracker dry run (one run, base then new in one session, both REPO_STABLE with the same stamp; spec with the batch's own TABLE / HAND files via
  apply_tables, no relabel; `evidence/trkdiff_C15.txt`): exactly the one move of EXPECTED_MOVES.tsv (written first,
  `evidence/expected_written_before_run.txt`): 0x009E4BC0 split_fixable (2 spellings) -> agree_pdb (1). 0 new splits; nothing else changed.
  Counts at that base: agree_pdb 32,968 -> 32,969; split_fixable 3,575 -> 3,574.

## Route (u25, 0x004A2D70 CWorld::LoadHeroStateInternal)
- The row-local `class CDriveManager { long DeleteFile(const CWideString&); }` -> `#define FABLE_RETAIL_CDRIVEMANAGER` + `engine/CDriveManager.h`
  (flat branch; declares the PDB ?DeleteFileW@CDriveManager@@QAE?AW4EDriveReturn@@ABVCWideString@@@Z), call `.DeleteFileW(autosave)` (result
  dropped). This is HEADER_QUEUE F-WH2A-1 (open, "naming pool"). No header edit, no overlay, no test edit; self unchanged (agree_pdb).
  CWorld.h (included first) does not pull CDriveManager.h, so the define before the include takes effect (the compile proves it).
- The other row-local models (CWideString, CAFile, CUserProfileManager, __char_traits_base) are left as HEAD has them; strict is HEADER_POLICY on
  both sides (not worse; the CDriveManager SHARED_HEADER_AVAILABLE warning is gone).

## Gates (batches/C15/evidence)
- vland --recheck-landed HEAD and new: RELOCATION_MATCH / PASS both (vland/). Strict (r449d): HEAD HEADER_POLICY -> new HEADER_POLICY (not worse;
  new drops the CDriveManager warning).
- objcmp: leaf RAW_EQUAL 279/279, relocation offsets equal; `.drectve` equal (SUMMARY.txt). Leaf ?LoadHeroStateInternal@CWorld@@IAE_NABVCWideString@@@Z
  is defined by the new object (exact match).
- Rename-only object proof (R521-1, `proof_C15_objmap.txt`): HEAD v new ALL_EQ (7 sections, 6 DEF) under the single undefined-symbol map
  ?DeleteFile@CDriveManager@@QAEJABVCWideString@@@Z = ?DeleteFileW@CDriveManager@@QAE?AW4EDriveReturn@@ABVCWideString@@@Z. Full gates run as well.
- name_gate: HEAD FAIL (9) -> new FAIL (7) (the 009e4bc0 line FAIL -> OK, the CDriveManager SHARED_HEADER line gone; the rest are HEAD's
  CWideString / CAFile / CUserProfileManager / CWorld local-model lines, unchanged).
- purity: genuine both; no __asm / naked / _emit / volatile (purity.tsv).
- pk_all --leaf: HEAD and new outputs identical (4 pick-any NOADDR copies, all leafref n / reach n; neq 0 both). No gained copy.
- Defined symbols HEAD = new; undefined: exactly the one swap (syms/004a2d70_diff.txt); vt/dtor definitions 0 / 0.
- Definer link (expected counts written first, link_C15_expected.txt): C15 HEAD 0 / new 0 duplicates; C15plant HEAD 1 / new 1 (the nodup leaf,
  as stated); C15def (+ the HEAD object of 0x009E4BC0, which defines DeleteFileW): 0 / 0 duplicates; the new reference resolves, HEAD's
  stand-in stays unresolved. All as stated (the extra __imp__DeleteFileW@4 is the target object's own import, both sides).
- Callee pairs: differential (callee/004a2d70_diff.txt: exactly the DeleteFile pair) and absolute (callee/004a2d70_new.tsv against the table:
  rederive.tsv; every other pair is tabled under another witness; the ??_C literal is skipped by the table on both sides).
- Layout: the row-local CDriveManager was an empty view (no members); the header's flat class is 8 bytes (sizeof / offsets asserted,
  engine/CDriveManager.h lines 43-45). The row reads no member (the object comes through CTBaseSingletonNoDefaultAlloc<CDriveManager>::Get()
  and only DeleteFileW is called), uses no sizeof, and the object proof is ALL_EQ: NF531-2's conditions hold, so laymove is not run.
- Old-spelling census (census/oldspelling_census.txt): source-level `DeleteFile` (not DeleteFileW/A) and the mangled token over all of
  rebuild/src (compiled + tier0) and rebuild/include: the only declaration / call is the batch row itself (the rest are comments). Hence
  1 delete, no rewitness (TABLE_CHANGES.tsv); the new pair is already tabled under 0x0049E740 / 0x004A5A40 (NF517: no add).
- apply_table --dry on the sandbox copy (equal to the repo table): delete 1, misses 0, multi-target 21 -> 21 (apply_table_dry.txt).
- Hash-keyed lists (hash_lists.txt): the HEAD row_sha1 is keyed in rebuild/oracles/datum_witnesses.tsv (line 54, NF510 P5: datum 0x013CAA28
  PClass). The respell changes the row text, so DATUM_WITNESSES.tsv carries the REPLACEMENT line (same row / datum / symbol, new row_sha1
  74bda56d...; the new object still binds PClass at 0x013CAA28). The tracker dry run left 0x004A2D70 agree_pdb with the old line ignored.
  No landed row includes the batch source.
- T3 (T3_SCAN_full.txt, every column, with and without 0x, row and relocation targets): line 618 (nf303 0x009E4BC0, close: this port
  removes its only stand-in table line; HEADER_QUEUE F-WH2A-1 cites it as 658), lines 462 / 778 / 784 keep (relocation targets unchanged
  HEAD v new). No T3 line names 0x004A2D70 in any column.
- land_check pre (land_check_shape.txt): both screens OK (batch and hand-back folder), results OK (1); holds stops only on the missing
  wfr3-C15 claim line (the coordinator's). No open claim names the row; lock W3C15 (released at the end, LOCKS.txt).
- orig/ equals the repo source; no header, oracle or row source changed after the gate run (orig_cmp.txt).
- Tests: none edited; the HEAD test is a self-contained mock (DEBT C15-D1, R-WFB1-TEST).
- The row keeps HEAD's CWideString / CAFile / CUserProfileManager local models and CWorld donor view (three SHARED_HEADER_AVAILABLE warnings, strict HEADER_POLICY both sides): DEBT C15-D2, by choice (F-WH2A-1's scope, "not worse").

## Not ported (VERDICTS.tsv has one reason each)
- header_lane, declarations copied from the PDB name files (FOLLOWUPS C15-F1..F11): u1, u3, u4, u5, u6, u7, u9, u17, u26, u28.
  - u5 (0x0069F1F0) was the second candidate: the WithHasteAction header declares the PDB ctor (_CTOR) and the base header the PDB target ctor,
    but the ctor port emits the class vftable and retail 0x0125CDDC has own slots 0 (deleting dtor 0x006A08D0) and 11 (Clone 0x006A0EF0)
    that the header does not declare (R520-1); read-probe only (retail slots against the header declarations, no compile), header_lane with F5
    (Clone required; the destructor only if 0x006A08D0's body shows an out-of-line ~ call: only FableWin lists ??1).
- held: whole-row migrations (u2, u10, u16, u23), binder selves that are stand-ins (u8, u12, u13, u14, u15, u20, u22), T3 / HOLDS-held
  binders (u11 identity nf413, u19 HOLDS NF564, u21 / u24 / u27 binders in T3 column 2), u18 (the NF564 CDiskFileWin32 unit) and u29
  (callee 0x00B59760 is called SetupEnableConsoleVariable by the row and the PDB, but its landed self is ?GetControlAngleXY@CAIGameCameraBase@@QAEXXZ;
  FOLLOWUPS C15-F12 keeps the declaration for when the identity is settled).

## Process notes
- Tools are C13's, copied with the folder name changed (tools/); g569.sh / ng569.sh now take the first token of the `// Leaf:` line (this row's
  Leaf line carries a trailing "(Ego_r.pdb, protected)"); link.sh rewritten for this batch. The first g569 / name_gate run read the whole Leaf
  text (LEAF_NOT_FOUND / LEAF_MISMATCH); rerun after the fix, evidence replaced.
- Every lock, orig copy, compile, link and tracker step checked LANDING_IN_PROGRESS first; it was absent at every check. One compile job at a
  time. One tracker dump at a time (trkrun compacts and cleans); compile dirs, sandboxes and objects removed with clean.py.
- Rule slip: once, `rmdir` was used on an empty `evidence/` directory this session had just created at the folder top (nf.py proof writes
  there); nothing else was removed that way. No rm, sleep, kill, git, or writes outside this folder.
