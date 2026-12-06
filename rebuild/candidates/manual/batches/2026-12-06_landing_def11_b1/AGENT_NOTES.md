# Agent DEF11 (2026-12-06): the def lane after DEF10 (worktree $S/w23/wt_DEF11, HEAD d8bf7d44df)

## Status (kept current)
| folder | rows | state |
|---|---|---|
| runs/pdcbE | 0x0062FE60 / 0x006303C0 CUIDef ctors (FABLE_RETAIL_CPARENTDEFCLASSBASE), 0x00434540 CEngineVideoOptionsDef::Alloc + 0x00F29FA0 CRegionScriptDef::Alloc (ports) | READY: RM PASS strict x4, HEAD tests, pk 0 new NEQ, relsym 0, vtgate 0 unbound, one add-only opt-in (=same; 67 + 6 includers identical), tracker no move; land_check pre passes all but the claim stage |
| runs/csj | 0x0085C190 CCombatAction_ControlledStrafeJump ctor port (C3DVector members, PDB reference-form self) + 0x0085C310 its ??_G (Option S thin row) | READY: RM PASS strict x2, pk 0 NEQ, relsym 0, vtgate 81 slots 0 unbound, one add-only opt-in on the granted header (=same, includers identical), tracker 2 moves to agree_pdb (EXPECTED_MOVES.tsv); land_check pre passes all but the claim stage; relabel.tsv |
| batches/b1 | 0x0062D3D0 CWorld::EAControlledCreatureRoll (new row) | RELOCATION_MATCH PASS strict (sandbox with csj), pk 0 NEQ, vtgate 0; TABLE_ADDS.tsv binds the descriptive global 0x013B86E6 (DESCRIPTIVE_NAMES.tsv); lands AFTER csj |
| runs/pdcbG | 0x004303F0 ??_GCParentDefClassBase (DEF10's thin row, unchanged) | HELD: NF532-4 residual 0x006772D0 (RULINGS_NEEDED 1, HEADER_REQUESTS) |

**Held (HELD.tsv):** pdcbG (0x006772D0 residual), 0x006772D0, 0x0062BB70 / 0x0062B8E0 (0x005CC091 nf423), 0x0062AE50, 0x0062AA70 / 0x0062AB00
(RULINGS 4), not run: 0x0062CBB0, 0x00404C70, 0x0062A180, 0x013B8A98 / 0x013B8AAC, the R1 follow-up, the PRIORITY def12 family line.

**Landing order:** pdcbE (HEADERS/ first) and csj (HEADERS/, relabel.tsv, then rows) are independent of each other; any order. batches/b1 after csj (its callee's name and header come from csj). pdcbG after pdcbE and a 0x006772D0 port.

Per-run checks: strict RM PASS, HEAD tests, pk vs HEAD, relsym, vtgate (every ??_7), hdrcheck2 =same, includer preprocess compare, ppcheck,
tracker sandbox v EXPECTED_MOVES.tsv, land_check pre from the repo root (stops only at the claim stage; gen/lcrest.py ran the rest: PASS).
I ran no git command and wrote only under $A.

## Notes / recipes
- gen/ = DEF10's set retargeted to DEF11. New: gen/scan1.sh <src> <tag> <sym...> (compile one landed source with its // Flags line, symeq hash per
  symbol, delete the obj; NOGATE=1 skips the clang gate for the 9 sources clang false-fails), run over a list with `xargs -P 3` (~2 s per source).
- NF532-4 scans: scope by the class NAME, not by the define that emits the vftable. DEF10's 74-row scope (CTORS define or ctor definition) missed
  three emitters: row-local hierarchies (inline / user-declared ~CParentDefClassBase) emit their own ??_G copy without any shared-header define.
- PDB ctor / dtor flags for classes outside the pool: gen/pdbcls.py on $S/w23/agentBEH/pdbq/{Ego_r,FableWin}_types.txt.
- 0x0062D3D0 recipe (2 compiles): the angle must be a named float local (`float relative_angle = ...; RotateXY(relative_angle)`: retail spills
  it, `fstp [esp+0Ch] ; mov eax,[esp+0Ch] ; push eax`); the targeting TC is read through the const PeekTC (retail calls the const
  LowerBound 0x004365B0; GetTC gives the non-const 0x0040F020 and a RELOC_CONFLICT); CThing.h FABLE_RETAIL_CTHING_GETTC_EXPANDED.
- A new row whose callee is renamed by another run: grade it with FABLE_ROOT = gen/mksbx.py sandbox holding that run's rows / header.
