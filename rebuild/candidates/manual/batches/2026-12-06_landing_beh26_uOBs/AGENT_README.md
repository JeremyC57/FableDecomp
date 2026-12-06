# runs/uOBs (agent BEH26, 2026-12-06): two CThingObject slot respells ahead of the 0x007031C0 ctor unit

READY pending RULINGS_NEEDED 1 (may slot respells land ahead of their ctor unit under landing beh25_uTN ruling 2).

Worktree HEAD 6c95006ba3. Grade: vland strict headers + strict leaf, `--recheck-landed`, HOVL = `HEADERS/`. `logs/vland_new.log`: 2 rows, MATCH +
RELOCATION_MATCH, both tests PASS (HEAD's tests and PassPatterns, unchanged), no WARN, 0 RELOC_IDENTITY / RELOC_NAME.

| address | role | old self | new self | grade |
|---|---|---|---|---|
| 0x00702D00 | ??_7CThingObject slot 40 (respell + port) | made-up `?vfunc_40@CThingObject@@QAEJXZ` | `?GetFloorMaterial@CThingObject@@UBEJXZ` (Ego_r + FableWin) | MATCH |
| 0x00703470 | ??_7CThingObject slot 22 (respell + port) | made-up `?vfunc_22@CThingObject@@UAE_NXZ` | `?IsEntitySerialisable@CThingObject@@UBE_NXZ` (Ego_r + FableWin) | RELOCATION_MATCH |

Why a separate run: the CThingObject ctor unit (0x007031C0, ruling 2) needs five slot respells (0 / 8 / 22 / 40 / 64) plus the dtor 0x007042A0; two of
them (OnCreate 0x007032F0, a 380-byte port, and IsCover 0x00703780, whose callee 0x0087C420 carries a wrong landed self, NAME_FIXES) are held, so the
unit cannot land yet (HELD.tsv). These two respells stand alone (no vftable emitted by either TU: vtgate2 GATE2 OK x2, nothing to check) and shrink the
unit. Neither row binds anything in reloc_bindings (no TABLE_CHANGES); no landed row includes either HEAD file.

- GetFloorMaterial: `return PDef->FloorMaterial;` on engine/CThingObject.h _DEFINITION + CThingObjectDef.h _VALIDATE, as the landed GetMaterialOnHitByMelee
  0x00703040 (`PDef->Material`).
- IsEntitySerialisable: `PeekTC(&item) && item->GetPInventory()` -> false, else `!CreatedByOwnerThingCreation`, on engine/CThing.h PeekTC
  (FABLE_RETAIL_CTHING_GETTC_EXPANDED) and engine/CTCInventoryItem.h (TCI_INVENTORY_ITEM = 26, PInventory +0x10 through GetPInventory, _PASS26).

Checks: NF532-4 identity: neither new self is a self, a bound spelling or a `// Leaf:` at another address. pk_all on both objects (`PK_post.tsv`): 0 NEQ (HEAD's two objects: 0 NEQ; 0x00703470 has NOADDR copies only, the inline PeekTC helpers).
land_check pre: no-claim copy PASS (screen, holds, results 2, stale, HEAD graded + pk_head), `logs/REPORT_pre_noclaim.md`.

Header: engine/CThingObject.h (`logs/CThingObject.h.diff`, add-only): new `FABLE_RETAIL_CTHINGOBJECT_OVERRIDES` (slots 8 OnCreate MAE, 11 OnDie MAE, 19, 25, 27,
36, 40 GetFloorMaterial, 48, 49, 57; Ego_r + FableWin each), the CThingObject slot owners no other opt-in declares; the ctor unit will use it with
_DEFINITION / _VSLOTS / _VSLOTS2 / _ONCOLLISION / _ISFRAMEUPDATED / _ONHIT. hdrcheck2 (`logs/hdrcheck2.txt`): default and all 19 pre-existing macros `=same`,
the new macro DIFF by design. Includer proof (ppid.py, direct + one header level, `logs/ppid.txt`): 180 files, 0 differ. Not in BRIEF_DEF21's set.

EXPECTED_MOVES.tsv (trksim2): 2 moves, 0x00702D00 / 0x00703470 agree_unverified -> agree_pdb. No slot lines (no vftable in either object), no relabel.
