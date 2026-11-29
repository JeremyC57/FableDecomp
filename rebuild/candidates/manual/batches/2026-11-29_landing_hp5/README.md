# HP5 landing (2026-11-29): CVolume's nine rows, the CSurface Lock pair, 22 CScriptThing slots

The hand-back is in `pending/2026-11-29_hp5_handback/`; rulings RHP5-1..9 are in BRIEF_NF_BATCH.md. Before copying, every unit's
orig rows and tests and both header bases were checked equal to HEAD.

## Landed (land_scripted, 34 rows; 0 held)
| Unit | Batch | Rows | Change |
|---|---|---|---|
| cvolume_rows9 | `2026-11-29_landing_hp5_cvolume_rows9` | 0x009FCCF0, 0x009FCD10, 0x00A673E0, 0x00A67420, 0x00A67460, 0x00A674B0, 0x00A67730, 0x00A67770, 0x00A67DA0 | Ported onto engine/CVolume.h through new add-only opt-ins (`_LIFETIME`, `_CTORS`, `_DTOR_BODY`, `_RELEASEVOLUME_BODY`, `_SIZEOF_BODY`). Strict goes HEADER_POLICY -> PASS. Two selves respelled to PDB names (RHP5-1): 0x00A674B0 `?GetDimensions@CVolume@@QBE?AVC3DExtentsI@@XZ` (closes its split) and 0x00A67730 `??4CVolume@@QAEABV0@ABV0@@Z`. 0x00A67420 / 0x00A674B0 go strong -> pick-any |
| csurface_lock | `2026-11-29_landing_hp5_csurface_lock` | 0x009F33E0, 0x009F40A0, 0x009F3B00 | New opt-in `FABLE_RETAIL_CSURFACE_LOCK_BODY` (the owner's body as a noinline inline). The 6-byte gap was C2DExtentsI: with the landed `FABLE_RETAIL_C2DEXTENTSI_INITIALISE` the body is 141 B and EQ. C2DExtentsI.h is not edited. All three go strong -> pick-any |
| cscriptthing_slots | `2026-11-29_landing_hp5_cscriptthing_slots` | 22 addresses, 0x004AAA70 .. 0x004AB110 | Regenerated in the landed 0x004AAF40 form onto engine/CScriptThing.h, which already declares the slots (no header edit). rtti_identified -> agree_pdb |

## Gates
**HP5's:**
- Leaves raw-equal HEAD v new; strict PASS.
- r449d static check over all 57,422 landed sources: 0 rows change.
- equiv_check over 429 includers: 0 differ; the planted control flags 247.
- pk: 5 NEQ copies are removed and none added.
- /FORCE link with 44 census objects: 29 -> 7 duplicates, 0 added, all 7 already at HEAD; the planted control adds 1.

**The coordinator's, on the landed tree** (44 objects recompiled before and after: the 34 rows, plus 10 CVolume / GetDimensions caller
rows as a census):
- **vland:** all 49 MATCH / RELOCATION_MATCH, HP4's six CVolume rows included.
- **`??_7` definers (R487-1):** the objects that define `??_7CVolume` / `??_7CVolumeTexture` are the same HEAD v new.
- **Callee spellings (R499-2):** no new object binds a symbol at an agree_pdb address other than that address's self.
- **Symbol change:** the only one is the two intended respells.
- **Callers:** the GetDimensions callers already bound the PDB spelling at HEAD.
- **Tracker** against the pre-landing status: 0 new splits; closed exactly 0x00A674B0; agree_pdb 31,525 -> 31,549; rtti_identified
  2,302 -> 2,280; rtti_conflict stays 98; SHARED_PDB.tsv unchanged.
- **T3:** no line names a unit address.

**Recorded debt, not caused here:** 8 census rows grade HEADER_POLICY under strict, both before and after. Each models a class with a
shared header (CVolumeLockedBox, CPixelFormat, CVolumeTexture, CVolume, and the CTC* set for 0x00705D40). The rows are 0x00A685E0,
0x00A67530, 0x00A68910, 0x00A674E0, 0x00705D40, 0x009FD9B0, 0x00A682A0 and 0x00A67DD0.

## Held, to HP6
- **Six CScriptThing addresses** (RHP5-9): 0x004AAAF0, 0x004AAB10, 0x004AAB30, 0x004AABB0, 0x004AABD0, 0x004AABF0. 44 census rows
  emit pick-any copies of their names, so pk decides.
- **0x009F36E0** (RHP5-2): it still defines `?Lock@CSurface` strongly. Port and rename as one unit.
- **The `?GetPixelFormat@CSurface` duplicate** (RHP5-3).
- **The friend units:** 0x00A02140 (RHP5-5) and 0x009D52D0 with its binder 0x009D5440 (RHP5-6). 0x008F5FA0 is a research hold.
- **The made-up-class rows** (RHP5-7): 877 addresses over 445 classes, by generator.

## Departures (RHP5-8)
- **Accepted, recorded:** one `sleep 0`, one stray `clean.py` call on a nonexistent path, and two prechecks out of order (all rows re-pass).
- **Not accepted:** one call ran `rm -rf` on a variable path. The directory did not exist, so nothing was removed. Running `rm` on a
  variable path is never acceptable, and the briefs now say so in bold.
