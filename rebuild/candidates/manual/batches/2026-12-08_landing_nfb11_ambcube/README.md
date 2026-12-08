# Landing nfb11_ambcube (2026-12-08): 0x00C36430's binding of account B's 0x00C461E0 (acctB_b12b11 line 3)

Agent NFB11 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB11.md`, item 0), run ambcube. Main NFB11 record so far: `_nfb11_shape`.
- 0x00C36430 (A's landed caller): it now calls B's reserved 0x00C461E0 by B's descriptive `?InterpolateLevel@CAmbientCube@@QAEXABVC3DVector@@M@Z`
  (engine/CAmbientCube.h). No original name was found in any source this lane can reach (both PDBs, Ego_d carved names, FSE manifest, ghidra_out,
  SDK trees), so the descriptive_names line is added with B's basis (DESCRIPTIVE_ADDS.tsv). B's row and draft are not touched.
- Self: parameter `long` -> `const C3DVector&` (retail passes the function's own stack argument, which the callee reads as a C3DVector&):
  `?InitParticleMorphs@CActionSummonerLightningAttackTarget@@QAEXABVC3DVector@@@Z`. Strict grade goes HEADER_POLICY -> RELOCATION_MATCH.
- **Ruling R-NFB11-1 (coordinator):** the self's class does not fit the row's layout (owner pointer at +0, CAmbientCube at +0x4C), but no source
  names the real owner. The class stays until evidence names it; a made-up class would replace one unproven name with another.
- Header: engine/CAmbientCube.h FABLE_RETAIL_AMBIENT_CUBE_UPDATELEVEL (declares the bound `UpdateLevel(float)` 0x00C45980), nested add-only inside B's
  FABLE_RETAIL_AMBIENT_CUBE_INTERPOLATE_PASS29 block; no landed includer before this row (logs/ppid.txt), agent hdrcheck2 default=same.
- reloc_bindings: 2 deletes (the stale `(long, void*)` spellings `?Init@CParticleMorphs@@...` and `?Init@CAmbientCube@@...` at 0x00C461E0), 1 add.
- Tracker: exactly the 1 expected move (0x00C461E0 split_unknown -> agree_descriptive). pk, witness PASS. One RELOC_NAME warning remains: B's
  0x00C461E0 manifest label is the stale `CMatrix::InterpolateViewport` (B's row owns that label).
