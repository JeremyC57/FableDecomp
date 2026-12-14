# Pass 33 rows, kit g10: 0x00BDC510 CEngineLandscapeMap::UpdateForeground re-authored in place; 0x00BF4570 held (2026-12-14)

Staged and gated; nothing landed. Base: HEAD 7481e9b575 **with g09 applied** (land g09 5c70726796 first; g10 touches none of g09's
files, so the order is only the base it was gated on; HEAD a079c22f58, with g07 / g08 landed since, changes none of the row's files, table lines, oracle lines or included headers). Gated by `land_check.sh` on a clean worktree at that base (log
`logs/land_check.log`). No script from the Codex package was run; its files were read as evidence only.

The brief named two landed rows that the full census graded DIFFER: 0x00BF4570 (316v4431) and 0x00BDC510 (1044v1131). Both are known
byte-wrong paraphrases around the SSE box-distance block (`pending/2026-10-24_bounds_landed_differ`). Codex's pass 33 texts take the in-place
route (`../RECONCILE.tsv` C_IN_PLACE): the source and test are replaced at the same address and the oracle grows to Codex's extent.
**0x00BDC510 passes every gate and is this kit.** 0x00BF4570 passes every gate except the real link, where it gains a LNK2005 that needs an
owner port. It is held, with the measurement below.

## Row
| Row | Catalog name | Leaf (unchanged) | Source | Extent | Grade (strict) | Purity |
|---|---|---|---|---|---|---|
| 0x00BDC510 | `CEngineLandscapeMap::UpdateForeground` | `?UpdateForeground@CEngineLandscapeMap@@QAE?AW4LS_LOADING_STATUS@@XZ` (Ego_r 0x009B5CD0, FableWin 0x02CC7860) | Codex `rows/00bdc510/00bdc510.cpp` | oracle 1131 -> 1134 B (`ret` at +0x46D; the old 1131 B are a prefix of the new) | HEAD DIFFER(1044v1134) -> RELOCATION_MATCH, test PASS | `genuine` |

What changes in the tree:
- **Source and test** (`FILES.tsv`, kind `replace`): each line carries the HEAD sha1, and `land_check.sh` refuses any other text. The test is
  Codex's 16-grid test (empty arrays, scalar and SSE arms, initial and repeat loading, read completion, failed / pending patches, static
  teardown, cancellation). Its PASS line was respelt to the catalog's `PassPattern` (`LANDSCAPE_MAP_UPDATE_FOREGROUND_TEST PASS`), so the
  catalog is unchanged.
- **Oracle** (`ORACLE_CHANGES.tsv`, `tools/apply_oracle.py`): the auto-re-candidates line grows 1131 -> 1134 B from Fable.exe. The tool
  checks the old length and the sha1 of the old bytes, and that they are a prefix of the new ones. No manifest, boundary-start or
  catalog entry starts inside 0x00BDC510..0x00BDC97E.
- **self_symbols** (`tools/replace_self.py`): the existing line keeps its symbol, and its status goes DIFFER(1044v1131) ->
  RELOCATION_MATCH (the form of the fix4_r2 in-place landing of 0x00BF4220). `reloc_audit.tsv` is left as fix4_r2 left 0x00BF4220's
  line; the next census refreshes it.
- **Table** (`TABLE_CHANGES.tsv`, 5 adds + 1 delete, witness 0x00BDC510). These are the relocation identity pairs of the new text,
  all PDB spellings in two sets, each target's landed self already that spelling (agree_pdb):
  - `??0CEngineLandscapePatch@@QAE@XZ` -> 0x00BF3A10
  - `??_UCEngineLandscapePatch@@SIPAXIPAVCMovableResource@@@Z` -> 0x00BF36C0
  - `?Initialise@CEngineLandscapePatch@@QAEXPAVCEngineLandscapeMap@@JJ@Z` -> 0x00BF3700
  - `?LoadHeader@CEngineLandscapePatch@@QAEXAAVCMemoryDataInputStream@@@Z` -> 0x00BF3A90
  - `?UpdateForeground@CEngineLandscapePatch@@QAE?AW4LS_LOADING_STATUS@@V?$CCountedPointer@VCBankFileAsyncEntry@@@@@Z` -> 0x00BF4220
  - The delete removes `?DAT_01436ea8@@3PAEA` -> 0x01436EA8. Its only witness was this row, whose new text binds
    `?GPLandscapeRenderer@NEngineInternal@@3PAVCEngineLandscapeRenderer@@A` there (that pair is already in the table). No other landed
    object references the placeholder (the two landed includers of `candidates/outline_glow_compiled.h`, 0x00BEAAA0 and 0x00BEB4D0,
    were compiled here and checked with llvm-nm).

## Gates (`land_check.sh`; `logs/`)
| Gate | Result |
|---|---|
| Grade + test, strict headers + strict leaf | 1 / 1 RELOCATION_MATCH, test PASS (`logs/vland_strict.log`). HEAD's text against the grown oracle: DIFFER(1044v1134) plain, LEAF_MISMATCH strict |
| Includers | no header changed; `recheck.py --with-includers` finds no source that includes the row |
| Purity | `genuine` == PURITY.tsv (see the note below); no test spells asm |
| pk_all `--leaf` | EQ 8, NOADDR 25, **NEQ 0** |
| vtgate2 | no vftable in the object |
| Real VC7.1 link | 1 row object + 8 definers (0x004038C0, 0x00401400, 0x009A4400, 0x009D69A0, 0x009C9FC0, 0x0048DAE0, 0x00BDD3E0, 0x009A4440) v the definers alone: 0 v 0 lines, **0 new LNK2005 symbols** |
| Tracker | 0 moves == `EXPECTED_MOVES.tsv` (empty); no address gains a spelling. 0x00BDC510 stays split_fixable (below); 0x01436EA8 stays split_fixable with one spelling fewer |
| Table | 5 adds + 1 delete, 0 misses; multi-target 20 -> 20 |
| Booking | UNMATCHED_ROWS -0, UNMATCHED_NOW -0 (the row is in neither), RESERVED marked 1 |

