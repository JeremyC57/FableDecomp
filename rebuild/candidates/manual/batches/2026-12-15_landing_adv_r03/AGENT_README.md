# Advisor work kit r03: 0x008099B0 respelt onto STLport std::transform (2026-12-15)

RULINGS Q2 (A2.3): 0x008099B0 carried the bare `std::_Transform` leaf over a row-local copy of the loop. It is respelt onto the
STLport 4.6.2 public algorithm `std::transform`, using the shared `stlport/fable_algorithm.h` body (`FABLE_RETAIL_STLP_TRANSFORM_PASS30`).
This matches 0x007896AF and 0x0080EC50. Staged and gated, nothing landed. Gated on origin/FullDecomp e3135cc6ab by `land_check.sh`
(`logs/land_check.log`). Last line of a passing run: `ADV_R03_GATES_PASS`.

## The row (in place, file name kept)
- New leaf: `??$transform@PAPAVCThing@@V?$back_insert_iterator@V?$vector@V?$CIntelligentPointer@VCThing@@@@...VCToIntelligentPointer@?A0x...@@@std@@YI...`
  (fastcall `YI`, returns the back inserter).
- The functor is `class CToIntelligentPointer` in an anonymous namespace (`V`, as both PDBs give it; HEAD had `struct`, `U`).
- Identity: Ego_r.pdb 0x007CC760 `std::_Transform<...>` and FableWin.pdb 0x024DAB30 `std::_Transform1<...>` are the Dinkumware helper
  names in the PDBs. Retail links STLport, whose public algorithm is `std::transform`. The PDB names identify the instance; they are not
  the spelling.
- `SELF_SYMBOLS.tsv` adds the address (HEAD had no self line); `ORACLE_EDITS.tsv` renames the oracle `std::_Transform` -> `std::transform`;
  manifest relabel and a label line to match.

## pk_all note (HEAD_LEAF.tsv)
The object emits the pick-any `_M_insert_overflow` copy for 0x004AC940 (266 v retail 265 B, NEQ). HEAD's object emits the same copy:
`comdat_cmp` new v HEAD reads IDENTICAL (`logs/COMDAT_CMP_overflow_head.txt`). The first run read it as gained because pk_all was given the
new leaf for HEAD's object, which defines only the old `??$_Transform@` leaf, and then took the overflow copy for the leaf.
`HEAD_LEAF.tsv` gives pk_all HEAD's own leaf. The copy is then counted as HEAD's existing debt, not a gained NEQ. This is a fix to the kit
template (advisor kits only), not a gate exception.

## Gates (logs/land_check.log)
| Gate | Result |
|---|---|
| strict headers + strict leaf | 1 / 1 RELOCATION_MATCH, test PASS |
| pk_all | 0 gained NEQ (1 NEQ copy HEAD also has, object-identical) |
| vtgate2 | 1 object, OK |
| real VC7.1 link | 1 owner object + 9 definers, LNK2005 gained 0 |
| tracker | 1 move = EXPECTED_MOVES.tsv: 0x008099B0 agree_unverified -> agree_std |

## Landing
KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_advisor_work TAG=adv, kit r03. Independent of the other kits.
