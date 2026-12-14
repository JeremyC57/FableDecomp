# Pass 33 rows, kit g20: 0x00BF4570 CEngineLandscapePatch::RenderForeground re-authored in place, with the 0x00BF3860 ClipPatch owner port (2026-12-14)

Staged and gated; nothing landed. Base: HEAD a64275de2e (first gated green on 8decd754e9). g20 is independent of g09 and g10: it touches none of their files, table lines or
oracle lines, so the kits land in any order. Gated by `land_check.sh` on a clean worktree at that HEAD (log `logs/land_check.log`). No
script from the Codex package was run; its files were read as evidence only.

This kit carries the row g10 held (g10 is final as pushed; this README is the pointer from that held note to here) (`../g10/README.md`, "Held"). With 0x00BDC510 gated in the same run, Codex's in-place text for 0x00BF4570
passed every gate but the real link. That link gave 3 LNK2005 symbols:
- `?ClipBoundingBox@CShadowClipVolume@@QBE_NABVC3DBoundingBox@@@Z` (strong owner 0x00B9C2E0) and
  `?PeekSceneData@CEngineShadowRenderer@@QAE?BVCShadowRendererSceneData@@XZ` (strong owner 0x00B38890). HEAD already has both
  duplicates: landed 0x00B9A4A0 emits the same pick-any copies, and 0x00B9A4A0 + 0x00B9C2E0 + 0x00B38890 link with LNK2005 at HEAD
  (measured: compiled from HEAD, llvm-nm, `c32x/work/lnk.py`). This is g03's condition: 0x00B9A4A0 is in `DEFINERS.txt`
  (`HEAD_DUPLICATES.tsv`), so the definers-alone link reports them too.
- `?ClipPatch@CEngineLandscapePatch@@AAE_NXZ` (strong owner 0x00BF3860, selection 1) is new. **This kit ports the owner** (route
  R-LNK2005-HEADER, the g05 form).

## Rows
| Row | Role | Leaf (unchanged) | Source | Extent | Grade (strict) | Purity |
|---|---|---|---|---|---|---|
| 0x00BF4570 | row, in place | `?RenderForeground@CEngineLandscapePatch@@QAEXXZ` (Ego_r 0x00A39260, FableWin 0x02DFA0A0) | Codex `rows/00bf4570/00bf4570.cpp` | oracle 4431 -> 4880 B (through the five switch entries) | HEAD DIFFER(316v4880) / strict LEAF_MISMATCH -> RELOCATION_MATCH, test PASS | `retail_asm` (GFFloatToLongNear + the box kernel; unchanged sense) |
| 0x00BF3860 | owner port | `?ClipPatch@CEngineLandscapePatch@@AAE_NXZ` | rewritten (below) | 140 B | HEAD strict HEADER_POLICY -> RELOCATION_MATCH, test PASS | `genuine` (as at HEAD) |

## The owner port (0x00BF3860)
HEAD's row was a row-local model: a stand-in `CEngineCamera { m_unknown[0x1c0]; m_planes[6]; }` and a padded patch class with a strong
`ClipPatch` (kept in `logs/owner_was/`). Retail's 0x00BF3860 is the out-of-line pick-any copy of the in-class definition
`bool ClipPatch() { return NEngineInternal::GPCamera->ClipWorldSpaceBoundingBox(BoundingBox); }` in `engine/CEngineLandscapeMap.h`, under
`FABLE_RETAIL_CENGINELANDSCAPEPATCH_RENDER_FOREGROUND_PASS32`. The new row:
- takes 0x00BF4570's preprocessor prelude (every non-comment line before its function), so the owner's copy is that row's copy;
- emits the body out of line as the one pick-any COMDAT through an anonymous-namespace helper marked `Fidelity: scaffolding, not
  retail`. ClipPatch is **private** in the shared header, so g05's member-address helper does not compile. The address is named instead in
  an explicit instantiation (`template struct ClipPatchOwner<&CEngineLandscapePatch::ClipPatch>;`), where ISO C++ [temp.explicit]
  switches off the usual access checking. This needs no header change, so no includer is affected.
- Measured: the object defines ClipPatch with selection 2, 140 B, body hash `1a133f1662d5`, the same as HEAD's strong copy (`c32x/work/comdat.py`).
  The behaviour test (self-contained, 7 plane cases) is unchanged and PASSes. The owner's only landed definer is 0x004038C0 (`??_H`).

