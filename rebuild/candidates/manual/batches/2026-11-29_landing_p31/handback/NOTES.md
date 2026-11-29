# C31L: Codex pass 31 hand-back, verified for landing (2026-11-29)

Everything was graded with repo tools only, against the repo sources plus the patched headers. The headers sit in a sandbox root
`work/root_new`: symlinks to the repo, with `rebuild/include` pointing at `work/trees/pinned`. Package scripts were never run.

## Result
- **8 of 57 rows LAND.** 7 are new rows in `land/payload.json`. 0x009BEF80 replaces a landed row in place, as part of `UNITS/viewport`.
- **49 HOLD.** `VERDICTS.tsv` gives the deciding gate per row.

| Codex stage | LAND | HOLD |
|---|---:|---:|
| verified (19) | 8 | 11 |
| primary_matched_review_open (21) | 0 | 21 |
| primary_differs (17) | 0 | 17 |

The LAND rows are 009FDBA0, 00A475C0, 00B2FD60, 00BC9B30, 00BE3970, 00BE4660, 00BE4FE0 and 009BEF80. Each one passes all of these:
- RELOCATION_MATCH / MATCH on its own `// Flags:`, with no sweep, under `LANDVERIFY_STRICT_HEADERS=1`, and its test prints PASS;
- purity genuine, and no `__asm` / `naked` / `_emit` in the row or its test;
- graded symbol equals the `// Leaf:`, with no RELOC_IDENTITY;
- pk_all: no NEQ or ambiguous copy;
- vftables not short;
- no LNK2005 in the /FORCE link with its definers;
- names in Ego_r + FableWin;
- tracker: 0 new splits.

## Units that go in (`UNITS/`, land_scripted run dirs: RESULTS.tsv, UNITS.tsv, rows/, tests/, head/payload.json)

| Unit | Members | Notes |
|---|---|---|
| `viewport` | 009BEF80 (row), 009C1220, 00A0AAC0, 00B869A0 | Without 009C1220 and 00A0AAC0, the row adds 2 tracker splits. With the unit, the 009BEF80 split narrows from 4 spellings to 3. |
| `weathervane` | 00732D00 | NF418-granted. The self respell QAE -> UAE gives agree_unverified -> agree_pdb. |
| `stripifier` | 009B4A20, 00F3B970 | Closes the existing split at 005135D0 (split_unknown 3 -> agree_std). |

- Every member is RELOCATION_MATCH / MATCH with its test PASS, on its own catalog flags (none) and its own test. A HEAD test is kept where Codex
  supplied none (009C1220, 00A0AAC0, 00B869A0).
- Units are not stale: each unit's HEAD source equals the current repo source.
- None of the 162 NF490 / NF491 addresses (`CHANGED_SINCE_START.txt`) is a LAND row, a unit, a companion, a definer or an
  equivalence row.

Held units:
- **00F3D830** (stripifier CalcSectionScore): DIFFER 341v333 on the patched headers.
- **00D071F0** (gate Alloc respell): held with its consumer 0x00D0D910. Its Alloc still collides with that row (LNK2005).
- **The 11 minion sort respells** (00932330 .. 009328D0): all pass, but they are held with their consumer 0x00931390 (bounds).

Coordinator edits for 009BEF80:
- drop the catalog `Grade = 'asm_bake'` line;
- change PassPattern `FABLETLC_DISPLAY_INTEGER_VIEWPORT_BEHAVIOR PASS` to `009bef80_TEST PASS`;
- the file name says SetViewportInteger.

Catalog relabels the tracker shows (T0 catalog_standin, no compile):
- 009C1220 `sub_009c1220` -> `boost::scoped_ptr<CRenderManager>::get`. This name is in FableWin only.
- 00A0AAC0 `Nop_ret0_00a0aac0` / `Global_FableViewportE2` -> `CRenderManagerCore::OnPostViewportChanged`.

