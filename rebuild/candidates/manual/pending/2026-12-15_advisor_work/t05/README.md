# Advisor kit t05: 0x00AEB2D0 CParticleEmitterList::FindVisible calls ClearAllParticles / ClearAllDecals by their right names (respell)

Staged and gated; nothing landed. In-place respell of one landed row and its test (OWNERS.tsv); no new row, no table change.

## Finding (RULINGS A3.3, swapped pair 2)
The census found 0x00AEB2D0 binding `?ClearAllDecals@CParticleEmitter@NParticleEngine@@QAEXPAVCIEngine@@@Z` at 0x00AED140 and
`?ClearAllParticles@...` at 0x00AED1E0, the reverse of the table (witness 0x006E0FC0) and the landed rows. Two sources:
- **PDB order:** Ego_r.pdb and FableWin.pdb both order CParticleEmitter's ClearAllPrimitives, ClearAllParticles, ..., ClearAllDecals
  (Ego_r 0x00AB2680 / 0x00AB2700 / 0x00AB2790); retail has 0x00AED140 before 0x00AED1E0.
- **Bodies / callees:** 0x00AED140 calls CParticleSystem::ClearAllParticles 0x00AF58A0 (the +0x1C list) per system and sets emitter flag
  0x08; 0x00AED1E0 calls ClearAllDecals 0x00AF58D0 (+0x20) and sets 0x10. Both PDBs order that CParticleSystem pair Particles, Decals too.

## Change
Each clear pair now reads `ClearAllParticles(engine); ClearAllDecals(engine);` (the first call is 0x00AED140 in retail, as before); the two
declarations' address comments and the header comment are corrected; the test's model calls them in the same order. Bytes unchanged; the
two call relocations of each pair swap names (`RENAME.tsv`).

## Gates
As t04 (`land_check.sh`, last line `T05_GATES_PASS`); the owner is in `HDR_AS_HEAD.txt` (local models as at HEAD), and its `// Leaf:` line now carries the full mangled self (`?FindVisible@CParticleEmitterList@NParticleEngine@@QAEXAAUCEmitterList@2@JABVCEnginePrimitivePrepareInfo@@@Z`); HEAD's bare `FindVisible` fails strict leaf. Measured before staging: objeq_rename HEAD v new PASS under the swap map.
Results: `logs/land_check.log`. Landing: independent of t01 / t02; same lander call as t04 with `t05`.
