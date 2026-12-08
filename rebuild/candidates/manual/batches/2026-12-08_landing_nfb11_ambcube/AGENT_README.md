# ambcube (NFB11) -- acctB_b12b11 line 3: 0x00C461E0's caller binding

Row: 0x00C36430 (A's landed caller). 0x00C461E0 itself is B's reserved row (UNMATCHED_ROWS): not touched; B's draft is not edited.

Name search for 0x00C461E0 (and any CAmbientCube member): Ego_r / FableWin types + names, Ego_d carved names, FSE manifest,
ghidra_out (engine_api / signatures / autoname labels: only the stale `CMatrix::InterpolateViewport`), $S/thirdparty, $S/sdk: none found.
EgoCore and the FSE source tree are Windows paths that this lane cannot reach. So B's descriptive `?InterpolateLevel@CAmbientCube@@QAEXABVC3DVector@@M@Z`
(engine/CAmbientCube.h) is bound, with a DESCRIPTIVE_NAMES line.

Retail 0x00C36430: `mov ecx,[esp+0xc]; push eax(thing+0xC8); push ecx; mov ecx,edi(&cube); call 0x00C461E0`. The first argument is the
function's own stack argument, which the callee reads as a C3DVector& (B's draft). The second is a float, so the self's parameter is
`const C3DVector&`.

| | before | after |
|---|---|---|
| self | ?InitParticleMorphs@CActionSummonerLightningAttackTarget@@QAEXJ@Z | ?InitParticleMorphs@CActionSummonerLightningAttackTarget@@QAEXABVC3DVector@@@Z |
| leaf_given | `// Leaf: InitParticleMorphs` (self_symbols col 4 `InitParticleMorphs`) | `// Leaf: ?InitParticleMorphs@CActionSummonerLightningAttackTarget@@QAEXABVC3DVector@@@Z` |

The CAmbientCube member uses engine/CAmbientCube.h. The local CThing stand-in is renamed CMorphSource (descriptive layout model). Its +0 is a
pointer that the code follows to +4 and then +0x70, so it is not the polymorphic engine CThing. HEAD strict failed with HEADER_POLICY on
CThing / CAmbientCube; new strict passes. The class name is kept (FLAGS F-NFB11-3, RULINGS R-NFB11-1).

## Header opt-in (HEADERS/engine/CAmbientCube.h, add-only; hdrcheck2 default=same)
FABLE_RETAIL_AMBIENT_CUBE_UPDATELEVEL declares `void UpdateLevel(float dt); // 0x00C45980`, the existing binding spelling
?UpdateLevel@CAmbientCube@@QAEXM@Z. It goes inside B's FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29 block.

## Table lines (TABLE_CHANGES.tsv, witness 00c36430)
- delete `?Init@CParticleMorphs@@QAEXJPAX@Z 00c461e0` (reloc_bindings line 5337)
- delete `?Init@CAmbientCube@@QAEXJPAX@Z 00c461e0` (line 21407)
- add `?InterpolateLevel@CAmbientCube@@QAEXABVC3DVector@@M@Z 00c461e0`
- kept: `?UpdateLevel@CAmbientCube@@QAEXM@Z 00c45980` and `?OnActivate@CActionSummonerLightningAttackTarget@@QAEXXZ 00c36340`. The latter is a
  second name beside 0x00C36340's self `?OnActivate@CActivator_00c36340@@QAEXXZ` (FLAGS F-NFB11-4; not this run's).

## Gates
- RELOCATION_MATCH PASS, strict and non-strict, in runwork and in the after-landing sandbox. The only warning is RELOC_NAME: the 0x00C461E0
  manifest label is the stale `CMatrix::InterpolateViewport`. B's row owns that label, so it is not relabelled here.
- relsym: 1 line, the InterpolateLevel add. pk_all: no COMDAT copies. ppcheck same; vtgate2 / vtmi OK; purity genuine/genuine; test PASS.
- land_check: pre stops only at the NFB11 claim; lcrest PASS. Tracker: 00c461e0 split_unknown -> agree_descriptive.