Last line of a passing run: `P33_G10_GATES_PASS`.

Notes on the row:
- **Purity reads `genuine` although the row runs retail asm.** The row reaches `GF_SSE_BOX_DISTANCE_SQUARED` through the opt-in
  `C3DBoundingBox::CalcShortestDistanceToPointSquared` body that `engine/C3DBoundingBoxSSE.h` defines under
  `FABLE_RETAIL_CENGINELANDSCAPEPATCH_RENDER_FOREGROUND_PASS32`. `crawl/purity.py` only sees a helper name spelled in the row text, so it
  cannot see this. The row carries its `// Retail-asm:` (0x00BDC552..0x00BDC588) and `// Retail-asm-helper:` lines. PURITY.tsv pins the
  measured grade, `genuine`; the row was not reshaped to change it. This is a purity.py limitation for the coordinator.
- **Tracker status stays split_fixable.** The table also binds `?UpdateForeground@CEngineLandscapeMap@@QAEHXZ` -> 0x00BDC510 (witness
  0x00B68610, an old int-returning spelling). That second spelling is HEAD's split, and it stays until 0x00B68610 is respelt to the
  LS_LOADING_STATUS form (Codex `rows/00bdc510/NAME_CHANGES.tsv` lists it among the companion units).

## Held: 0x00BF4570 CEngineLandscapePatch::RenderForeground (measured, not landed)
Codex's text passes everything up to the link: strict RELOCATION_MATCH with test PASS against the grown 4880 B oracle, `retail_asm`
(GFFloatToLongNear in the row text, plus the box kernel through the same header member), pk_all EQ 11 / NOADDR 110 / NEQ 0, and a tracker
sim of +4 addresses entering agree_pdb with no regression. Gated with 0x00BDC510 in one run
(`logs/land_check_with_00bf4570_FAILED.log`), the real link gave **3 LNK2005 symbols**, all "already defined in 00bf4570.obj". The row's
selection-2 copies are byte-equal to the owners (Codex COPY_CHECK.tsv), but each owner is strong:
| Symbol | Strong landed owner | HEAD already has this duplicate? |
|---|---|---|
| `?ClipBoundingBox@CShadowClipVolume@@QBE_NABVC3DBoundingBox@@@Z` | 0x00B9C2E0 | **yes**: landed 0x00B9A4A0 emits the same pick-any copy, and 0x00B9A4A0 + 0x00B9C2E0 + 0x00B38890 link with LNK2005 at HEAD (measured here). g03's condition: add 0x00B9A4A0 to DEFINERS |
| `?PeekSceneData@CEngineShadowRenderer@@QAE?BVCShadowRendererSceneData@@XZ` | 0x00B38890 | **yes**: 0x00B9A4A0 and 0x00BA1140 emit it (same measurement) |
| `?ClipPatch@CEngineLandscapePatch@@AAE_NXZ` | 0x00BF3860 (selection 1, 140 B) | **no**: no other landed object emits it, so this one is new |

HEAD's own objects of both rows link with the same 17 definers with 0 LNK2005, so the duplicate comes from the new text.

The route for ClipPatch is R-LNK2005-HEADER (port the owner so that it emits the one pick-any copy, the g05 form). This was not attempted
here, because g05's form cannot reach it:
- 0x00BF3860 is a row-local model (a stand-in CEngineCamera with `m_planes`, a padded CEngineLandscapePatch). It has to move onto the
  shared `engine/CEngineLandscapeMap.h` body, which only exists under the RenderForeground opt-in.
- That header declares `ClipPatch` **private**, so the anonymous-namespace member-address helper g05 uses does not compile. It needs a
  header-side hook (a friend or a public scaffolding entry) in a shared header, and then its includers regraded.
The row stays held. The 0x00BF5880 gap stays in `../GAPS_HELD.tsv`, and the RESERVED line stays open. Everything else for its landing
is measured and can be reused: grown oracle 4431 -> 4880, the self_symbols status, 10 table adds (5 shader getters, RenderForegroundWater
and the 4 UV-table statics), +4 agree_pdb tracker moves (the four statics), and the GAPS line.

Name evidence for the held row's table adds: the shader getters and RenderForegroundWater are in two PDB name sets. The four statics
`?MappingDirectionToUVLocalisationTableIndexForU|V@CEngineLandscapePatch@@0PAJA` and
`?PositionToTextureUVTransformU|V@CEngineLandscapePatch@@0PAVC3DVector@@A` are found here only in `ghidra_out/egod_carved_names.tsv` (one
set: under the owner's one-PDB rule they are used as proven and noted). Codex reports them as FableWin publics (section 4,
`rows/00bf4570/UV_TABLES.tsv`), but `fablewin_pdb_names.tsv` does not list them, so that claim is not reproduced here.
