# Plan 3 kit S2_STY: IsTooFarFromThePlayer and IsTooNearToThePlayer take their PDB selves together with their one wrong binder (two straddle lines)

Staged and gated; nothing landed. N2 round 12, PLAN3 straddle lines (`S_straddle.tsv` B6a, kits S2_13 / S2_14; KIT_LINES.tsv), S2_STX's shape.
Built with `naming_batch/respell_batch.py` (prep, scripted edits, build with HAND.tsv) and gated by the shared kit gate (stub `land_check.sh`).
- 3 landed rows change, all at or above 0x00840000: the selves 0x0092ECD0 / 0x0092ED40 and their binder IsRunnable 0x00930A70. No test changes.
- `reloc_bindings.tsv`: 4 deletes and 2 adds. The deletes are the binder spellings `QAE_NPAVCThing@@` at 0x0092ECD0 and 0x0092ED40, and the old
  function-static and guard spellings at 0x013BB6B8 and 0x013BB6BC. The adds are the respelt static and guard (S2_STY-2).
- `descriptive_names.tsv`: 2 replaces (0x013BB6B8, 0x013BB6BC; basis kept, `was:` the old spelling).
- 2 tracker moves (split_fixable -> agree_pdb).
- No header, catalog or label change. No excl10 address, no CENSUS_LINK/TWO_HOMES_TRIAGE.tsv address, and no N1 / K02 / K02b / n13 row is touched.
  No other pending kit's FILES.tsv names these rows.
- Gated on origin/FullDecomp f9dc91a594 (`logs/GATED_AT.txt`). The run ends with `KIT_S2_STY_GATES_PASS` (`logs/land_check.log`).

## The change (Ego_r.pdb + FableWin.pdb; 0x00930480 Update already binds both PDB spellings)
| address | rows | was | now |
|---|---|---|---|
| 0x0092ECD0 CAIStateGroup_MinionReactToPlayerInteraction::IsTooFarFromThePlayer | self 0x0092ECD0, binder 0x00930A70 | self `QAE_NPBVCThing@@@Z`, binder `QAE_NPAVCThing@@@Z` | `ABE_NABVCThingPlayerCreature@@@Z` (private const; forward-declared reference) |
| 0x0092ED40 ...::IsTooNearToThePlayer | self 0x0092ED40, binder 0x00930A70 | the same pair | `ABE_NABVCThingPlayerCreature@@@Z` |
| 0x013BB6B8 / 0x013BB6BC the function-static `s_tooFarDistanceSquared` and its guard `$S1` (descriptive) | 0x0092ECD0 | `...@?1??IsTooFarFromThePlayer@...@@QAE_NPBVCThing@@@Z@4MB` / `@4IA` | `...@@ABE_NABVCThingPlayerCreature@@@Z@4MB` / `@4IA` |

The selves read the player through their existing CThingPos view of `&player`. The binder passes `*static_cast<const CThingPlayerCreature*>(player)`,
using its local CThingPlayerCreature : CThing at offset 0. Bytes and relocations are unchanged under the map: OBJEQ_RENAME with 3 / 1 / 2 map lines.
Each row carries a `Name fix (PLAN3 S2_STY ...)` note. The selves' `// Leaf:` lines are their full PDB spellings.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 3 staged sources, 0 gained warnings |
| descriptive | 2 lines replaced |
| 3c (self_multi) | self_symbols at 2+ addresses: HEAD 1028, kit 1028, 0 widened or new; 2 respelt selves, 0 descriptive lines left on an old spelling |
| regrade | 3 / 3 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| rename equality | OBJEQ_RENAME PASS 3 / 3 |
| residual-binder census | 0 |
| pk_all | 0 NEQ gained; 0 NEQ_AMBIG in the pk logs |
| vtgate2 | 0 objects with a vftable |
| 6b | 0 clashes, 0 HEAD debt; no selection change; new-self check: 6 candidate objects read (2 compiled), none defines a new self |
| owner link (7b) | HEAD 0 LNK2005 / 0 LNK1169; kit 0 / 0, rc=0; 0 gained |
| tracker | 2 moves = EXPECTED_MOVES, split_fixable -> agree_pdb; 0 addresses gain a spelling outside it (0x013BB6B8 / 0x013BB6BC stay agree_descriptive) |

Multi-target before/after: 0x0092ECD0 and 0x0092ED40 each go from 3 spellings (the self, 0x00930A70's, and the PDB one from 0x00930480) to 1, and both
close. The static and guard addresses keep one spelling each. LNK2005 0 -> 0, apart from LNK1169 0 -> 0.

## N1_TOOLS3 self-check (not applied at this tip; done by hand)
- NEQ_AMBIG: 0 lines in the 9 pk logs.
- HEAD-debt or no-home copies: 6b reads 0 HEAD debt; pk_all gains none.
- Removed symbols (the 2 old selves, the 2 old binder spellings, the old static and guard):
  - Census pairs (`head_pairs.json`): no landed object outside the kit defines or binds any of them.
  - Source scan: the only other source naming either member is 0x00930480 Update (with its test), which binds the PDB spellings.
  - Tables: no reloc_bindings line keeps any of them. The descriptive_names lines hold them only in their `was:` notes.

## T3
- Fixes no T3 line. Adds 3 (T3_ADD.tsv): the coordinator's condition for S2_E2X's VT_ACCEPT (S2_STY-3). There is one line per CreateNewInstance TU
  (0x00AA9DA0, 0x00ABD0D0, 0x00AC66E0), naming each slot its vftable still reads BAD (1-8 and 10) and the cause.

No S kit follows: no COMDAT selection or GetDef / GetSubDef copy changes.

## Landing
Independent of the other pending kits.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_STY \
      "land: IsTooFarFromThePlayer and IsTooNearToThePlayer take their PDB selves together with their one wrong binder (PLAN3 kit S2_STY)" \
      "PLAN3 N2 S2_STY: objeq_rename 3 / 3, 0 LNK2005, 2 tracker moves (split_fixable -> agree_pdb), 4 table deletes + 2 adds, 2 descriptive replaces; 3 T3 adds."
