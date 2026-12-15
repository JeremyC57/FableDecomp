# Advisor kit t10: 0x00942A00 CAIStateGroup_WorkAtSchool::IsRunnable calls PeekPSimDefinition in its PDB spelling, CDefPointer<const CSimBuildingDef> (respell)

Audit line: `../t03/TWO_NAMES_ONE_ADDRESS.tsv` (PeekPSimDefinition non-const instance at 0x0082D2D0, WITNESS_WRONG). Two sources:
- **PDBs:** Ego_r and FableWin spell only `?PeekPSimDefinition@CThingBuilding@@QBE?AV?$CDefPointer@$$CBVCSimBuildingDef@@@@XZ`.
- **Table:** the line of witness 0x005003E0 binds that spelling at 0x0082D2D0.

Change:
- the declaration and the local now use `CDefPointer<const CSimBuildingDef>`;
- the local CSimBuildingDef model releases a const def: `ReleaseTemporary() const` and `Destroy() const` (a vtable slot, no symbol reference), with `Ref` made `mutable`.

Bytes unchanged. Four names change: the call relocation, plus three COMDAT helper names of the local model
(`??1` / `??C` of the CDefPointer instance, and ReleaseTemporary's `this` qualifier). All four are in `RENAME.tsv`, applied as one
simultaneous map. pk_all gains no NEQ copy.

## Gates (`land_check.sh`, last line `T10_GATES_PASS`; results `logs/land_check.log`)
As t04: regrade of the owner with its test (strict leaf; `HDR_AS_HEAD.txt` lists the owner, whose other local models are the landed
row's), byte purity, pk_all (no NEQ gained over HEAD), owner link, **7c rename equality** (`objeq_rename.py`: the recompiled
owner equals its HEAD object under `RENAME.tsv`, symbol table, section bytes and relocations), tracker moves == `EXPECTED_MOVES.tsv`
(none), booking. Passed at aab8f80fa0.

## Landing
**After t02** (this kit changes a row source, and t02's base check stops on any source change since its BASE). No table line; no
tracker move. Lander: `land_followon.sh` with `t10_DIR=rebuild/candidates/manual/pending/2026-12-15_advisor_work TAG=adv t10`
(about 30 s).