## Headers
- **Patch.** All 175 PATCHES.json records apply strictly: 84 base hashes match at HEAD, 18 files are new, each old_text hits exactly once.
  - Record 85 (`engine/CQ_OpeningGraveyardSecretPassageScript.h`) carries a mojibake en dash in a comment. Its new_text was re-decoded
    latin-1 -> utf-8.
  - After that, all 102 files match their result SHA-256 and are byte-identical to `pkg/hdr/final/`.
  - Without the re-decode, that one file differs from final/ by that one comment character.
  - Evidence: `evidence/header_apply.tsv`.
- **Asm.** `__asm` appears only in the new `engine/SalFrame.h`, the 0x00C6B260 helper. There is no `naked` and no `_emit` in any header.
- **pin_asserts.** 23 asserts moved in 6 headers: CCreatureAction_FireMissileWeapon.h (10), CNavigatorFlyer.h (5),
  CPersonalScript_EmptyScript.h (4), CTCMeleeTrap.h (2), CScriptGameResourceObjectBase.h (1), CTCMultiArrow.h (1).
  - They are pinned with FABLE_STATIC_ASSERT_AT. One new assert in C3DVector.h line 50 stays unpinned.
  - `HEADERS/` is the pinned tree: 102 files plus `HEADERS/HEADERS.diff` against HEAD. It differs from final/ only in those pins
    (`evidence/pin_delta_vs_final.diff`). All grades used the pinned tree.
- **Equivalence.** `equiv_check.py` over the whole catalog (57,396 rows), HEAD include v pinned, found 4 differing rows:
  - sources of 0047756C and 00477964;
  - tests of 0064AE80 and 0064E978.
  - Each grades RELOCATION_MATCH PASS on both trees. The objects are byte-equal (raw and masked) with identical defined / undefined
    external symbol sets, so there are no remangles (`evidence/equiv_objcmp.txt`).
  - Rerun on the 162 rows NF490 / NF491 changed: 0 differing.
  - Control: a planted typedef at the top of C3DVector.h, outside every `#if`, flagged all 40 sampled includers
    (`evidence/equiv_control.tsv`).

## Other gates (evidence/)
- **Grades.** `grades/` (every vland log), `units/`.
- **pk_all.** `pk_all/` covers every MATCH row object and unit object: the copy table, a summary, and per-row gate JSON.
  - The vftable check maps each table by its bound address, or by finding the row's own leaf slot in retail.
  - It compares known slot targets, and checks that the next retail dword belongs to another class: the script tables are adjacent with
    no RTTI.
  - No table is short.
- **Strong duplicates.** The /FORCE link (`link/`) of each row with its landed definers: the 100 landed rows whose graded self symbol,
  or pk_all address, is a copy the row defines, compiled on the patched headers. Reported per object pair.
  - The final LAND set (8 rows + 6 unit objects + their definers) gives 0 duplicates (`link/final/land.txt`).
  - The planted control (a second copy of 009FDBA0.obj, a strong leaf) gives 1 duplicate (`link/final/ctl.txt`).
- **Tracker.** Dry run in a shadow repo (`tools/trk_sandbox.py`; its copy of naming_status.py never calls git).
  - Rows-only: 21 new splits, all attributed (`tracker/tracker_rows_only.tsv`).
  - Rows + units: `tracker/tracker_rows_units.tsv`.
  - Final LAND set, rerun on the current repo after the NF491 landing: 0 new splits, 1 closed, 1 narrowed, no unattributed change
    (`tracker/tracker_final.tsv`).

## Special rows
- **Bounds rows.** All three cuts start with int3 padding but hold uncatalogued code, not in auto-re-candidates.tsv or functions.tsv:
  - 0x00931390: 0x009322B0, 19 B;
  - 0x00795300: 0x00797740, 14 B, and 0x00797750, 11 B;
  - 0x00C72200: 0x00C724F0, 18 B.
  - These are catalog additions for the owner. The three rows are held.
- **0x00C6B260.** Held: crawl/purity.py grades it naked_asm. Details in RULINGS_NEEDED.tsv.
  - The bytes match when purity is bypassed. That grade is information only.
