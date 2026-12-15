# Plan 3 kit N1_IDD: CPreallocTexturePool::FrameEnd and GetTextureCount get their own retail bodies, 0x00A696B0 and 0x00A696C0, as Option S rows of CTextureManager::FrameEnd's unit

Staged and gated; nothing landed. PLAN3 N1 round 3, item 1 (the 0x009FC150 forwarder check). The coordinator ruled on 2026-12-15:
new row plus Option S. The rule is EXTRA_RULES "A forwarder with its own retail body is a row" (241ec75f52).
- **2 new rows.** Both are Option S thin rows of 0x00A698B0's unit (OPTION_S.tsv), with BOUNDS / NEW_ROWS / manifest lines:
  - 0x00A696B0 `?FrameEnd@CPreallocTexturePool@@QAEXXZ` (5 bytes, RELOCATION_MATCH);
  - 0x00A696C0 `?GetTextureCount@CPreallocTexturePool@@QBEKXZ` (4 bytes, MATCH).
- **1 landed row changes.** 0x00A698B0 CTextureManager::FrameEnd now holds the unit:
  - its local `struct CPreallocTexturePool { _body[0x54]; FrameEnd(); }` is replaced by the shared `engine/CPreallocTexturePool.h`;
  - the two members are defined out of line ahead of it;
  - its call now binds `?FrameEnd@CResourceList@@QAEXXZ` at 0x009FC150, the function retail calls, because /O2 inlines the forwarder;
  - proof: LEAFEQ, the graded COMDAT unchanged under that one pair.
- **1 shared header opt-in.** `FABLE_RETAIL_CPREALLOCTEXTUREPOOL_FRAMEEND` in CPreallocTexturePool.h: public declarations of the two
  members, with no layout change.
  - The block moves the plain size assert, so it is pinned as `FABLE_STATIC_ASSERT_AT(34, ...)`, its HEAD line (rebuild_abi.h note).
  - Without the pin, 0x00A6A670 preprocessed differently and stopped step 4b.
  - With it, 31 includers are checked and only the kit's rows differ.
- **`reloc_bindings.tsv`:** 1 delete, `?FrameEnd@CPreallocTexturePool@@QAEXXZ` at 0x009FC150 (its only binder was 0x00A698B0). The PDB
  spelling `?FrameEnd@CResourceList@@QAEXXZ` at 0x009FC150 is already in the table. **Multi-target before 44, after 44.**
- **self_symbols:** 2 added. Step 3c: 1,028 -> 1,028, widened or new 0.
- **Tracker:** 3 moves == EXPECTED_MOVES:
  - 0x009FC150 split_pdb_multi -> agree_pdb (its one wrong binder is gone);
  - 0x00A696B0 and 0x00A696C0 - -> agree_pdb.
- Gated on origin/FullDecomp 21950c1f7a (at or after 241ec75f52; `logs/GATED_AT.txt`): `KIT_N1_IDD_GATES_PASS`.

## The three checks (EXTRA_RULES, 241ec75f52)
1. **FableWin lists the forwarder only in that object, among the unit's own functions.**
   - `?FrameEnd@CPreallocTexturePool@@QAEXXZ` is FableWin `Debug\lib_texture_manager_2.obj` proc 27 (0x03186620, 19 bytes: a call to
     CResourceList::FrameEnd). It sits between the unit's CPreallocTexturePool members, Allocate (24) and GetTextureCount (28), and well
     before the trailing template / header-inline block (procs 51 on).
   - No other FableWin or Ego_r object has it.
   - Ego_r (release) emits it out of line as `lib_texture_manager_2.obj` proc 1 (0x00B7CE20, `jmp CResourceList::FrameEnd`), while
     Ego_r's own CTextureManager::FrameEnd (proc 22, 0x00B7D5B0) calls CResourceList::FrameEnd directly. That is a .cpp definition
     inlined into a later caller of the same unit; a header inline that is fully inlined would leave no body.
   - Retail is the same: 0x00A696B0 `jmp 0x009FC150` has no reference anywhere in the image (`refs.py`: no call, jmp or pointer). An
     unreferenced body survives only as an external definition (/OPT:NOREF).
   - The same holds for GetTextureCount: FableWin proc 28, Ego_r proc 2 (0x00B7CE30, `mov eax,[ecx+3Ch] ; ret`, the retail bytes), and
     retail 0x00A696C0 is unreferenced.
