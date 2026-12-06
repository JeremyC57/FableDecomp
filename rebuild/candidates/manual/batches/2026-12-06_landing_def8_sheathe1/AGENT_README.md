# runs/sheathe1 (agent DEF8, 2026-12-06): 0x0069FFD0 CCreatureAction_SheatheItemToInventory ctor (GetAnimationToUse form) + its 3 binders (PRIORITY def9)

land_scripted run dir (unit: owner + binders, DEF7 ruling 2), 4 rows, worktree wt_DEF8 83198efed4. Unblocks 0x0062CA20 (CWorld, BEST AFTER).

| row | change | grade |
|---|---|---|
| 0069ffd0 owner | self ??0...@@QAE@PAVCThingCreatureBase@@PAVCCreatureActionBase@@J@Z -> ??0CCreatureAction_SheatheItemToInventory@@QAE@AAVCThingCreatureBase@@PAVCCreatureActionBase@@J@Z (Ego_r + FableWin; bound, witness 0x00692F30); port onto the shared header | RM PASS strict |
| 006dd980 binder | local decl + call `(*owner, 0, 1002)` (the CCreatureAction_SheatheTrophy inline ctor) | RM PASS; strict HEADER_POLICY (local models, as HEAD) |
| 007ece60 binder | local decl + call `(*user, 0, 100)` | RM PASS; strict HEADER_POLICY (as HEAD) |
| 007edcd0 binder | local decl + call `(*holder, 0, 100)` | RM PASS; strict HEADER_POLICY (as HEAD) |

- **Owner form:** the shared engine/CCreatureAction_SheatheItemToInventory.h (declares this ctor and the private static GetAnimationToUse 0x0069F3E0) with the
  R1 IMPLICIT_DTOR opt-in, over the prelude of landed 0x0069F0F0 (as runs/sheathe2). The HEAD row graded GetAnimationFromName / DeleteCreatureAction
  free stand-ins for 0x006924B0 / 0x00668610 (RELOC_NAME warnings); the port calls the bound PDB names. No header change.
- **Binders:** only the declaration's first parameter (pointer -> reference) and the call's argument (`p` -> `*p`) change; objdump -d of the binder objects
  is identical HEAD v new; each now references the AAV spelling.
- **TABLE_CHANGES.tsv:** delete the pointer-form line (witness 0x006DD980): no landed row binds it after this run.
- **Checks (evidence/, non-strict objects for the binders):** pk_all 0 NEQ x4 HEAD / new; vtgate: owner 1 vftable 70 slots 0 unbound. relsym / vtgate on 0x006DD980:
  its local CCreatureAction_SheatheTrophy model emits ??_7CCreatureAction_SheatheTrophy@@6B@ with a `v00` slot (unbound) -- identical at HEAD (pre-existing, not
  introduced here): RULINGS_NEEDED line 3 (land as a binder edit, or hold the binder; without it the delete line must stay out and 0x0069FFD0 stays split).
- **RENAME_MAP.tsv** for post stage 5b (the three binders, old pointer form -> AAV). land_scripted marks them binders (UNITS unit = 0069ffd0) and applies a
  TABLE_CHANGES line only when its witness lands: if 0x006DD980 is held, the delete drops out by itself. No other compiled row spells the pointer form.
- **vtcheck (owner):** 70 slots, 0 mismatch (slot 0 ??_G 0x006A08F0 unnamed, NOADDR slot 0).
- **Tracker (measured):** 0069ffd0 split_fixable -> agree_pdb (with the delete applied).

- **R522-7 (rename or port, per row):** see $A/R522_7.tsv; every row here: 0069ffd0 PORT; 006dd980 RENAME; 007ece60 RENAME; 007edcd0 RENAME;  ports use existing opt-ins only, no header edited. Stale check re-run against repo HEAD 000d368a5e: orig/ unchanged.
