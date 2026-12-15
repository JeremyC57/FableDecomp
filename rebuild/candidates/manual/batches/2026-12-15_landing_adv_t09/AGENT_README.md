# Advisor kit t09: 0x00602E30 CTCInventoryMap::OnCreate calls 0x004FB470 by its PDB name, CWorldMap::GetRegionCount (respell)

Audit line: `../t03/TWO_NAMES_ONE_ADDRESS.tsv` (?GetNoMaps@CWorldMap at 0x004FB470, WITNESS_WRONG). Two sources:
- **Retail body:** 0x004FB470 computes (end - begin) / 0x58 over +0x2C / +0x30 (imul 0x2E8BA2E9, sar 4). 0x58 = sizeof(CRegion), the
  stride GetRegion 0x004FC180 indexes with.
- **PDB / header:** `engine/CWorldMap.h` already declares GetRegionCount (Ego_r + FableWin) out of line at 0x004FB470, with GetNoMaps
  inline (Maps.size()). The table line of witness 0x0060C900 agrees. The row's own use (result minus one = the last region index)
  fits too.

Change: the declaration, the call and the header comment. The test is a hand model with its own stub (GetNoRegions) and is left
unchanged. Bytes unchanged; one call relocation changes name (`RENAME.tsv`).

## Gates (`land_check.sh`, last line `T09_GATES_PASS`; results `logs/land_check.log`)
As t04: regrade of the owner with its test (strict leaf; `HDR_AS_HEAD.txt` lists the owner, whose other local models are the landed
row's), byte purity, pk_all (no NEQ gained over HEAD), owner link, **7c rename equality** (`objeq_rename.py`: the recompiled
owner equals its HEAD object under `RENAME.tsv`, symbol table, section bytes and relocations), tracker moves == `EXPECTED_MOVES.tsv`
(none), booking. Passed at aab8f80fa0.

## Landing
**After t02** (this kit changes a row source, and t02's base check stops on any source change since its BASE). No table line; no
tracker move. Lander: `land_followon.sh` with `t09_DIR=rebuild/candidates/manual/pending/2026-12-15_advisor_work TAG=adv t09`
(about 30 s).
