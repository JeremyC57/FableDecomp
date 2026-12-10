# r1_lbp_load (agent FIX8): 0x00BE7D70 CLandscapeBackgroundPatch::Load

HEAD DIFFER(1437v2983) (strict LEAF_MISMATCH) -> **RELOCATION_MATCH, test PASS, non-strict and strict**, on the cataloged 2983-byte extent.
Written in plain C++: no `__asm`, intrinsic, `volatile`, compiler flag or bare `__forceinline`.

Base: wt_BEH69 (main 3baf5a8b85). Leaf `?Load@CLandscapeBackgroundPatch@@QAE_NAAVCDataInputStream@@MM@Z`. That is Ego_r.pdb, FableWin.pdb and the landed
spelling, already bound to 0x00BE7D70.

## What changed
- `rows/00be7d70.cpp`: a full rewrite over the shared headers, in FableWin.pdb statement order (0x02CDF860), with the FableWin local names.
  - FableWin's debug `ASSERT(!WaterSubPatch)` (0x02CDFE1A..0x02CDFEF7) is dropped, as release does.
  - Both loops use the `if (0) ; else for` scope idiom that FableWin shows at 0x02CDFB5B and 0x02CDFDC1.
  - `CEngineLandscapeMap` has no shared header outside `_quarantine/`, so it is modelled locally from the Ego_r layout (RN-FIX1-1 option a). That model is
    PatchTree, Patches, the grid size, Map at +0x14, and the accessor `PeekEngineMap` (FableWin 02cb1290, one PDB).
  - The water-Load argument block uses the FableWin `PeekWorldX/Y` shape, `Parent->PeekMap()->PeekEngineMap()->PeekWorldX()` on a `const CEngineMap*`.
    Spelling it through `Map` directly reloads +0x14 twice and grades DIFFER(2986v2983).
  - The row no longer includes `candidates/landscape_background_patch_load_compiled.h`. Only the old row included it, so it is orphaned and left in place.
- `tests/00be7d70_test.cpp`: a new behaviour test compiled from the row itself. Its 9 cases are:
  - a full patch;
  - water-only, with every read on the overflow path;
  - best-alpha with the shared IB;
  - five failures: texture, VB, IB, edge strip 3, water `new`;
  - water Load failure.

  The PassPattern is `LANDSCAPE_BACKGROUND_PATCH_LOAD_TEST PASS`. A negative control with one expected value broken FAILs.
- `HEADERS/engine/` adds two add-only, default-off opt-ins. The rest of each file is the worktree copy.
  - `CEngineLandscapeMemoryManager.h` + `FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER_ALLOCATETEXTURE`: the PDB-spelt
    `AllocateTexture(CMovableResource*, const C2DExtentsI&, long, const CPixelFormat&, unsigned long, bool)` (Ego_r 009c2da0, FableWin 02cb7240; retail 0x00BDA470).
  - `CEngineWaterBackgroundSubPatch.h` + `FABLE_RETAIL_CENGINEWATERBACKGROUNDSUBPATCH_NEW`: `static void* __fastcall operator new(unsigned int, CMovableResource*)`
    (Ego_r 00a4b8a0, FableWin 02e04ef0; retail 0x00BFD160, the landed self row's leaf).
  - FIX7's two opt-ins are **not** reused.
- `TABLE_CHANGES.tsv`: 6 `add` lines, all witness 0x00BE7D70. Each call site was checked in the retail disassembly:

  | Callee | Retail address | Call site |
  |---|---|---|
  | AllocateTexture | 0x00BDA470 | 0x00BE81DE |
  | CTexture::LoadFromDataStreamToPreallocatedSurface | 0x009FB750 | 0x00BE81F4 |
  | water `operator new` | 0x00BFD160 | 0x00BE8885 |
  | water ctor | 0x00BFD420 | 0x00BE889A |
  | water Load | 0x00BFD7C0 | 0x00BE88FE |
  | CPatchTesselationEdgeStrip::Load | 0x00BFC600 | 0x00BE8814 |

  None of them is in reloc_bindings.tsv or in any pending w23 TABLE_CHANGES. The row grades RELOCATION_MATCH both with and without them. They turn the
  calls into checked witness pairs.

## What made it match
- **Readers.** The inline CDataInputStream readers (`..._ORIGINAL_READ_SCOPE`) and the out-of-line `CArray<unsigned char>(n)` (0x00514E20) are used.
- **STLport define set.** It is the water Load row's: the vector<unsigned char> resize / erase owner opt-ins, PASS29 / PASS22.
- **`FABLE_RETAIL_GAMEOBJECT_VECTOR_POD_GROW`.** The water row gets retail's `__fastcall std::__copy_trivial` (0x00405BA0) from /Gr. This non-/Gr TU gets it only from
  this define's inline FABLE_FASTCALL helper.
  - Without it, the pick-any erase copy at 0x00485B18 reads NEQ 34 v 30. That would be a hold at landing.
  - With it, all 4 table-address copies are EQ.
  - It compiles with a harmless C4666 warning.
- **Accessor shape.** See the PeekWorldX/Y item above.

## Landing
- **Order:** independent of the other w23 runs. No other pending run ships either header.
- **Steps:** row, test, the 2 headers, the 6 table adds, then `relabel.tsv` (0x00BFD160's propagated manifest label is `std::_Cons_val<...>`).
- **NAME_FIXES.tsv:** respell the landed self row 0x00BDA470 to the PDB spelling, CMovableResource* owner, not `unsigned long`. It can opt into this run's header block.
  This run does not touch that row. Its add binds the PDB spelling, which the landed row does not emit today, so the add is the name the table should carry.
- **EXPECTED_MOVES:** 00bda470 and 00bfd160 go from unmeasured to agree_pdb (nstat.py on table copies).
- 0x00BE7D70 is in no T3_PORT_QUEUE line. There is no catalog change, no descriptive name and no T3 pull.

## Inferred (not proven)
- That the retail source used the `for` macro: FableWin shows only the debug prefix.
- That the retail source called `PeekEngineMap()` / `PeekWorldX()` rather than an equivalent const path. The match and FableWin's inlined calls point to it.
- That retail's TU reached `__copy_trivial` as fastcall the way POD_GROW spells it. The bytes and the pk EQ agree; the TU's real include chain is unknown.
- Naming moves come from nstat.py on table copies, not from the tracker.

## Verified
- Grades, test, pk, pairs, purity and ppid are in evidence/GATES.txt.
- The cited call sites were checked against the Fable.exe disassembly (x/r_load.txt in the agent dir).
- The FableWin addresses were checked against x/fw_load.txt.
- The PDB spellings were checked against egor_pdb_names.tsv and fablewin_pdb_names.tsv.
