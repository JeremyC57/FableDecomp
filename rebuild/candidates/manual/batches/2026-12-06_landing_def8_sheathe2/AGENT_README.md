# runs/sheathe2 (agent DEF8, 2026-12-06): 0x0069EF80 CCreatureAction_SheatheItemToInventory ctor (animation-name form) onto the PDB spelling (PRIORITY def10)

land_scripted run dir, 1 row, worktree wt_DEF8 83198efed4.

| row | old self | new self | sources |
|---|---|---|---|
| 0069ef80 | ??0CCreatureAction_SheatheItemToInventory@@QAE@PAVCThingCreatureBase@@ABVCCharString@@PAVCCreatureActionBase@@J@Z (no Leaf line, local models) | ??0CCreatureAction_SheatheItemToInventory@@QAE@AAVCThingCreatureBase@@ABVCCharString@@PAVCCreatureActionBase@@J@Z | Ego_r 0x006C3C10 + FableWin 0x0220FF20; reloc_bindings binds it (witness 0x0069F060) |

- **Form (port):** the shared engine/CCreatureAction_SheatheItemToInventory.h (declares this ctor) with the R1 opt-in
  FABLE_RETAIL_CCREATUREACTION_SHEATHEITEMTOINVENTORY_IMPLICIT_DTOR (as landed 0x0048C950: both PDBs compiler-generated), over engine/CCreatureActionBase.h
  (ANIMCTOR), CAnimationEntry.h (TRANSITION_CTOR), CSoundPair.h, CCountedPointer.h: the prelude of the landed sibling 0x0069F0F0
  CCreatureAction_UnsheatheItemFromInventory ctor (same body shape; the callee 0x006924B0 is ?GetRandomAnimFromName@CCreatureActionBase@@KI..., bound).
  No header change. Test: HEAD's (unchanged).
- **Grades (evidence/):** HEAD strict: SHARED_HEADER_AVAILABLE x5; new RELOCATION_MATCH PASS non-strict and strict.
- **Checks:** pk_all 0 NEQ HEAD / new; relsym 0; vtgate 1 vftable, 70 slots, 0 unbound; vtcheck 70 slots, 0 mismatch (slot 0 ??_G 0x006A08F0 unnamed:
  slot 0, NOADDR allowed by R524-1).
- **Tracker (measured):** 0069ef80 split_fixable -> agree_pdb.

- **R522-7 (rename or port, per row):** see $A/R522_7.tsv; every row here: 0069ef80 PORT;  ports use existing opt-ins only, no header edited. Stale check re-run against repo HEAD 000d368a5e: orig/ unchanged.
