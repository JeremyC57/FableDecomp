# ESCALATE 0x00BF4570 CEngineLandscapePatch::RenderForeground

Leaf `?RenderForeground@CEngineLandscapePatch@@QAEXXZ` (Ego_r 00a39260, FableWin 02dfa0a0). Landed head: DIFFER(316v4431).
Closest form: `rows/00bf4570.cpp`. It grades **DIFFER(4896v4880)** at the true extent (g6).
Hunk counts depend on the masking:
- `hds.py MS=1` (also masks [esp+N]): 43 hunks, about 15 of them mask artifacts (listed below).
- `hd.py` (absolute operands masked, stack offsets kept): 31 hunks.
So stack-slot offsets also differ in places, e.g. the f5 `this` spill at [esp+0x2c] vs retail [esp+0x28]. That is a fourth remaining item,
tied to the loop register roles.
Grades used: 7 of 50 (g1..g7, `evidence/GRADES.log`). **Stopped early because of agent context, not because the budget ran out.**
The row is not proven unmatchable. The lead is probe l2 (below).

## Extent (REBOUNDS.tsv): 4431 -> 4880
Code runs 0xBF4570..ret 0xBF586B. A 5-entry switch jump table sits at 0xBF586C..0xBF587F (read by `jmp [eax*4+0xBF586C]` at 0xBF4F18).
The next function starts at 0xBF5880. The catalog length 4431 stops mid-body. Grade with `QLEN=4880` until the rebound lands.

## What matches (verified by grade)
- Call sequence and statement order follow FableWin (g6 has no call insert or delete hunk).
- Prologue, the ClipPatch-fail double epilogue and the shader-restore tails all match. This needed the unreachable default
  (ruling RN-FIX8-1, below).
- Shadow / spot block, UV table, render states, switch layout (cases 5,4,3,1,2, no range check), mapping-direction block,
  bump block, GetFrame/Attach/Select/PrepareForRender/Draw, the flush tail.
- The distance-sum x87 in the inlined `C3DBoundingBox::CalcShortestDistanceToPointSquared` matches as `(d.Z*d.Z + d.X*d.X) + d.Y*d.Y` (g6).

## Remaining real hunks (best form g6, `evidence/HUNKS_best_g6.txt`)
1. **Capture-block start (hunk 1, +10 bytes).**
   - Retail at 0xBF45A0: `inc dword ptr [ecx] ; shl dword ptr [eax+0x2814],1 ; mov bl,[0x13BC800] ; cmp bl,1`.
   - Built: `mov edx,[eax+0x2814] ; mov esi,[ecx] ; inc esi ; shl edx,1 ; mov [ecx],esi ; mov [eax+0x2814],edx ; mov al,[..] ; cmp al,1 ; mov bl,al`.
   - Probed with no change:
     - FABLE_RETAIL_PASS22_STATE_ORIGINAL_CAPTURE_STORE_SEQUENCE on and off;
     - PASS22_RENDERSTATE_ORIGINAL_METHOD_ORDER off;
     - CRENDERSTATECAPTUREBLOCK_INLINE vs SCOPED_FORCEINLINE vs neither.
   - The fused retail form appears in 15 retail functions, all landed: 0x00499880, 0x00B507E0, 0x00B54310, 0x00B54890,
     0x00B64550, 0x00B64FA0, 0x00B65A20, 0x00B68610, 0x00B89A20, 0x00BAD2E0, 0x00BCD490, 0x00BD5C90, 0x00BD6810, 0x00BE6F70.
     That list names each hit's nearest manifest start, and all of those functions are landed. None of them has retail_parity MATCH in
     functions.tsv: the field is blank for 13 and DIFFER for 0x00BE6F70, an old candidates-header row. The 0x00B507E0 hit is 0x2EB bytes
     into CMatrix4x4::PostMultiply, which is probably a boundary artifact. So no matched copy of the idiom has been found yet; grade one of
     the 13 to find one.
   - Inferred, not proven: this is a register-allocation effect of the whole function, not a spelling of StartCaptureBlock.
2. **Loop register roles (hunks 8-10, 31-39).**
   - Retail keeps `mesh` in ebx and `current_render_mode` in ebp. ebp still holds the 0 the render-state block left there, so the
     loop test is `cmp ebx,ebp`; the bottom reloads both registers from [esp+0x10]/[esp+0x14].
   - Built swaps the two registers (`xor ebx,ebx ; test ebp,ebp`).
   - Probe l2 (current_render_mode declared just above `mesh`) gives the retail `mov ebx,[esp+0x14] ; cmp ebx,ebp`. It costs 4 bytes
     of frame (0x2F4 vs 0x2F0) and moves stack slots: g7 = DIFFER(4904v4880), 40 hunks. So it is not the closest form, but it is the
     lead for the loop.
   - Other probes without the effect: mesh declared just before the loop; all three loop states declared ahead of mesh; plain `for`
     without `if (0) ; else`.
3. **Switch case bodies (hunks 16-30).**
   - Retail evaluates `light_list->GetCount()` and pushes it before loading `GPLandscapeRenderer` into ecx (0xBF4F37..0xBF4F40), and
     uses edx/eax where built uses ecx/edx.
   - The bump case copies main_light_colour through [esp+0x48..0x54] in a different interleave.
   - Probably the same allocation pressure as items 1 and 2.
4. **Alignment pads (hunks 6, 10, 40).** Retail has `mov edi,edi` at 0xBF48FE, `jmp ; lea esp,[esp]` at 0xBF4E87 and `nop` at
   0xBF578F. These are 2/7/1-byte pads that move as the code before them changes in size. Not separate defects.

## Mask artifacts (not real)
- `mov ecx,0x13BC470` (CShaderRenderManager singleton) vs `mov ecx,0` (imm32 relocation).
- `[0x1396F6C]` vs `[sym+4]` at 0xBF4D99: the built relocation is `?D3DAlphaBlendModeTable@CRenderStateManager@@0PAKA`+4, bound to 0x01396F68 in reloc_bindings.tsv, and 0x01396F68 + 4 = 0x01396F6C (verified).
- `[eax*4+0x139C590]` etc. are the four static tables, which lack bindings (TABLE_CHANGES).
- The jump-table bytes after the ret.

## Ruling used
RN-FIX8-1 (coordinator, 2026-12-10): the switch default is
`default: FABLE_RETAIL_ASSERT(false); #ifdef _MSC_VER __assume(0); #elif defined(__GNUC__) __builtin_unreachable(); #endif`.
Retail evidence is 0x00BF4F15 `lea eax,[ebp-1] ; jmp [eax*4+0xBF586C]`, with no cmp/ja. The landed precedents are 0x00A75B70 and the
CPersistContext.h switches. The compliant form without `__assume` (g4 = DIFFER(4848v4880), 42 hunks) also breaks the
ClipPatch-fail epilogue and adds a range check.

## Next steps for whoever picks this up
- Start from l2 (current_render_mode declared above mesh) and find the declaration or usage order that also keeps the frame at 0x2F0.
- Diff a matched row from the fused-capture list above against this TU for the capture-block idiom.
- Then re-grade the case bodies.
