# Plan 3 kit S2_SELFIX: seventeen GetSubDef<T> homes emit their template instance pick-any, as their callers do

Staged and gated; nothing landed. The advisor ruling S2_SUBDEF-4: a caller copy identical to a NODUPLICATES home lands only if the home's
selection fix is the agent's very next kit. This is that kit, for every N2 home the sweep found.
- 17 landed rows change (all at or above 0x00840000): sources only. Selves, bytes and relocations unchanged; tests untouched.
- No shared header, table, catalog or tracker change (0 moves).
- No K02 / K02b / n13 / N1 row or address (the rebuilt exclusion list: every column of K02 / K02b plus the N1 list).
- Gated on origin/FullDecomp (`logs/GATED_AT.txt`); the run ends with `KIT_S2_SELFIX_GATES_PASS`.

## The change
Each home was an out-of-line `template <>` explicit specialization of CDefClassBase::GetSubDef<T>, which VC7.1 emits NODUPLICATES
(selection 1). Each caller that sees a body emits the same function pick-any (selection 2), so a link of the home with any such caller
gives LNK2005. The specialization is now `template <> inline` (the witness 0x008EF520's form), and r16's address-taking helper
(anonymous namespace, `Fidelity: scaffolding, not retail`, never called) makes the object emit it, now pick-any. The body is unchanged
token for token.

Homes: 0087c490 008c33e0 008c3510 008c5a50 008c78f0 008c79b0 008cbff0 008cd0d0 008e3240 008e3300 008e7790 008ecda0 008f00f0 008f01b0 00956590 0095c5c0 00978190 

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 0 gained warnings (HEAD's local def models kept: HDR_AS_HEAD.txt) |
| regrade | 17 / 17 RELOCATION_MATCH with test PASS (strict leaf) |
| leaf equality | LEAFEQ 17 / 17 (182 bytes, 4 relocations each: bytes and relocations as HEAD) |
| pk_all | 0 NEQ gained |
| 6b | 0 clashes |
| owner link (7b, the 17 homes + the 47 census binders of their selves) | LNK2005 lines 47 -> 6, 0 gained. 14 GetSubDef symbols leave the set, including MazeBattle and TavernGameCoinBase (the S2_SUBDEF debt). Left: JackDragon and TrollBattle (strong caller copies, S2_SELFIX-4) and HEAD's unrelated IsStillRunnable pair |
| tracker | 0 moves |

`logs/CALLER_COPIES.tsv`: comdat_cmp of each home's new copy against each binder's: 34 IDENTICAL, 3 no copy, 10 DIFFERENT (S2_SELFIX-4 / -5,
all HEAD debt). `logs/HOME_SELECTION_SWEEP.tsv`: the whole sweep. `logs/N1_RANGE_NODUP_HOMES.tsv`: the 120 N1-range NODUPLICATES homes, not edited.

## Landing
Lands right after S2_SUBDEF (already landed at 3d3ab88ad4); independent of the other pending kits.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_SELFIX \
      "fix: seventeen GetSubDef<T> homes emit their template instance pick-any as their callers do, clearing fourteen LNK2005 symbols (PLAN3 kit S2_SELFIX)" \
      "PLAN3 N2 S2_SELFIX: 17 homes NODUPLICATES -> pick-any (LEAFEQ 17 / 17), owner link LNK2005 47 -> 6 lines, 0 moves."
