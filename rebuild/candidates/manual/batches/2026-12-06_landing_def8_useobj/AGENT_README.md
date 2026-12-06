# runs/useobj (agent DEF8, 2026-12-06): 0x006290E0 ~CCreatureAction_UseObject (implicit) onto the PDB spelling (NAME_FIXES_QUEUE PRIORITY def9)

land_scripted run dir, 1 row, worktree wt_DEF8 83198efed4. Unblocks 0x0062B5B0 (CWorld, BEST AFTER).

| row | old self | new self | sources |
|---|---|---|---|
| 006290e0 | `DestroyMembers` (Leaf line; graded ?DestroyMembers@CCreatureAction_006290e0@@QAEXXZ, local 0xa8 base model) | ??1CCreatureAction_UseObject@@UAE@XZ | FableWin.pdb name set (one PDB); Ego_r + FableWin type records: `public virtual compiler-generated`; reloc_bindings binds it (witness 0x0093EA90) |

- **Form:** the shared engine/CCreatureAction_UseObject.h with its existing FABLE_RETAIL_CCREATUREACTION_USEOBJECT_IMPLICIT_DTOR opt-in (R1: no
  user-declared dtor; retail stores no vptr, GOTCHAS 73) and a DestroyOne emitter (precedent: landed 0x0048C950 ~CCreatureAction_SheatheItemToInventory,
  same defines). No header change. Test: HEAD's (unchanged, PASS_006290e0).
- **Grades (evidence/):** HEAD strict SHARED_HEADER_AVAILABLE; new RELOCATION_MATCH PASS non-strict and strict.
- **Checks:** pk_all 0 NEQ HEAD / new; relsym 0 problems; vtgate 0 vftables (the implicit dtor references none).
- **Catalog:** relabel.tsv `006290e0 CCreatureAction_UseObject ~CCreatureAction_UseObject` (the catalog name is the label-propagated stand-in
  `_global::Dtor_CCreatureActionBaseBase_006290e0`; manifest module `_global`).
- **Tracker (measured, with the relabel):** 006290e0 split_fixable -> agree_pdb; without the relabel -> catalog_standin.

- **R522-7 (rename or port, per row):** see $A/R522_7.tsv; every row here: 006290e0 PORT;  ports use existing opt-ins only, no header edited. Stale check re-run against repo HEAD 000d368a5e: orig/ unchanged.
