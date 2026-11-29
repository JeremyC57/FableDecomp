# C31W: Codex pass 31 wave 2, verified for landing (2026-11-29)

Graded with repo tools only, against the current HEAD headers. C31L's pinned tree equals HEAD `rebuild/include` except `SalFrame.h`,
which no wave row uses. Package scripts were never run, and no header changed, so no `HEADERS/` and no equivalence run were needed.

Sandbox roots:
- `work/root`: symlinks to the repo.
- `work/root_sh`: the same, but `rebuild/src/compiled/00/b4/` is a real directory holding the new 0x00B4B8B0 owner file.

## Result: 2 of 10 rows LAND, 8 HOLD

| Row | Verdict | Deciding gate |
|---|---|---|
| 006E3B90 CTCTalk::Update | **LAND** with `UNITS/talk` | all gates |
| 00B4D370 CEngineShadowRenderer::UpdateShadowSpace | **LAND** with `UNITS/shadow` | all gates (Option S thin row) |
| 008D5AA0 | HOLD | strong duplicate inside the unit (LNK2005 ReleaseMissile) |
| 009A2000 | HOLD | unit not mechanical (0x0122A610 respell and the font module registration) |
| 009F57A0 / 00A19430 / 00850A80 | HOLD | tracker: no packaged companion (00850A80 also has Codex's open check) |
| 00879900 | HOLD | pk_all (leaf-referenced NEQ copy) and the overlay is not folded |
| 006E5A00 / 00988E80 | HOLD (record only) | purity |

The rows-only tracker on current HEAD gives the same 18 splits as C31L (`evidence/tracker/tracker_rows6.tsv`).

## Units ready to land (`UNITS/`, land_scripted run dirs)

Each unit dir holds `rows/`, `tests/`, `orig/` (the HEAD file), `head/payload.json` (staleness), `RESULTS.tsv`, `UNITS.tsv`,
`SELF_SYMBOLS.tsv` and `TABLE_CHANGES.tsv`. Both TABLE_CHANGES files pass `apply_table.py --dry` on a copy of the table: 0 misses and no new
multi-target symbol.

### talk: 0x006E4950, 0x006E4F30, 0x006E5100, 0x006E5390
Codex's vector<CAnimInit> rewrites of four landed STLport rows (local SPhonemeAnimRecord / CRetailVector stand-ins -> CAnimInit.h + fable_containers.h).
- **Self respells:**
  - 006E4950 `_M_allocate_and_copy<SPhonemeAnimRecord>` -> `<CAnimInit>`;
  - 006E4F30 `reserve` -> `vector<CAnimInit>`;
  - 006E5390 `CRetailVector_006e5390::push_back` -> `vector<CAnimInit>::push_back`;
  - 006E5100 is unchanged (`_M_insert_overflow<CAnimInit>`).
- **Grades:** every member is RELOCATION_MATCH PASS, both HEAD and new, on its catalog flags (none) and its own test. The catalog pass patterns
  are unchanged. The leaf bytes are raw-equal HEAD v new (`evidence/units/objcmp_*.txt`).
- **Symbol changes:** only the CAnimInit respells, the leaf of 006E5390 moving from strong to pick-any (an explicit template instance), and
  allocate taking the STLport `(n, const void*)` form.
- **Gates:** pk_all shows no NEQ copy, there is no vftable, and no strong duplicate.
- **Tracker:** with 0x006E3B90 it shows 0 new splits, and the 006E5100 split closes (`tracker_talk2.tsv`, repo stable during the run). The row
  alone opens 2 splits, so land the row and the unit in one batch.

### shadow: 0x00B4B8B0 owner, binders 0x00788AEF and 0x00C0B130
- **00B4B8B0:** Codex's address-ordered Option S owner (CalcLocalWorldToBaseShadowSpace, then UpdateShadowSpace).
  - `/d2inlT314`; RELOCATION_MATCH PASS both HEAD and new; leaf raw-equal.
  - The new object also defines UpdateShadowSpace strong, as an S owner should.
- **00788AEF:** respelled UpdateTrap (QAE) -> `?UpdateStrikeAction@CTCMeleeTrap@@AAEXXZ` (Ego_r + FableWin).
  - `/O1`; RELOCATION_MATCH PASS both HEAD and new; leaf raw-equal.
  - It now calls `PerformPossibleTrapDamage` (Ego_r + FableWin) and binds 0.25f as `__real@3e800000`.
- **00C0B130:** GetPitch, self unchanged; RELOCATION_MATCH PASS; leaf raw-equal. It binds the literals 0.25f / 4.0f in place of
  `_kMinPitch` / `_kMaxPitch`.
- **Thin row 0x00B4D370:**
  - The only change is the include, respelled to the repo path
    `#include "../src/compiled/00/b4/CEngineShadowRenderer_CalcLocalWorldToBaseShadowSpace_00b4b8b0.cpp"` (the landed S-row form).
  - RELOCATION_MATCH PASS on `work/root_sh` with VTOOL_T 840 under strict headers, and the graded symbol is the Leaf.
  - Codex's shadow overlay headers are already in HEAD: CMatrix4x4.h differs by one comment, and C3DVector.h / CTCTrapBase.h /
    CTCMeleeTrap.h only by `#elif` spellings and pins. No header change was made.
- **Link:**
  - owner + binders + definers: 0 duplicates;
  - thin row beside its owner: 2 duplicates. This is by design: the S thin row is never linked with its owner.
- **Tracker:** 0 new splits; 00788AEF and 0123078C splits closed. 0123078C and 0123088C lose their data-name bindings (RULINGS).

### Coordinator edits (before land_scripted for shadow)
- **0x00B4B8B0:** set `CompilerFlags = '/O2 /Oy /W3 /d2inlT314'`.
- **0x00788AEF:**
  - set `CompilerFlags = '/O2 /Oy /W3 /O1'` and `PassPattern = '00788aef_TEST PASS'`;
  - relabel the catalog name CTCMeleeTrap::UpdateTrap -> CTCMeleeTrap::UpdateStrikeAction.

  recheck.py turns these flags back into the graded `/d2inlT314` and `/O1`.
- **Order:**
  1. UNITS/shadow (land_scripted);
  2. then `land/payload.json` by vland: 0x00B4D370 includes the landed owner file;
  3. 0x006E3B90 by vland in the same batch as UNITS/talk.
- **Bindings:** the vland rows' own bindings are recorded by `vland --land`. The units' bindings are in TABLE_CHANGES.
- **Self symbols:** update self_symbols.tsv from each unit's SELF_SYMBOLS.tsv.
- **Gates already clear:** none of the nine addresses has a T3_PORT_QUEUE line, or a landed includer of its file. The only open claim is
  C31W's own wave-2 line; close it at landing.
- **Locks:** C31W holds the nine LAND addresses in `$S/w22/nflocks`: 006e3b90, 006e4950, 006e4f30, 006e5100, 006e5390, 00b4d370,
  00b4b8b0, 00788aef, 00c0b130. C31W also locked 11 addresses while grading the held units (008d5aa0 with its 7 companions, 009a2000,
  009a25d0, 009a60d0). All 11 are released, which restores the pre-session state: none had a lock directory before. No other lock was
  touched.

### Catalog relabels (optional; the tracker shows no catalog_standin for these)
These names still describe the old stand-ins:
- 006E4950 `std::vector<SPhonemeAnimRecord>::_M_allocate_and_copy<const SPhonemeAnimRecord*>` -> `std::vector<CAnimInit>::_M_allocate_and_copy<const CAnimInit*>`;
- 006E4F30 `std::vector<SPhonemeAnimRecord>::reserve` -> `std::vector<CAnimInit>::reserve`;
- 006E5390 `CRetailVector_006e5390::push_back` -> `std::vector<CAnimInit>::push_back`;
- 006E5100 `std::vector::_M_insert_overflow` may take `<CAnimInit>`.

Change each in auto-re-candidates.tsv, functions.tsv and the build_candidates.ps1 Module. The only vland WARN in the LAND set is 00788AEF's
STANDIN_LEAF (above).

### Companion v HEAD (staleness)
- **Full replacements.** All seven LAND companions are Codex's rewrites of whole files, not patches. Each was taken whole; no rebase was
  needed or made.
- **Base check, without git.**
  - Codex's recorded "before" spellings equal HEAD's current ones: 006E3B90's NAME_FIXES.tsv wrong_spellings are HEAD's spellings (three self
    symbols and 006E5390's InsertGrow binding), and VERIFICATION.md names g_someConst (00788AEF) and kMinPitch (00C0B130), which HEAD still binds.
  - No landing batch after the package base (bc34d83791) names any of the seven, apart from p31's own records.
- **Staleness at landing.** `head/payload.json` equals the current landed source (asserted when the unit dirs were written), so
  land_scripted's staleness check holds the unit if the source changes before landing.

### Extra checks on the LAND set
- **Reverse duplicate (GOTCHAS nf402).** The two newly strong names are UpdateStrikeAction (00788AEF) and UpdateShadowSpace (in the owner).
  - The headers only declare them, with no inline body.
  - Their landed binders are 0x00788B0A (the real UpdateTrap) and 0x00B4F390 (UpdateShadowScene). Both only call them.
- **Purity.** crawl/purity.py grades all 9 LAND sources and their 9 tests `genuine` (`evidence/purity_land_set.txt`). None calls an asm helper.
- **NF493 overlap.** None of NF493's 16 locks is in the LAND set or the relocation targets it touches (37 addresses). NF493's
  HEADER_EDITS.tsv touches only CShaderRenderManager.h and CUserProfileManager.h.

## Final LAND set checks
- **Grades:** `evidence/grades/` (GRADES_SUMMARY.txt and every vland log).
- **Link:** /FORCE link of 006E3B90 + the 7 unit objects + their landed definers (C31L's HEAD definer objects): 0 duplicates. The planted
  second copy of 00788AEF.obj gives 1 (`evidence/link/final`).
- **Tracker:** the final run (talk + shadow + both rows) shows 0 new splits, 3 closed (006E5100, 00788AEF, 0123078C) and 13 changed
  (`tracker_final.tsv`). Every tracker pair ran HEAD baseline then dry run back to back, with the catalog / table / self_symbols checksums
  equal before and after.
  - An earlier baseline went stale when the repo's working tree changed at 07:19: 0x00931390 appeared in the catalog. The first talk run is
    discarded.

## Holds, in detail
- **008D5AA0:**
  - With all 7 companions the tracker shows 0 new splits (`tracker_missile7.tsv`). The link, however, gives LNK2005 on
    `?ReleaseMissile@...@@AAEXPAPAVCThing@@0AAJ@Z`: companion 008D5790 is strong, while the row's copy is the header body, pick-any. This is
    the conflict Codex's SEPARATE_OWNER_LINK.tsv records.
  - Dropping 008D5790 leaves 1 split at 008D5790 (`tracker_missile6.tsv`).
  - The six other companions pass HEAD and new (MATCH / RELOCATION_MATCH PASS, leaf raw-equal). They are kept graded in `work/units` for
    the follow-up.
  - Catalog relabels the unit would need: 007BED40 / 007BED50 to SetDecapitate / SetCanBeDeflected (catalog_standin otherwise).
- **009A2000:**
  - The 009A25D0 and 009A60D0 patches apply to HEAD with `patch --dry-run`, and fix 013C5A70 / 74 / 78.
  - 013C82F8 needs a respell of the landed `_$E2` 0x0122A610 (and its initializer 0x01223FC0) to the PDB type PendingLoadedGlyph. The
    package gives only `pending_glyph_array.cpp`, a two-line data definition with no row form or test.
  - Codex also wants Preload, 009A0F90 and 009A1020 built as one module TU for the shared anonymous-namespace cache data.
  - Both are registration authoring, not a rebase.
- **009F57A0, 00A19430, 00850A80:** their split targets have no companion in the package (searched by address and by symbol across
  pkg/work, naming, respell and the TSVs).
- **00879900:**
  - Codex's own pick-any record has a leaf-referenced NEQ copy (0x00879070, 1251 B).
  - The registered_camera overlay changes 4 shared headers and adds 1.
  - cl timed out twice for C31L, so it was not retried.

## Record only: purity (ASM_RULES rules 3.2 and 5; `evidence/purity_006e5a00_00988e80.txt`)
Both rows call helpers whose headers pass purity.py's evidence rule. Each fails only because the row's own evidence line is missing or
malformed.
- **006E5A00 CScriptConversation::FrameUpdate:**
  - It calls GFFloatToLongCeil and has no `// Retail-asm:` line.
  - It needs a line citing the retail sites with `0x` and one of the helper's instructions, for example
    `// Retail-asm: 0x006E5E69 fistp dword [ebp-10h] / fild (GFFloatToLongCeil), again at 0x006E5F6E`.
  - It includes GFFloatToLongNear.h without calling it; that is harmless.
- **00988E80 CShaderRenderManager::UpdateLocalisedSphereMapping:**
  - It calls AlignedSetMultiplyTransposed (CMatrix4x4AlignedSSE.h).
  - Its line `// Retail-asm: 00988ed3 uses ...` has no `0x` (purity's address regex needs one) and names no instruction.
  - It needs, for example, `// Retail-asm: 0x00988ED3 movaps xmm0,[edx] / mulps / shufps (AlignedSetMultiplyTransposed)`.
- **Rule 4:** a per-site attempt table is due in the row comment or batch README, unless the helper's table is ruled to cover it (RULINGS).

## Gotcha found (lane)
The first wine call after a fresh wineserver starts winedevice.exe, which inherits the caller's stdout pipe. vland's
`subprocess.run(capture_output=True)` then waits until VTOOL_T, and the row grades SRC_FAIL TIMEOUT: 006E4950 HEAD, first job. Later calls
are fine. Warm wine first with output to /dev/null, or regrade that first row.
