# Advisor work kit r21: 0x0070E2A0 CAnimateThing::CalcCachedAnims, an Option S thin row of 0x0070D940 (Codex Q2, 2026-12-15)

This kit makes one new row, 0x0070E2A0 (618 bytes, /O2), and changes its owner unit 0x0070D940 in place.

Codex's Q2 answer (`pending/2026-12-15_codex_answers/`, read as text, nothing run from it) adds the off-by-default switch
FABLE_RETAIL_SKELETAL_INLINE_RELEASE_Q2 to engine/CCountedPointer.h. **The switch is not needed and the header is not changed.**
Kit r20 (landed, 2479e4f671) settled the identities: 0x005BA0CC / 0x005BA0F8 are ReleaseData, and 0x005BA4E5 / 0x005BA4F1 are the
destructors. Against those, the pass 33 text already emits retail's copies (ReleaseData 44 bytes, destructors 5 bytes; pk_all EQ).
The switch existed only to match the table's wrong 2026-12-14 spelling.

Nothing is landed. Gated by `land_check.sh` on origin/FullDecomp 88ef04724c. A passing run ends with `ADV_R21_GATES_PASS`
(`logs/land_check.log`).

## Why an Option S unit
The pass 33 text repeated 0x0070D940's body (CAnimateThing::CalcInterpolatedMeshAnim) as a row-local `inline` before CalcCachedAnims.
Its combination loop is spelt `if (!empty()) do ... while`, where the owner uses `for`.
- **That copy is pick-any.** A real VC7.1 link against the owner row's strong definition gave a new LNK2005,
  `?CalcInterpolatedMeshAnim@CAnimateThing@@ABE?AVC3DAnimationBlendState@@ABVCCompleteAnimation@1@ABVCDelayedAnimation@1@M@Z`
  (`logs/FIRST_LINK_lnk2005.log`). No HEAD row emits a pick-any copy, so HEAD has no such clash.
- **The body cannot simply be dropped.** Declaring the function without it changed the CalcCachedAnims leaf by 8 bytes, because the
  inlining of its callees depends on seeing the body.
- **So it takes the R3 route,** "an Option S unit with the owner", in the GOTCHAS 2026-11-24 shape:
  - the owner .cpp holds every body in address order;
  - the absorbed address is a thin row that only `#include`s it.
- **Same-object evidence (two sources):**
  - Ego_r.pdb `release\animate_thing.obj` entries 52 / 53 are CalcInterpolatedMeshAnim then CalcCachedAnims, and FableWin.pdb has both
    in `debug\animate_thing.obj` (ghidra_out/egor_obj_functions.tsv, fablewin_obj_functions.tsv).
  - In retail, 0x0070E2A0 directly follows 0x0070D940 (0x0070D940 + 2,395 bytes = 0x0070E29B, then padding) and calls it twice.

## Changes
| file | change |
|---|---|
| `src/compiled/00/70/CAnimateThing_CalcInterpolatedMeshAnim_0070d940.cpp` (owner, in place) | Three additions: the 15 opt-ins CalcCachedAnims needs beyond the owner's (before the owner's own); after the owner body, three includes (fable_assert.h, fable_string.h, engine/CTCSkeletalMorph.h); then the pass 33 CalcCachedAnims body. The owner's text and comments are otherwise unchanged. Its HEAD test, a self-contained host model, is unchanged. |
| `src/compiled/00/70/CAnimateThing_CalcCachedAnims_0070e2a0.cpp` (new) | thin row: header comment, `// Leaf: ?CalcCachedAnims@CAnimateThing@@ABEXXZ`, `#include` of the owner unit |
| `tests/00/70/CAnimateThing_CalcCachedAnims_0070e2a0_test.cpp` (new) | the pass 33 test (`0070e2a0_TEST PASS`); links the row object, i.e. the unit |

- **The owner body is unchanged by the extra opt-ins.** The CalcInterpolatedMeshAnim COMDAT of the new unit is IDENTICAL to HEAD's
  0x0070D940 object: selection 1, 2,395 bytes, same raw bytes, all 99 relocation names (`logs/COMDAT_0070d940.txt`). Step 7d LEAFEQ
  also passes.
- **OPTION_S.tsv:** `0070e2a0 -> 0070d940`. Link sets take one object per TU.
- **Table:** one `add` line, binding the 0x0070D940 spelling with witness 0x0070E2A0, which the row records at landing.
  `reloc_bindings.tsv` gains that one line.
- **Host branch:** the pass 33 test's host-only branch (`FABLE_CACHED_MODEL_ONLY`) includes a preview file name, `0070e2a0.cpp`, which
  is not in the tree. The kit leaves that branch as Codex wrote it; the VC7.1 path is the one graded.

## Gates (`logs/land_check.log`)
- Strict headers + strict leaf: 2 / 2 MATCH or RELOCATION_MATCH with test PASS, covering the new thin row and the owner. No HDR_AS_HEAD
  entries.
- LEAFEQ 0x0070D940 v HEAD: PASS.
- pk_all: 0 gained NEQ.
- vtgate2: OK.
- Real VC7.1 links (LNK2005 lines only, `logs/LINK_*_lnk2005.log`; census `logs/DEFINER_CENSUS.tsv`):
  - row link: the unit's object stands in for 0x0070D940, with 114 definers. **0 new** LNK2005 symbols.
  - owner link: the new owner object plus 113 definers, v HEAD's owner object. **0 gained.**
- Tracker: 0 moves, expected 0. Residual binders: 0.

## Landing
Kit r21 needed r20, which has landed. An owner edit regrades every includer; the only includer is the new thin row.
`KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_advisor_work TAG=adv`.
