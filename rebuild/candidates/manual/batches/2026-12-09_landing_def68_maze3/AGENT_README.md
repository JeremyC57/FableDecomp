# run maze3 (agent DEF68, 2026-12-09): the three Maze constructors 0x0090082B / 0x0090088F / 0x009007C7 bind their base constructor by its own name

READ FIRST: postsim shows 9 NF532-4 holds (3 per row): the thin-row objects gain the pick-any copies `??0?$CIntelligentPointer@VCThing@@@@QAE@XZ`
(EQ_AMBIG at 0x004B6830 / 0x006C4CE0) and `??_G?$CIntelligentPointer@VCThing@@@@UAEPAXI@Z` (NEQ at 0x004A9710, 28 v 30 bytes). They are the copies the
LANDED Alloc objects already carry: evidence/SYMEQ.txt shows one hash per symbol across the three new objects and the three landed Alloc objects
(identity waiver, RN66-1 form; no new ruling asked). HAND_TABLE_CHANGES is empty.

PRIORITY beh60 line: the rows modelled their base as a row-local `CAIStateGroupBehaviourBase` and bound the call to 0x00900720 as
`??0CAIStateGroupBehaviourBase@@QAE@XZ`, which is the landed name of another function (0x009009A7; HEAD grade WARN RELOC_CONFLICT). The base is
CAIStateGroup_MazeBase (ghidra_out/rtti_bases.tsv, all three classes; constructor 0x00900720, landed self `??0CAIStateGroup_MazeBase@@QAE@XZ`).

| row | self (unchanged) | thin row on |
|---|---|---|
| 0x0090082B | `??0CAIStateGroup_MazeTutorialBattleTeleport@@QAE@XZ` | Alloc 0x00902777 |
| 0x0090088F | `??0CAIStateGroup_MazeTutorialBattleUseShield@@QAE@XZ` | Alloc 0x009027BF |
| 0x009007C7 | `??0CAIStateGroup_MazeShieldedChase@@QAE@XZ` | Alloc 0x0090272F |

Form: the constructors are compiler-generated (the class headers declare none; BEH59's header note: both PDBs compiler-generated), so each row now only
includes the landed Alloc unit of its class, whose object emits the constructor COMDAT (the BEH66 uJB thin-row form). No header change, no test change.

## Tables
None. TABLE_CHANGES, SELF_SYMBOLS (selves unchanged), relabel, T3_PULL: empty. No reloc_bindings line had these rows as witness of the wrong base
spelling (grep: the only `??0CAIStateGroupBehaviourBase@@QAE@XZ` line is 0x009009A7, witness 00902825, and is correct), and
`??0CAIStateGroup_MazeBase@@QAE@XZ 00900720` is already bound (witness 0090270b). The three `??_7` lines these rows witness are reproduced.
Not taken: the derive's four `??_E` alias slot proposals (evidence/witness/derive/SLOT_TABLE_CHANGES_1.tsv).

## Gates
- Non-strict: RELOCATION_MATCH PASS at head, new and after. Strict: HEAD HEADER_POLICY on all three -> new and after RELOCATION_MATCH PASS.
  The HEAD warnings (2 SHARED_HEADER_AVAILABLE, RELOC_CONFLICT, RELOC_NAME per row) are gone.
- relsym: HEAD 3 problems -> after 0. vtgate2 / vtmi: HEAD BAD -> new OK on all three.
- pk (main tables + run): 3 EQ + 2 EQ_AMBIG + 5 or 6 NOADDR per object, 0 NEQ in the plain pass; postsim (--merge-anon --fold-eg) gives the 9 holds above.
- purity genuine; passchk 0 bad; ppcheck 3 same; witness 3 of 3, 0 rows with a missing pair; land_check rest PASS; pre stops at the claim stage as designed.
- Tests: unchanged and PASS; they model the old stand-in classes, so they are not coverage of the thin rows.
- Each thin object carries a strong copy of its Alloc (pk EQ at the Alloc address), the uJB precedent.

## Tracker (main, fresh before): 0 moves (EXPECTED_MOVES.tsv is header only).
