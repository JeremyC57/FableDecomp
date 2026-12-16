# Plan 3 kit S2_PAX: the stale `PAX` spelling of the CEnginePrimitiveManagerOcclusionBase constructor leaves the binding table (table only)

Staged and gated; nothing landed. N2 round 13, census item from `2026-12-15_naming_census` at 2f36a89b52 (`TRACKER_DIFF.tsv` line for 0x00B90270).
- 0 rows, 0 sources, 0 tests, 0 headers. No catalog, label, self_symbols or descriptive change.
- `reloc_bindings.tsv`: 1 delete, `??0CEnginePrimitiveManagerOcclusionBase@@QAE@PAX@Z  00b90270  00bebc30`.
- 1 tracker move: 0x00B90270 split_fixable -> agree_pdb (EXPECTED_MOVES.tsv).
- No excl10 address, no CENSUS_LINK/TWO_HOMES_TRIAGE.tsv address, no N1 / K02 / K02b / n13 row. No other pending kit names the line.
- Gated on origin/FullDecomp f8232725df (`logs/GATED_AT.txt`), the N1_TOOLS3 gate. The run ends with `KIT_S2_PAX_GATES_PASS` (`logs/land_check.log`).

## Why the line is stale (two sources)
| evidence | reads |
|---|---|
| Ego_r.pdb + FableWin.pdb | 0x00B90270 is `CEnginePrimitiveManagerOcclusionBase::CEnginePrimitiveManagerOcclusionBase(CArray<CEngineScene*>&)`, `??0...@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z` (the self, census class `pdb:egor+fablewin`) |
| census at 2f36a89b52 (object truth) | the address is agree_pdb: self, 0x00B33B50, 0x00BABB50, 0x00BC61F0 and 0x00BEBC30 all bind the CArray spelling; no object binds `PAX` |
| S2_MBC (6940f91ec8) | moved the witness 0x00BEBC30's base call from the stand-in `void*` to the PDB `CArray<CEngineScene*>&` (its README: "0x00B90270 loses its last `PAX` object binder; its table line waits for proof") |
| step 3d (orphan census, this gate) | 548 landed candidate objects read: 0 define or reference `??0CEnginePrimitiveManagerOcclusionBase@@QAE@PAX@Z` (`logs/ORPHAN.txt`) |

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 0 staged sources |
| tables | 1 delete applied, misses 0; multi-target symbols 44 -> 44 |
| 3c (self_multi) | self_symbols at 2+ addresses: HEAD 1028, kit 1028 |
| 3d (orphan census) | 1 symbol loses its last address; 0 landed objects define or reference it, 0 not cleared |
| 3b (residual binders) | 0 after RESIDUAL_OK.tsv: the text scan hits 4 sources and 3 tests that all declare or call only the CArray overload (S2_PAX source scan: no `CEnginePrimitiveManagerOcclusionBase(void*)` remains) |
| regrade / pk_all / vtgate2 / 6b / 7b | no rows: 0 / 0; pk_all 0 NEQ, 0 NEQ_AMBIG; 0 vftable objects |
| tracker | 1 move = EXPECTED_MOVES (split_fixable -> agree_pdb); 0 addresses gain a spelling outside it |

Multi-target before/after: 0x00B90270 goes from 2 table spellings (the CArray self and the stale `PAX` line) to 1. LNK2005: no link (no rows), 0 -> 0,
apart from LNK1169 0 -> 0.

## N1_TOOLS3 lines
- Debt copies changed: 0 (no owners).
- No-home pick-any copies: 0 stopping, 0 listed, 0 booked (no NOHOME_BOOK.tsv).
- Orphan census: 1 symbol (`??0CEnginePrimitiveManagerOcclusionBase@@QAE@PAX@Z`), 548 candidate objects, 0 definers or referrers.

## T3
Fixes no T3 line and adds none. (nf311 0x00A25E70 names 0x00B90270 as a binder for its own stand-in lines; it is not changed by this kit.)

No S kit follows: no COMDAT selection or GetDef / GetSubDef copy changes.

## Landing
Independent of the other kits.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_PAX \
      "land: the stale PAX spelling of the CEnginePrimitiveManagerOcclusionBase constructor leaves the binding table, since every object binds the PDB CArray overload (PLAN3 kit S2_PAX)" \
      "PLAN3 N2 S2_PAX: 1 table delete (0x00B90270 PAX, witness 0x00BEBC30), orphan census 0 objects, 1 tracker move (split_fixable -> agree_pdb), 0 rows."
