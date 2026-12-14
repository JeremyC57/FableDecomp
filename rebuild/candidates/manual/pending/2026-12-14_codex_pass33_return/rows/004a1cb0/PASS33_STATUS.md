# 004a1cb0 CWorld::CWorld::PreparePrimitivesForEngine

The current result is **verified with 18 local owner updates**. The weather constructor and CWorld object now link in both orders. Each executable passes 512 cases and 12,430 checks. Exact member selections, bytes, operands and isolated test dependencies are recorded in [the physical verification](compatibility/WORLD_OWNER_STATUS.md). The frozen-tree table below predates these owner updates.


The packet records no_new_split as the first hold. Do the named unit in order.

| Check | Evidence |
| --- | --- |
| source bytes | 1330 |
| native extent | 1330 |
| nonrelocation differences | 0 |
| coff fields | 15 |
| stock counted fields | 13 |
| strict leaf | True |
| stock leaf extent known | True |
| leaf operand verification | POOL=2,PRIOR_RECEIPT=2,TREE=11 |
| native aligned operand verification | aligned to matched body |
| test mode | optimized subject + fixture |
| run | 004a1cb0_TEST PASS: 512 cases, 9441 checks, 0 errors |
| fixture existing names | 10 |
| fixture registry only | 7 |
| purity | PASS source scan |
| pk incompatible | 0 |
| pk reached unbound | 0 |
| extra strong | 0 |
| leaf donor | Ego_d.pdb,Ego_r.pdb,FableWin.pdb |
| primary split fields | 1 |
| all matching body split fields | 3 |
| family adjusted split fields | 0 |
| all assigned adjusted split fields | 0 |
| vtables | none emitted |
| stock errors | 0 |
| stock warnings | 0 |
| related units | 18 |
| preexisting matched copy split fields | 0 |
| full verification | HELD |

The associated source, object and run logs are in this directory. FUNCTION_CHECK.tsv and ALL_OPERAND_CHECK.tsv cover separately emitted functions. VTABLE_CHECK.tsv lists the individual virtual slots. PDB_SPELLINGS.tsv records the original spelling searches. The stock checker receipts are in ../../checks/004a1cb0/.

The proposed respellings are in respell/PASS33_FAMILY.tsv. The adjusted split count assumes all those changes together and does not certify the fixtures or the names.

The packet’s original detail follows.

Landing your text as returned (a) splits landed 0x00AEB990 (self ?PreparePrimitives@CParticleEmitterManager@NParticleEngine@@QAEXABUCEnginePrimitivePrepareInfo@2@@Z: agree_unverified -> split_fixable, your row spells that callee differently) and (b) LNK2005s against landed 0x0049D000 (??0CEnginePrimitiveWeatherMask@@..., both objects define it strong). C32X's unit REWORK:00aeb990, in order: 0x00AEB2D0 FindVisible (landed self ?FindVisible@CParticleEmitterList@NParticleEngine@@QAEXAAUCEmitterList@2@JABVCEnginePrimitivePrepareInfo@@@Z, while reloc_bindings also binds a std::list-parameter FindVisible spelling to it; C32X's 0x00AEB990 rework emitted a FindVisible copy that read NEQ 103 v 453 B there, R524-1), then 0x00AEB990's spelling, then 0x0049D000's copy, then 0x004A1CB0 (whose test must also drop /alternatename).
