# Advisor kit t08: 0x008D0BA0 CGameScriptThing::IsAwareOfHero calls 0x00744830 by its PDB name, IsPlayerLineOfSight (respell)

Audit line: `../t03/TWO_NAMES_ONE_ADDRESS.tsv` (?IsPlayerExtendedLineOfSight at 0x00744830, WITNESS_WRONG). Two sources:
- **PDB order:** Ego_r and FableWin both order IsPlayerLineOfSight before IsPlayerExtendedLineOfSight (Ego_r 0x007572F0 / 0x00757330).
- **Landed selves:** retail's graded rows are 0x00744830 IsPlayerLineOfSight and 0x00744870 IsPlayerExtendedLineOfSight, in that
  order. The table line of witness 0x00939ED0 agrees.

Change: the declaration, the call and the header comment. The test's model is respelt the same way. Bytes unchanged; one call
relocation changes name (`RENAME.tsv`).

## Gates (`land_check.sh`, last line `T08_GATES_PASS`; results `logs/land_check.log`)
As t04: regrade of the owner with its test (strict leaf; `HDR_AS_HEAD.txt` lists the owner, whose other local models are the landed
row's), byte purity, pk_all (no NEQ gained over HEAD), owner link, **7c rename equality** (`objeq_rename.py`: the recompiled
owner equals its HEAD object under `RENAME.tsv`, symbol table, section bytes and relocations), tracker moves == `EXPECTED_MOVES.tsv`
(none), booking. Passed at aab8f80fa0.

## Landing
**After t02** (this kit changes a row source, and t02's base check stops on any source change since its BASE). No table line; no
tracker move. Lander: `land_followon.sh` with `t08_DIR=rebuild/candidates/manual/pending/2026-12-15_advisor_work TAG=adv t08`
(about 30 s).
