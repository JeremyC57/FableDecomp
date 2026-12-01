# Unit wh2a_f571_2 = F571-2 (WH2A, workflow wfh2; HEAD cce341f68e; tracker base = own sandbox base at HEAD, 0 differences from lwh1/post_trk)

Two rows, one unit (owner 0x009E4B70). The header item adds the PDB `DeleteDirectory` declaration to engine/CDriveManager.h. Binder 0x00407040
CUserProfileManager::DeleteProfile then drops its row-local CDriveManager model for the header class and calls the PDB `DeleteFileW` /
`DeleteDirectory` spellings. The target 0x009E4B70 is respelled in the same run. Without that, its QAEJ self and the binder's PDB call would split it.
The NF571 VERDICTS line already noted that 0x009E4B70 "also respells". 0x009E4BC0 (DeleteFileW) is not edited: its self is already the PDB spelling.

## Rows
- **0x009E4B70** `?DeleteDirectory@CDriveManager@@QAEJABVCWideString@@@Z` -> `?DeleteDirectory@CDriveManager@@QAE?AW4EDriveReturn@@ABVCWideString@@@Z`
  (Ego_r 0x00B36610 and FableWin 0x03088260: ghidra_out/egor_pdb_names.tsv, fablewin_pdb_names.tsv). The body is unchanged. The class is the
  header's flat branch (FABLE_RETAIL_CDRIVEMANAGER + the new FABLE_RETAIL_CDRIVEMANAGER_DELETEDIRECTORY), and the returns are `(EDriveReturn)1 / 0`,
  exactly as in the landed sibling 0x009E4BC0 DeleteFileW. The row-local CWideString / CAFile models are kept character-for-character.
  A `// Leaf:` line is added (HEAD had none).
