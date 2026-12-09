# run ora (agent DEF68, 2026-12-09): 0x0093D720 OnReadyToAttack takes its protected PDB self, with the header opt-in and its four includers

READ FIRST:
- T3 line nf290 (address column 0x008FCFF0, PeekWorldMap) names 0x0093D720 in its text as a BINDER of 0x008FCFF0. This run is a self-only access
  respell of 0x0093D720 and does not touch that binder call (still the made-up `?PeekWorldMap@CAIStateGroupBase@@QAEPAVCWorldMap@@XZ`). RN67-1 case: the
  coordinator sets nf290 aside and restores it. land_check rest stops on it by design (evidence/land_check_rest_noREL.txt); evidence/land_check_rest.txt
  and POST_SIM.txt were produced with the line set aside (REL=nf290) and PASS.
- HAND_TABLE_CHANGES is empty. T3_PULL is empty (nothing resolved).

| row | self | what |
|---|---|---|
| 0x0093D720 | `?OnReadyToAttack@CAIStateGroup_MeleeCombatNearbyBase@@UAEXXZ` -> `...@@MAEXXZ` | `protected:` in the row-local model, `// Leaf:` line added; bytes unchanged |
| 0x00902392, 0x00902DB9, 0x0090236E | unchanged (the three Allocs) | one `#define` line: the vftable slot 15 reference becomes MAEXXZ (llvm-nm: 1 MAEXXZ, 0 UAEXXZ; the only symbol change) |
| 0x008FF9A0 | unchanged (GetStateGroupType) | the same `#define`, so no landed source declares the slot public; its object is symbol-identical to HEAD |

## Name
Ego_r `release\ai_state_group_melee_combat_nearby_base.obj` S_GPROC32 0x009618B0 (135 bytes) and FableWin 0x02B8F700, both
`?OnReadyToAttack@CAIStateGroup_MeleeCombatNearbyBase@@MAEXXZ` (read in ghidra_out 2026-12-09). Two PDBs. Slot 15 of the retail vftable 0x0128B99C
(vtgate2 on 0x0090236E's object: 16 slots OK).

## Header (add-only)
engine/CAIStateGroup_MeleeCombatNearbyBase.h: opt-in `FABLE_RETAIL_CAISTATEGROUP_MELEECOMBATNEARBYBASE_R1_ONREADYTOATTACK_PROTECTED` inside the existing
`..._R1_DECLS` branch; with it the slot is declared protected, without it the old public declaration is kept verbatim.
ppid (logs/ppid.txt): 19 landed includers same, 0 DIFF; control: the four rows that define the macro DIFF, 0x0093D720 (no include) same.
After this run no landed source uses the default (public) arm of the branch: it could be folded later (DEBT).

## Tables
- SELF_SYMBOLS: 1 line (0x0093D720).
- TABLE_CHANGES: 1 add, `?OnReadyToAttack@CAIStateGroup_MeleeCombatNearbyBase@@MAEXXZ 0093d720` witness 0090236e (the derive's slot line). No reloc_bindings
  line carried the old UAEXXZ spelling (grep), so nothing is deleted.
- Not taken: the derive's other slot proposals for these Alloc rows (evidence/witness/derive/SLOT_TABLE_CHANGES_1.tsv: `??_E` aliases and self lines of
  other addresses); they are not about this run's change and exist at HEAD too.

## Gates
- Non-strict: all 5 rows RELOCATION_MATCH / MATCH + PASS at head, new and after. Strict: the four header rows pass at head, new and after; 0x0093D720 is
  HEADER_POLICY at head, new and after (row-local model, unchanged; a port onto the `_MOVE` branch of the header is not part of this run).
- relsym: HEAD 3 problems -> after 0. pk: unchanged counts per object, 0 NEQ. postsim 0 holds. purity genuine. passchk 0 bad. ppcheck 5 same.
- vtgate2 / vtmi: 0x0093D720 and 0x008FF9A0 OK. The three Allocs read GATE2 BAD at HEAD and new with identical output: one inherited line,
  `??_7CAIStateGroup_MeleeCombatNearbyBase@@6B@ retail vftable ambiguous 0128b954,01449880` (RN67-2; evidence/VTGATE2_full.txt). All slot lines are OK.
- Witness: 9 table lines, 9 reproduced. land_check pre stops at the claim stage as designed.

## Tracker (main, fresh before): exactly EXPECTED_MOVES.tsv
0093d720 rtti_identified -> agree_pdb.
