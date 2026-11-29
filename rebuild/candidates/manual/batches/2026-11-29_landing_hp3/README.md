# Landing hp3 (2026-11-29): CUserProfileManager, FreeBuffer, IsShieldActive, the CWorldMap protected trio, UpdateFogColour

Hand-back: `pending/2026-11-29_hp3_handback/` (NOTES, VERDICTS, RULINGS_NEEDED, NAME_FIXES, CATALOG, HEADERS.diff).

## Headers (add-only opt-ins)
- `engine/CBankFileAsyncData.h`: `FREEBUFFER_BODY`.
- `engine/CTCPhysicalShieldSpell.h`: `ISSHIELDACTIVE` (a declaration in the retail branch).
- `engine/CWorldMap.h`: `LOADFROMFILE_PROTECTED`.
- equiv_check: 0 of 57,425 rows differ; the planted control flagged all 258 direct includers.
- The background-tree header (`candidates/background_tree_static_lod_compiled.h`, LOADTASKS_PRIVATE) is NOT landed: it belongs to the
  held bgtree_private unit.

## Units (land_scripted, `2026-11-29_landing_hp3_<unit>/`): 16 rows, 0 held

| Unit | Rows | Selves |
|---|---|---|
| profile_gamma | 0x00437470, 0x00437490 | `?Get@T@@` -> GetGamma / GetHUDAlpha QBE |
| freebuffer | 0x009D5410, 0x009D5BF0 | FreeBuffer AAE (body moved to the header; 0x009D5BF0's object equal) |
| shieldactive | 0x0079DCB0 | `?IsSet@T@@` -> `?IsShieldActive@CTCPhysicalShieldSpell@@QAE_NXZ` (closes T3 nf296 line 412) |
| worldmap_protected | 0x004FCA50, 0x004FDBC0, 0x004FE030 + binder 0x00507C30 | QAE -> IAE |
| profile_volume | 0x0047CFC2, 0x0047CFD3, 0x0054A510, 0x0054A4F0, 0x00621720, 0x00621C80 | GetSoundVolume / GetDialogueVolume / GetCameraSensitivity / GetMusicVolume QBE |
| fogcolour | 0x009897C0 | `?UpdateFogColour@CShaderRenderManager@@AAEXXZ` |

- Catalog: 6 relabels (catalog + manifest; the file renames are skipped, as with every relabel this round), and 0x0079DCB0's Module is
  now CTCPhysicalShieldSpell.
- Tests: 8 changed tests installed by hand (land_scripted copies rows only), with the HEAD copies snapshotted.
- self_symbols for the 14 changed selves, plus first lines for 0x009D5BF0, 0x00507C30, 0x00621720 and 0x00621C80.
- **Table repair:** 0x00507C30's three CWorldMap lines were rewitnessed QAE -> IAE by hand. HP3 expected land_scripted to record the new
  pairs; it does not, and the tracker showed 3 new splits until the lines were fixed.
- T3: line 412 (retagged `hp3p`) closes. The queue diff is exactly that 1 line.

## Rulings (advisor, as the expert game reverse engineer)
- **Q1 (RHP3-1):** the header body is right. One `?:` body is EQ at 0x0047CFC2 under `#pragma optimize("s",on)` (17 B, a size-optimised
  TU: 0x0047CFC2 + 17 = 0x0047CFD3, unaligned and back to back) and at /O2 at 0x0054A510 (18 B). The /O2 NEQ copies are mode-only and
  unreferenced. The rows use the repo's standard `#pragma optimize("s",on)` form (7,309 rows do). NF493's "18 v 17" premise is
  corrected in its NOTES.
- **Q2:** the 0x00621720 / 0x00621C80 GetMusicVolume -> GetDialogueVolume respell is accepted. Their two new copies are RHP3-1 mode-only
  copies, unreferenced (pk leafref n).
- **Q3:** 0x00BF8810 reproduces DIFFER(794v912) on HEAD and has never matched (FINDINGS_LOG). bgtree_private (4 rows + the header)
  is held for HP4.
- **Q4:** the inline `??0CRGBFloatColour@@QAE@MMMM@Z` NOADDR copy is pick-any and not leaf-reached; accepted.
- **Q5:** the route for 0x00A02140 is accepted; nothing lands now (HP4).
- **Q6:** 0x00919A30 stays held (identity research).
- **Q7:** NF491's 9 lines stay. HP4 replaces their reasons with HP3's blockers. The two wchar_t lines close only after their registry
  lines exist.
- **Q8:** line 412 closes.
- **Q9:** accepted.

## Checks
- **Tracker** (after NF496): agree_pdb 31,461 -> 31,473, 0 new splits, 8 splits close.
- **Purity:** HEAD v new unchanged on all 16 rows.
- **Coordinator regrades on the new headers:** NF496's 6 rows all RELOCATION_MATCH PASS. The 33-object link set (HP3's lists, without the held bgtree rows) is all PASS; the /FORCE link has 0 duplicates, and a planted copy of 0x009D5BF0 adds 1.