- **0x009BEF80.** The new source and test are asm-free (purity genuine). Its caller edits are gated as the viewport unit above.
- **Binder / name reviews** (the tracker decided):
  - 00C461E0: held. One new split (the landed caller 00C36430 binds two Init spellings), and the descriptive name is unregistered.
  - 00642AA0: held, by the strong-duplicate gate.
  - 0078FD60: held, by pk_all.
  - 00795300 and 00931390: held, by the bounds check.
- **Purity-held rows (006E5A00, 00988E80).** Each calls retail-asm helpers without a valid `// Retail-asm:` line.
  - Both byte-match when purity is bypassed.
- **00B4D370** is an Option S thin row on Codex's rewrite of the landed owner 0x00B4B8B0, held: on the repo layout it is SRC_FAIL (3rd attempt, idle); attempts 1-2 under load hit cl TIMEOUT. **00879900:** cl.exe timed out at 400 s and again at 840 s.
  - 00879900 also needs the unfolded registered_camera overlay.
- **Differs.** The 17 primary-differs rows stay reserved.
  - Those that compile confirm DIFFER.
  - SRC_FAIL on repo + patched headers: 00BD3070, 00E20600, 00EF9280, 00F1EED0, 005AC10E. Some are cl timeouts; first errors are in
    `work/clerr/`.
  - 00502E90 fails HEADER_POLICY.

## Locks
C31L holds the 8 LAND rows in `$S/w22/nflocks`. The 11 other rows C31L locked while grading have been released again.
land_scripted.py holds any address under a live lock, so release or relock these 8 at landing.

## Landing mechanics (read before running land_scripted.py)
- **Table changes.** land_scripted.py never calls record_bindings, so each unit dir carries a `TABLE_CHANGES.tsv` (apply_table
  format, witness = unit member). The tracker's "005135D0 closed / 009BEF80 narrowed" result depends on them.
  - weathervane: delete `?g_zero@@3MB`.
  - stripifier: delete the two old 005135D0 spellings.
  - viewport: delete `SetViewport(void*)`; add the 3 bindings of the 009BEF80 replacement.
  - Each one passes `apply_table.py --dry` on a copy of the table: 0 misses, no new multi-target symbol.
  - The 7 new rows' bindings are recorded by `vland --land` itself (GetEdgeStrip 00BDC980, push_back 00BE4380 / 00BE4F90 / 00BE5950).
- **T3_PORT_QUEUE reservations.** land_scripted holds an address the queue names:
  - 0x00732D00: nf418 line 3791. Use `--release-t3 nf418`.
  - 0x00F3B970: nf309 line 1657. Use `--release-t3 nf309`.
  - 0x009BEF80: nf313 line 1730. That line also names 0x00B869A0 in its text, so `--release-t3 nf313` releases 009BEF80 but
    land_scripted would still hold 00B869A0 (released only when it is the line's column-2 address). Close or split that line by hand.
- **Unit binders.** With a named unit id, land_scripted treats every member as a binder and skips the graded-symbol check. The RESULTS
  `new` column is the reference: each new symbol was confirmed by C31L's grade of the member's object (rowcheck: graded symbol == Leaf).
- **Asm-free.** No `__asm` / `naked` / `_emit` in any unit row or test, including the HEAD tests kept for 009C1220, 00A0AAC0 and 00B869A0.
- **Companion closure for the LAND rows.** Codex's other companions of 009FDBA0 (009CC210) and 00BE3970 (00B6D0B0, 00B6D250, 00BE4380,
  00BE4400) were graded: all RELOCATION_MATCH PASS, HEAD and new.
  - None is needed: the LAND rows bind only spellings already present at those addresses.
  - Every relocation pair of every LAND row and unit appears in the final tracker spellings at its target.
  - No address went to agree_unverified / standin / unmeasured.
  - These companions only fix existing splits. They are outside the granted list and are not handed in.