- **0x00407040** self unchanged (`?DeleteProfile@CUserProfileManager@@QAEXABVCWideString@@@Z`). The row-local
  `class CSystemManager; class CDriveManager {...}` is replaced by the two defines + `#include "engine/CDriveManager.h"`, and the call is
  `DeleteFileW`. Every other row-local model is kept character-for-character. Callees: `?DeleteFileW@..QAE?AW4EDriveReturn@@..@Z` (0x009E4BC0's
  landed self) and `?DeleteDirectory@..QAE?AW4EDriveReturn@@..@Z` (0x009E4B70's new self).
- Tests: the HEAD tests are kept (self-contained host copies; PASS in all four vland runs). No tests/ entry.
- Catalog: unchanged (CDriveManager::DeleteDirectory, CUserProfileManager::DeleteProfile). relabel.tsv / CATALOG.tsv empty.

## Header (HEADERS/, HEADERS_wh2a_f571_2.diff against the current repo copy; add-only, new opt-in)
- engine/CDriveManager.h `FABLE_RETAIL_CDRIVEMANAGER_DELETEDIRECTORY`: `EDriveReturn DeleteDirectory(const CWideString& path); // 0x009E4B70`.
  It is nested inside the FABLE_RETAIL_CDRIVEMANAGER block, right after `DeleteFileW` (HEADER_QUEUE text "after line 45 ... before its #endif").
  NF571's probe overlay put the same declaration as a sibling block after that `#endif`. The nested form gets the forward `enum EDriveReturn;`
  automatically. It is declaration-only, with no layout change. The macro name was unused before (grep of rebuild/ and tools/: none).
- pin_asserts (evidence/pin_asserts.txt): pinned 0. The flat-branch asserts are already FABLE_STATIC_ASSERT_AT(43/44/45), and the PATH-branch
  assert sits above the hunk.
- No new header, so the RHP37-3 census does not apply.
- Includers (evidence/includers/CDriveManager.h.txt): hclosure gives 10 rows (004a21f0 004a34f0 004a5a40 009a6610 009a6c20 009a6e80 009e4ad0
  009e4bc0 009e4cb0 009e4d90). equiv_check: real tree 0 / 10 differ; token tree (a planted top-level declaration) 10 / 10 flag.
  The two unit rows reach the header only through their new sources.
- Includer sample (evidence/includers/sample_objeq.txt; other opt-in definers first: 0x009E4BC0 and 0x004A5A40 CDRIVEMANAGER, 0x009E4AD0
  INITIALISE, 0x009A6610 PATH + INITIALISE, then 0x004A21F0 CDRIVEMANAGER with /Gr /GS, and 0x009E4CB0 PATH). Compiled HEAD v overlay with the
  catalog flags: 6 / 6 SYMS_EQUAL SECTIONS_EQUAL.

## Gates (evidence/)
- **vland** (vland/; repo vland.py --recheck-landed, overlay on the new side only). Non-strict: RELOCATION_MATCH PASS on both sides for both rows.
  Strict: HEADER_POLICY on both sides, with fewer warnings on new. 00407040 goes from 3 to 2 SHARED_HEADER warnings and 009e4b70 from 2 to 1;
  the CDriveManager warning is gone, and CAFile / CUserProfileManager remain on both sides. Not worse.
- **objects** (objcmp/, syms/, SUMMARY.txt, on vland's ns objects): leaf raw-equal and masked-equal for both rows, 382 / 382 and 70 / 70. Each new
  `// Leaf:` is a defined symbol of its new object (exact line). Defined: 009e4b70's self is respelled, and nothing else changes. Undefined:
  00407040 trades the two QAEJ spellings for the two PDB ones. No ??_7 / ??_G / ??_E / ??_R in any object, so no vftable probe is needed.
- **.drectve** (drectve.txt): equal HEAD v new for both rows.
- **pk** (pk/; repo pk_all --leaf --tsv --merge-anon --fold-eg): each `# leaf` line names the new self. No NEQ on either side. No gained copy:
  00407040 has the same two pick-any NOADDR copies (CCountedPointer::operator*, CTBaseSingletonNoDefaultAlloc::Get) in HEAD and new, and
  009e4b70 has none. No reach-y copy, so no --addrs run.
- **callee pairs** (callee/<addr>/pairs.txt; witness501s grade_src = reloc_identity.check, data refs included). 00407040 was graded with its
  catalog /GS through tools/witness501s_gs.py, a copy whose grade_src passes W501_EXTRA, as `one` does. The repo grade_src omits catalog flags and
  read DIFFER(365v382) on both sides; those runs are superseded and not used. Results: RELOCATION_MATCH on both sides, same offsets.
  Differential: only the two Delete spellings change. Absolute: every new pair equals its target's tracker self, except 009e4b70 (its self is
  respelled in this run, which makes it equal) and the two datums (PClass, ___security_cookie: no self). 009e4b70 has the same 6 pairs on both
  sides, and the import lines reproduce.
- **layout** (layout/spec_wh2a.tsv, LAYMOVE_wh2a.tsv; repo laymove.py r3, `complete` mode, --new-inc overlay): 6 / 6 SAME_OFFSET. For both rows,
  CDriveManager sizeof is 8 = 8, __vftable 0 = 0 and SystemManager 4 = 4.
- **definer link** (link/; EXPECTED stated in tools/job_u1.sh before the run): HEAD 0x009E4BC0 + HEAD v new objects of 0x00407040 / 0x009E4B70.
  Duplicates 0 -> 0, added 0. Control (+ a planted second copy of the new 0x009E4B70 object): added exactly 1,
  `?DeleteDirectory@CDriveManager@@QAE?AW4EDriveReturn@@ABVCWideString@@@Z`, as stated. The HEAD set leaves
  `?DeleteFile@CDriveManager@@QAEJABVCWideString@@@Z` unresolved and the new set resolves it (link/unresolved_counts.txt).
  Scope: no other landed row names the new self (no self_symbols line, no `// Leaf:`, no source / header text besides this unit), and no landed
  Leaf is a symbol the unit gains.
- **name_gate** (ng/; `--flags /GS` for 00407040, since its plain run read DIFFER on both sides because of the missing flag): 00407040 goes from
  FAIL(7) to FAIL(5); the DeleteFile split FAIL and the CDriveManager SHARED_HEADER line are gone, and the rest is on both sides. 009e4b70 goes
  from FAIL(4) to FAIL(2); the self FAIL and the CDriveManager SHARED_HEADER line are gone, and CAFile / CWideString LOCAL_CLASS remain on both sides.
- **table** (table/derive_*.txt; TABLE_CHANGES.tsv; HAND_TABLE_CHANGES.tsv; apply_table_dry.txt):
  - The two lines witnessed by 00407040 do not reproduce.
  - `?DeleteDirectory..QAEJ.. 009e4b70 00407040` gets a **replace** to the PDB spelling, same target and witness (TABLE_CHANGES).
  - `?DeleteFile..QAEJ.. 009e4bc0 00407040` is **rewitnessed to 004a2d70** (HAND). The new DeleteFileW pair is already tabled under 0049e740 /
    004a5a40 (NF517: no add). The old spelling is still emitted by the landed 0x004A2D70, so the line is kept and never deleted (census below).
  - The two import lines witnessed by 009e4b70 reproduce.
  - apply_table --dry: replace 1 / rewitness 1, misses 0, multi-target 21 -> 21.
  - Spelling counts at 0x009E4BC0: 2 at HEAD, 2 after.
- **old-spelling census** (census/old_spellings.txt):
  - QAEJ DeleteDirectory: emitted only by the two unit rows, so after landing no landed object emits it.
  - QAEJ DeleteFile: still emitted by the landed 0x004A2D70 CWorld::LoadHeroStateInternal (its row-local `long DeleteFile`; witness501s
    grade_src of its HEAD source: RELOCATION_MATCH, DISP32 pair at leaf offset 211 -> 0x009E4BC0, untabled at HEAD).
  - Hence the HAND rewitness. The HEAD tests mention CDriveManager only in host-only models.
- **hash-keyed lists** (hashlists.txt; HASHLIST_CHANGES.tsv): datum_witnesses has the 00407040 PClass line, and its hash equals
  naming_status.row_sha1 of the HEAD source. Its replacement hash is the new source's sha1 (no ../src/compiled include), and the new object
  still binds the datum. einit_anchors / einit_thunks: 0 lines.
- **T3** (T3_PULL.tsv, T3_CLOSED.tsv, evidence/t3_grep.txt): no line names 0x00407040 or 0x009E4B70 in any column. Five lines name relocation
  targets: nf303 658 (0x009E4BC0), nf303 843 and nf404 3139 (0x0099B510), nf299 495 (0x0099BE70 / 0x0099BF30, column 4), and nf460 3331
  (0x0099AF00, column 4). All five are pull_and_restore, since the unit answers none of them. Line 658 stays open because 0x004A2D70 still binds
  the stand-in. T3_CLOSED: none.
- **tracker** (trkdiff.txt; evidence/EXPECT.txt written first; own sandbox base at HEAD = lwh1/post_trk, 0 differences): agree_pdb 32,730 -> 32,731.
  - Moves: exactly EXPECTED_MOVES.tsv, 009e4b70 agree_unverified -> agree_pdb (pdb_sets egor,fablewin).
  - 009e4bc0: split_fixable -> split_fixable, with only its witness list changing (00407040 -> 004a2d70).
  - 0 NEW_SPLIT.
  - The sandbox applied TABLE_CHANGES, HAND_TABLE_CHANGES, SELF_SYMBOLS and HASHLIST_CHANGES.
- **land_check pre** (land_check_pre_rundir.txt; run after the locks were released): the screen passes. The run stops at holds only because
  the claim line `wfh2 header-port workflow` is still `claimed`. Stage 3 (stale) is covered by the own check in ../../evidence/stale_check.txt:
  orig/ sources and tests and the header base are cmp-equal to the repo, and head/payload.json source/test equal the repo files.

## Lands
rows/00407040.cpp, rows/009e4b70.cpp, HEADERS_wh2a_f571_2.diff, TABLE_CHANGES.tsv (1 replace), HAND_TABLE_CHANGES.tsv (1 rewitness),
SELF_SYMBOLS.tsv (009e4b70), HASHLIST_CHANGES.tsv (datum_witnesses 00407040 row_sha1), T3 pull_and_restore x5.
Follow-up F-WH2A-1 (not this item): 0x004A2D70 onto engine/CDriveManager.h FABLE_RETAIL_CDRIVEMANAGER (DeleteFileW, already declared) closes
0x009E4BC0. That is a naming-lane row with no header change.
