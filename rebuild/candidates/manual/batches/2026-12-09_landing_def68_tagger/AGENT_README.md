# run tagger (agent DEF68, 2026-12-09): 0x008138E0 CTCCreatureGroupTag::GetTagger takes its PDB self; its two other binders follow (queue line 566, PRIORITY beh61)

HAND_TABLE_CHANGES is empty. No header, test, relabel, T3 or descriptive change.

| row | self | what |
|---|---|---|
| 0x008138E0 | `?GetTagger@CTCCreatureGroupTag@@QAEPAVCThing@@XZ` -> `?GetTagger@CTCCreatureGroupTag@@QBEPBVCThingAICreature@@XZ` | const member returning `const CThingAICreature*` in the row-local model |
| 0x00934100 | unchanged (`?IsStillValid@CAIStateGroup_MinionKidGroupTag@@UBE_NXZ`) | callee declared as the PDB GetTagger (was the made-up `int CheckValid()`) |
| 0x00934120 | unchanged (`?OnActivate@CAIStateGroup_MinionKidGroupTag@@UAEXXZ`) | callee declared as the PDB GetTagger (was `CThing* GetTagger()`) |

Name: Ego_r `release\tc_creature_group_tag.obj` S_GPROC32 0x00811510 (64 bytes) and FableWin 0x026C3B70, both
`?GetTagger@CTCCreatureGroupTag@@QBEPBVCThingAICreature@@XZ` (read in ghidra_out 2026-12-09). Two PDBs. The landed 0x00934870 already binds it.

Source notes for 0x008138E0: the member map's `find` keeps its landed non-const binder spelling (`?find@CGroupMemberMap@@QAEPAUSGroupMemberNode@@AB_K@Z`,
0x00812790) through a `const_cast` on the member; the local inline `end()` became const; the return is a C cast from the `CThing*` the intelligent pointer
holds. These keep the run self-only; a port of the row onto engine/CTCCreatureGroupTag.h / the STLport map is not part of it (DEBT).

## Tables
- SELF_SYMBOLS: 1 line (0x008138E0; main's self_symbols has no line for the address at HEAD, so it is an insert).
- TABLE_CHANGES: 2 deletes (`?CheckValid@CTCCreatureGroupTag@@QAEHXZ` witness 00934100; `?GetTagger@CTCCreatureGroupTag@@QAEPAVCThing@@XZ` witness 00934120).
  No add: the PDB pair is already bound (witness 00934870).

## Gates
- Non-strict: all three RELOCATION_MATCH PASS at head, new and after. Strict: HEADER_POLICY on all three at head, new and after (row-local models,
  unchanged; the head and new strict lines are identical, diff empty).
- relsym 0 problems; pk: 0 NEQ (0x008138E0 gains one NOADDR inline, `?end@CGroupMemberMap@@QBE...`); postsim 0 holds; purity genuine; passchk 0 bad;
  ppcheck 3 same; vtgate2 / vtmi OK; witness 0 rows with a missing pair; land_check rest PASS; pre stops at the claim stage as designed.

## Tracker (main, fresh before): exactly EXPECTED_MOVES.tsv
008138e0 split_fixable -> agree_pdb.
