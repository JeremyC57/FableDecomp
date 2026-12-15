# Pass 33 kit g62: 0x0078971D and 0x007898CC respelt to their PDB names (rename kit, ahead of the 0x0078891D row kit g63) (2026-12-14)

Staged and gated; nothing landed. Base: origin/FullDecomp 4dec98d7ca. Gated by `land_check.sh` on a clean worktree (log `logs/land_check.log`).
In-place rename kit: two landed rows change (OWNERS.tsv). The two units come from the Codex package
`2026-12-14_codex_pass33_return/rows/0078891d/respell/{0078971d,007898cc}`, read as data. No script from the package was run.

## Why
Held Codex row 0x0078891D CTCMeleeTrap::PerformPossibleTrapDamage calls both functions under their PDB spellings, and the landed
selves are stand-ins. Retail calls each one only from inside 0x0078891D (0x00788A40 and 0x00788AE3; rel32 scan of .text, no absolute reference).
- 0x0078971D: was `?GetAllThingsInRoughArea@CThingSearchTools_Calls@@QBEXABVC2DBoxI@@ABUFilters@@AAUThingVector@@@Z` (no PDB record).
  Now the member template `??$GetAllThingsInRoughArea@VCThingGameObject@@...CFilter_Bind4<..., ?A0xedf0dd2a ...>@CThingSearchTools@@QBEX...@Z`,
  spelt exactly as Ego_r and FableWin record it (retail's anonymous-namespace tag, also 0x007892EA's self).
- 0x007898CC: was `?OnReadFinished@@YIXPAUAutoTinyActiveFile@@@Z` (an AutoTiny stand-in that other addresses also use).
  Now `??1?$vector@V?$vector@U?$pair@VC3DVector@@V1@@std@@...@std@@QAE@XZ`, the trail point-pair vector's destructor (FableWin; one PDB set).

## What this kit does
- Replaces the two landed sources and tests with the Codex units. Bytes still match retail.
  - 0x0078971D also defines `FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY`. Without it, the object emits a copy of
    `vector<CThingGameObject*>::_M_insert_overflow` (0x00788FFC, a landed row) that pk_all counts as a gained NEQ (137 v 137 bytes).
  - Its test supplies the STLport growth body, so `push_back` links.
  - Its source `// Leaf:` carries the PDB spelling.
- Catalog:
  - 0x0078971D CompilerFlags `/O1 /Oy-` -> `/Gr /Os`: the tc_trap.obj size build, as its source `// Flags:` line and the held row.
    It grades RELOCATION_MATCH with either.
  - 0x007898CC gains CompilerFlags `/Gr /Os`, and its PassPattern becomes `007898cc_TEST PASS`.
- Manifest, catalog Module, oracle name and labels (MANIFEST_RELABEL / LABELS):
  - 0x0078971D gets module `CThingSearchTools`, as sibling 0x0078954D. The `_anon_EDF0DD2A::` in its name becomes
    `` `anonymous namespace'``. The `_EDF0DD2A` read as an address stand-in, so the tracker graded the row catalog_standin.
  - 0x007898CC becomes `std::vector<...>::~vector`, with the module of 0x00770950 `_M_clear`.
- Table (TABLE_CHANGES):
  - at 0x007892EA, witness 0x0078971D: replace `??RCThingFilter_IsAffectedByTraps@@QBE_NABVCThing@@@Z` -> `...@?A0xedf0dd2a@@...`;
  - at 0x00770670, witness 0x007898CC: replace `?AutoTinyFinishRead_00770670@@YIXPAX0PAD@Z` -> the `??$__destroy_aux@...` spelling.
  - The other lines with witness 0x0078971D stay: their old spellings are still written by other landed rows.
- RESIDUAL_OK.tsv records three census hits, each proven to be another function:
  - 0x007892EA's own comment line;
  - other rows' own `CThingSearchTools_Calls` models;
  - other AutoTiny `OnReadFinished` stand-ins.

## Gates (`land_check.sh`; `logs/`)
| Gate | Result |
|---|---|
| Grade + test, strict headers + strict leaf | 2 / 2 RELOCATION_MATCH, test PASS |
| Byte purity | no `__asm` / `naked` / `_emit` |
| pk_all `--leaf` | EQ 9, NOADDR 47, NEQ 0 gained |
| vtgate2 | no vftable |
| Owner link (7b) | 2 new owner objects + 8 landed definers v HEAD's: 0 LNK2005 lines either side, 0 gained |
| Residual binders (3b) | 0 (3 RESIDUAL_OK) |
| Tracker | 5 moves == `EXPECTED_MOVES.tsv` |

Tracker moves:
- 0x0078971D agree_unverified -> agree_pdb.
- 0x007898CC standin -> agree_pdb.
- 0x007892EA split_fixable -> agree_pdb (its last non-PDB caller spelling goes).
- 0x00770670 split_unknown -> agree_descriptive (its registry spelling is now the only one).
- 0x005BC2D7 standin -> agree_unverified. `?OnReadFinished@@YIXPAUAutoTinyActiveFile@@@Z` is now only its own spelling, so it is no longer an
  address-shared stand-in. It is still a stand-in-shaped name for a later rename.

Last line of a passing run: `P33_G62_GATES_PASS`.
