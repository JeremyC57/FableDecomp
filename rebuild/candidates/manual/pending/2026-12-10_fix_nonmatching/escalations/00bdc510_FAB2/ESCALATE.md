# ESCALATE 0x00BDC510 CEngineLandscapeMap::UpdateForeground (FAB2, 2026-12-10): still one hunk, unmatched

Verdict: not matched. Not proven unmatchable. `00bdc510_nearmatch.cpp` grades DIFFER(1134v1134) against the true 1134-byte extent
(q.py QLEN=1134), every instruction equal except the new[] count at 0x00BDC6F7:
retail `mov edi,[esi+10h] ; imul edi,[esi+0Ch]`, built `mov edi,[esi+0Ch] ; imul edi,[esi+10h]`.
The row is retail_asm already (the shared GF_SSE_BOX_DISTANCE_SQUARED helper, as the landed siblings); nothing else in it is asm.
FAB2 grades on this row: 5 (baseline, the GFLimit body, the get() opt-in, this file, FIX7's f1 as a check). c2 probes (no grade): 19.

## What the two instructions depend on (measured in c2.dll 13.10.3077, FIX7's kit + tnum.py here)
- The two operands are loads through two address temporaries: kind-15 temp index 70 = &PatchGridHeight, 71 = &PatchGridWidth
  (tnum.py: 70 is the one the `y <` loop bounds use, 71 the `x <` bounds and the index stride). Both are numbered at the read-size
  statement, Height first, whatever the source order of the product (four permutations of `W * H * GetFileHeaderSize()` measured: same temps, same keys).
- c2 loads first the operand whose temp index is larger mod 4. Built: Height 70 (2), Width 71 (3) -> Width first. Retail needs
  Height's index mod 4 above Width's: the pair at (71, 72), (75, 76) or (67, 68).
  The requirement is the inequality (Height's index mod 4 above Width's); a gap between the two temps would also do.
- Check of the target (one grade of FIX7's f1, index 71): all seven `imul` sites of the function then have retail's operand forms
  (0x00BDC698, 0x00BDC6FA, 0x00BDC74D, the two header-loop strides, the two update-loop strides); f1's other hunks are the hoisted
  settings address. So a uniform shift of one is consistent with every product in retail. Verified for the products only.
- The index counts the kind-15 temporaries made for the LIVE code before the read-size statement (70 of them). Code that the front
  end or the optimizer deletes never gets one. Measured at 70, all code-identical: the lane's dead-arm ASSERT (FIX7); a live
  `if (MemoryFreeingLocked) { }`; `(void)MemoryFreeingLocked;`; an unused `bool` local reading the member; an empty inline function
  taking the assert condition, at the top and at the `!IsDynamic` place, alone and together; `PatchTree != 0`; `Patches == 0 &&
  MapFileEntry.get() != 0`; `!LoadingPatches.get()`; a pointer instead of the camera_pos reference.
- So every spelling that leaves the bytes before 0x00BDC695 unchanged leaves the index at 70, and FIX7's two spellings that reach 71
  do it by adding live code (20+ and 40+ hunks). Within what was measured, the index and the bytes before the read-size statement
  move together; retail has our bytes there and an index that is 1 (mod 4) higher. That contradiction is the open question.

## FableWin shapes found (new, both byte-neutral here)
- `CCountedPointer<T>::get()` calls `Get()` in the debug build (0x02CCFB70 -> 0x02CCFA10). A default-off opt-in for it
  (`T* get() const { return Get(); }`) gives the same bytes and the same index 70. Not handed back.
- `C3DBoundingBox::CalcShortestDistanceToPointSquared` (FableWin 0x02CD3120) is: `if (GEnableSIMD) { ASSERT(..); <SSE block>; return
  result; } else { C3DVector closest(point); GFLimit(closest.X, MinCoord.X, MaxCoord.X); (Y, Z the same); return (point -
  closest).GetSquaredMagnitude(); }` with `??$GFLimit@MMM@@YIXAAMABM1@Z` (0x01A6F480, engine/GFLimit.h has this body).
  The near match here uses that form: same bytes as the hand-expanded clamp, same index 70.

## Not tried
- Finding which c2 routine allocates the kind-15 temporaries and for which IL nodes (the allocation log shows 4 per `if`, 2 per
  store, 1 per reference initialiser, and operand-kind entries after each `if`). Knowing the node kinds would say what a 71st
  temporary can be. This is c2 reverse engineering, not source spelling.
- The header inline bodies of PeekCameraPos / GetSettings / GFSqr / C3DVector operator- / GetSquaredMagnitude beyond FIX7's two
  operator- opt-ins.

## If it ever lands
Table work as FIX5's ESCALATE lists; the `?DAT_01436ea8@@3PAEA 01436ea8` delete (witness 00bdc510); catalog length 1131 -> 1134
(REBOUNDS line: `00bdc510	1131	1134	python tools/decomp_pipeline/rebound_landed.py 00bdc510 1134 "bounds: body runs to its ret at 0x00BDC97D (pop ebx / add esp,3Ch / ret), int3 padding follows" --write`).