2. **Every binder of the losing spelling is in that object.** The object census (cache at the gate tip) has one binder of
   `?FrameEnd@CPreallocTexturePool@@QAEXXZ`: 0x00A698B0 at 0x009FC150. No landed row references 0x00A696B0 or 0x00A696C0.
3. **The unit regrades.**
   - 0x00A696B0 is the 5-byte jmp (RELOCATION_MATCH, test PASS) and 0x00A696C0 is MATCH (test PASS).
   - 0x00A698B0 regrades RELOCATION_MATCH with its test PASS, and passes LEAFEQ unchanged against its HEAD object (56 bytes, 1
     relocation, map `?FrameEnd@CPreallocTexturePool@@QAEXXZ -> ?FrameEnd@CResourceList@@QAEXXZ`).
   - The unit object's three functions are byte-for-byte the retail ones: `e9 rel32` / `8b413cc3` / the 56-byte loop.

**Order.** Retail 0x00A696B0 FrameEnd / 0x00A696C0 GetTextureCount / 0x00A696D0 CTextureManager::Uninitialise (landed) matches Ego_r
lib_texture_manager_2.obj procs 1 / 2 / 3. Both addresses lie in the manifest gap after 0x00A695C0 (CVolumeTexture ctor, gap 0x00A695E0
+ 228 bytes), which is why the manifest had no line for them.

## Rows
| row | file | route |
|---|---|---|
| 0x00A696B0 (new) | `00/a6/CPreallocTexturePool_FrameEnd_00a696b0.cpp` | thin: `#include "../src/compiled/00/a6/CTextureManager_FrameEnd_00a698b0.cpp"` |
| 0x00A696C0 (new) | `00/a6/CPreallocTexturePool_GetTextureCount_00a696c0.cpp` | thin, the same include |
| 0x00A698B0 | `00/a6/CTextureManager_FrameEnd_00a698b0.cpp` (in place) | the unit: shared CPreallocTexturePool.h, the two members out of line, then CTextureManager::FrameEnd. Its local CTextureManager model stays (its retail stride differs from engine/CTextureManager.h; HDR_AS_HEAD) |

Tests:
- The new rows' tests include the shared header and define `CResourceList::FrameEnd`, which records the forwarded call. They link the
  unit object on the regrade's fallback link.
- 0x00A698B0's self-contained test is unchanged.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 5 sources / tests, 0 gained warnings |
| new rows | catalog 2, manifest 2, oracle 2, bounds 2 |
| 3c one name, one address | 1,028 -> 1,028, widened or new 0 |
| residual census | 0 |
| regrade | 5 / 5 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf; `logs/regrade_rows.txt`) |
| header equivalence | 31 includers, 3 differ (kit rows only) |
| pk_all | 0 NEQ gained (EQ 6) |
| 6b | 0 clashes; 2 new selves, no other definer |
| row link (Option S) | 1 row object, 0 LNK2005 |
| leaf equality | LEAFEQ 0x00A698B0 PASS |
| owner link (7b) | 0 LNK2005 gained |
| tracker | 3 moves == EXPECTED_MOVES |

## T3
No line struck or added. 0x00A698B0's local CTextureManager model is the existing T3 / header-port situation (unchanged).

## Landing
Independent of the other pending kits (no shared file).

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh N1_IDD \
      "land: CPreallocTexturePool::FrameEnd and GetTextureCount get their retail bodies 0x00A696B0 / 0x00A696C0 as Option S rows of CTextureManager::FrameEnd's unit, which now calls CResourceList::FrameEnd by name (PLAN3 kit N1_IDD)" \
      "PLAN3 N1 N1_IDD: 2 new rows (Option S), 1 binder respell (LEAFEQ), 1 header opt-in (assert pinned), 1 table delete (multi-target 44 -> 44), 3 tracker moves to agree_pdb."
