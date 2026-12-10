# r1_lbp_render (agent FAB2): 0x00BE6F70 CLandscapeBackgroundPatch::Render

HEAD DIFFER(198v2654) (a 198-byte stub over `candidates/landscape_background_patch_render_compiled.h`; strict LEAF_MISMATCH, it emitted the
public `QAE_N_N`) -> **RELOCATION_MATCH, test PASS, non-strict and strict**. Plain C++: no `__asm`, intrinsic, `__assume`, `volatile`,
compiler flag or bare `__forceinline`. Base: wt_BEH69 = main 3baf5a8b85.

## What changed
- `rows/00be6f70.cpp`: FIX7's complete rewrite in FableWin.pdb's statement shape (0x02CDD710), with one change by FAB2: two of the
  header opt-in defines are dropped (below). Leaf `?Render@CLandscapeBackgroundPatch@@AAE_N_N@Z` (FableWin 0x02CDD710, Ego_r 0x009C8030),
  already bound to 0x00BE6F70. CEngineLandscapePatch / CEngineLandscapeMap are modelled locally (RN-FIX1-1 option (a), Ego_r layout; the
  FableWin one-PDB inline accessors `CanDrawForeground` 0x02CDE1D0 and `GetPatch` 0x02CDE220 with its bounds ASSERT as a dead arm).
- `tests/00be6f70_test.cpp`: a new behaviour test compiled from the row itself (5 cases; PassPattern unchanged).
- `HEADERS/engine/CRenderManagerCore.h`, `HEADERS/engine/CEngineLandscapeRenderer.h`: one add-only, default-off opt-in each (FIX7's blocks,
  unchanged; evidence/OWNERSHIP.txt, evidence/PPID.txt).
- `TABLE_CHANGES.tsv`: one add, `?DrawCurrentBuffersAsIndexedTris@CRenderManagerCore@@QAEXPAPBVCTexture@@KKKKK@Z` -> 0x00A0AB50.

## The last hunk and what fixed it
FIX7's near match was DIFFER(2654v2654) with one hunk: at 0x00BE7412, the SetTextureUVModeV(0, WRAP) expansion inside `if (!texture)`,
retail has `mov edx,[eax+2814h] ; mov esi,[ecx+8]` and the build had `mov edx,[ecx+8] ; mov esi,[eax+2814h]`.

Measured in c2.dll 13.10.3077 (IL dumps at the lowering loop; tools/il/dmp.sh, tools/keys.py, tools/probe.sh in the agent dir; no grade cost):
- Each inlined SetRenderState has two loads, BM = `state_info.BookmarkMask` and CBM = `CurrentBookmarkMask`. The `|` tuple's operands are
  sorted by the c2 symbol number of the two load temporaries (GOTCHAS line 466); the larger one is the `or` destination. Retail's roles
  per site: CBM at the four first UV sites, BM at U(0,WRAP), **CBM at V(0,WRAP)**, BM at the five later sites.
- Symbol numbers wrap at 0x800. In FIX7's text the pair was BM 0x7F8 / CBM 0x7EC at U(0,WRAP) and BM 0x840 / CBM 0x810 (both wrapped)
  at V(0,WRAP). Retail needs CBM not yet wrapped and BM wrapped at the V site: CBM 17 or more numbers lower, BM at most 64 lower.
- A second, independent property is which of the two loads comes first in the IL (retail: BM first at U(0,WRAP) only).
- FIX7's search test compared the listed operand order, which is already sorted, so it could not see a hit; identified by operand
  identity, several code-neutral changes move the numbers into the window.

What moves the numbers (all code-identical; the bytes differ only at this one site):
| change | roles at V(0,WRAP) | load order at V(0,WRAP) | grade |
|---|---|---|---|
| FIX7's text | BM (wrong) | BM first (wrong) | DIFFER |
| drop the bridge ASSERT, or the Width + Height pair, or the VertexBuffer + IndexBuffer pair | CBM | BM first (wrong) | DIFFER, 1 hunk |
| drop FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_VECTOR_CHAIN_PASS22 | CBM | BM first (wrong) | not graded |
| drop FABLE_RETAIL_CGRAPHICINFOFRAME_TOUCHFRAME | BM (wrong) | CBM first | not graded |
| an unused `bool got_frame =` + drop the bridge ASSERT | CBM | CBM first | RELOCATION_MATCH (not used: two departures from FableWin's statements) |
| **drop both header opt-in defines (this row)** | CBM | CBM first | **RELOCATION_MATCH** |
Also probed without a hit: the dead-arm macro form (FABLE_RETAIL_ASSERT_ARM) on any assert (no effect on the numbers), the 3-argument
CRGBFloatColour, a CRGBColour temporary, FABLE_RETAIL_CARRAY_INDEX_ASSERT and ..._ORIGINAL_INDEX_BASE_PASS22 for the indexer,
FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22 off (alone it fixes the roles, with TOUCHFRAME off it breaks them).

The row therefore keeps every FableWin statement and assert and selects, for the GetFrame expansion, the default `CArray::operator[]`
(`_M_start[i]`) and GetFrame's touch block written in line instead of the `TouchFrame` call. Both are landed header variants with the
same code; which one retail's headers had cannot be read from the bytes of this function other than through this one site.

## Verified
- RELOCATION_MATCH PASS non-strict and strict (vland --recheck-landed, table = worktree + the add); pk_all 4 EQ, no NEQ; purity genuine.
- ppid: 441 landed includers of the two headers preprocess identically; no landed file defines either macro.
- The c2 measurements above (symbol numbers, roles and load order per site for each variant listed).
- FableWin 0x02CDD710 has exactly the five ASSERTs, the locals and the statement order the row has (disassembly; no extra named local).

## Inferred
- The header-variant choice is FITTED to the one site; it is not evidence about retail's CArray / GetFrame source text. FableWin's
  GetFrame calls TouchFrame (the opt-in's own note) and FableWin's CArray indexer 0x01D2F450 carries a bounds ASSERT.
- `CRGBFloatColour(0, 0, 0, 1)` for the second constant (retail stores 0, 0, 0, 1.0 at 0x00BE7651; FableWin passes
  `CRGBFloatColour(Parent->PeekMap()->PeekDebugColour())` and retail's map has no DebugColour).
- The naming move of 0x00A0AB50 (unmeasured -> agree_pdb) is read from tools/nstat.py, not from a tracker run. The landed 0x00A0AB50 row
  models the class locally and has no `// Leaf:` line; if its object emits another spelling the tracker may read a split (NAME_FIXES lead).

## Test gap
The SeaTexture fallback (a patch without a texture: the CGraphicInfoFrame::GetFrame expansion and the two WRAP setters) is not exercised by
the test; it needs a laid-out CGraphicDataBank / CFrameData. Its bytes are covered by the grade.

## Landing
Header-only dependency on main's current engine/CEngineLandscapeRenderer.h and engine/CRenderManagerCore.h. Agent FIX8 runs in parallel on
0x00BE7D70 / 0x00BF4570: if one of its runs ships either header, merge the blocks (both add-only).