## In-place bookkeeping (as g10)
- Source + test + owner source: `FILES.tsv` kind `replace`, each with the HEAD sha1. The test is Codex's (13 foreground cases per
  build). Its PASS line was respelt to the catalog's `PassPattern` (`LANDSCAPE_PATCH_RENDER_FOREGROUND_TEST PASS`); the catalog is
  unchanged.
- Oracle 4431 -> 4880 B (`ORACLE_CHANGES.tsv`, `tools/apply_oracle.py`; old length + sha1 checked, old bytes a prefix of the new). No
  manifest, boundary-start or catalog entry starts inside 0x00BF4570..0x00BF5880.
- The self_symbols status of 0x00BF4570 goes DIFFER(316v4431) -> RELOCATION_MATCH (`tools/replace_self.py`, symbol unchanged).
  `reloc_audit.tsv` is untouched, as fix4_r2 left it for 0x00BF4220.
- **Gap:** the code after the row, 0x00BF5880 (432 B; a 9-byte size accessor, Codex section 7), goes into `manifest-gaps.tsv` from
  `GAPS.tsv`, and its line moves out of `../GAPS_HELD.tsv` (step 9b). This is the GAPS_HELD record the coordinator asked for.
- **Table** (`TABLE_CHANGES.tsv`, 10 adds, witness 0x00BF4570): the row's relocation identity pairs.
  - The five `CEngineLandscapeRenderer::GetForeground*VertexShader` getters -> 0x00BF5C20 / 0x00BF5C60 / 0x00BF5CA0 / 0x00BF5CD0 /
    0x00BF5D00, and `?RenderForegroundWater@CEngineLandscapePatch@@QAEXXZ` -> 0x00BF44A0. These are in two PDB name sets, and each
    target's self is already that spelling.
  - The four UV-table statics `?MappingDirectionToUVLocalisationTableIndexForU|V@CEngineLandscapePatch@@0PAJA` -> 0x0139C590 /
    0x0139C5A4 and `?PositionToTextureUVTransformU|V@CEngineLandscapePatch@@0PAVC3DVector@@A` -> 0x0139C5D8 / 0x0139C614. These are one
    PDB name set here: they are found only in `ghidra_out/egod_carved_names.tsv`, so under the one-PDB rule they are used as proven and
    noted. Codex calls them FableWin publics (`rows/00bf4570/UV_TABLES.tsv`), but `fablewin_pdb_names.tsv` does not list them, so that is
    not reproduced.
  - `SetupShaderSpotLight` -> 0x00B47310 is already in the table (g05), so it is not added.

## Gates (`land_check.sh`; `logs/`)
| Gate | Result |
|---|---|
| Grade + test, strict headers + strict leaf | 2 / 2 RELOCATION_MATCH, test PASS (row + owner; `logs/vland_strict.log`) |
| Includers | no header changed; `recheck.py --with-includers` finds no source including either file |
| Purity | 0x00BF4570 `retail_asm`, 0x00BF3860 `genuine` == PURITY.tsv; no test spells asm |
| pk_all `--leaf` | EQ 12, NOADDR 119, **NEQ 0** (row: 11 EQ / 110 NOADDR; owner: 1 EQ / 9 NOADDR, none gained against its HEAD object) |
| vtgate2 | no vftable in either object |
| Real VC7.1 link, row | 1 row object + 12 definers (incl. the ported 0x00BF3860 and HEAD's duplicate emitter 0x00B9A4A0) v the definers alone: 3 v 3 lines (HEAD's ClipBoundingBox / PeekSceneData duplicates), **0 new LNK2005 symbols** |
| Real VC7.1 link, owner | the new owner object + 0x004038C0 v HEAD's owner object + the same: 0 v 0 lines, **0 gained** |
| Tracker | 4 moves == `EXPECTED_MOVES.tsv`: 0x0139C590 / 0x0139C5A4 / 0x0139C5D8 / 0x0139C614 `-` -> agree_pdb; no address gains a spelling otherwise |
| Table | 10 adds, 0 misses; multi-target 20 -> 20 |
| Booking | UNMATCHED_ROWS -0, UNMATCHED_NOW -0, RESERVED marked 1, GAPS_HELD 0x00BF5880 moved to manifest-gaps |

Last line of a passing run: `P33_G20_GATES_PASS`.

Debt left for the owner-port queue (not this kit): HEAD's own duplicates of ClipBoundingBox (strong 0x00B9C2E0 v pick-any in 0x00B9A4A0 and
now 0x00BF4570) and PeekSceneData (strong 0x00B38890 v 0x00B9A4A0, 0x00BA1140, 0x00BF4570). These are the same R-LNK2005-HEADER port for
those two owners.
