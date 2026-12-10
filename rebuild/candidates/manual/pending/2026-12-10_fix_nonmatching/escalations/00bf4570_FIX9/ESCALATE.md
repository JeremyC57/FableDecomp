# ESCALATE 0x00BF4570 CEngineLandscapePatch::RenderForeground (FIX9, follows FIX8)

Leaf `?RenderForeground@CEngineLandscapePatch@@QAEXXZ` (Ego_r 00a39260, FableWin 02dfa0a0). True extent 4880 (REBOUNDS.tsv).

| | grade | masked hunks (hds MS=1) | real regions |
|---|---|---|---|
| landed head | DIFFER(316v4431) | n/a | whole function |
| FIX8 best (g6) | DIFFER(4896v4880) | 43 | capture block, loop roles, switch cases, stack slots |
| **FIX9 best (g1, rows/00bf4570.cpp)** | **DIFFER(4896v4880)** | **15** | **1 site + its pad** |

The headline size is the same as FIX8's, but the content is not. Everything after 0xBF45BC matches, apart from alignment
padding. The remaining 16 bytes are 11 bytes at the capture block plus 5 bytes of alignment pad.

## What FIX9 fixed (verified by local probe, then confirmed by g1)
1. **Loop register roles (FIX8 hunks 8-10, 31-39, and the stack-slot offsets).** The fix is to initialise `current_render_mode`
   just before `SetAlphaBlendEnable(true)`. Retail then shows `mov ebx,[esp+14h] ; cmp ebx,ebp` at 0x00BF4E6F and 0x00BF5648, with
   frame 0x2F0. Moving only the declaration changes nothing. The position of the initialiser in the IL is what matters.
   **FITTED, RN-FIX9-1:** FableWin stores the 0 after SetAlphaBlendEnable. The store is code-neutral.
2. **Switch case registers (cases 5,4,3,1).** The fix is to pass `light_list->LightCount` (the Ego_r.pdb member) to the five
   Get*VertexShader calls. A bitmask sweep shows case 2 is neutral.
   **FITTED, RN-FIX9-2:** FableWin calls the inline `GetCount()`. I tried GetCount() as forceinline, with an explicit cast, and
   out of class; none of those helped.
3. **Fidelity, code-neutral (identical bytes).** `if (!ForegroundCanDraw)` reads the bit directly, as FableWin 0x02DFA0D4 does
   with no call. The dead assert is now `TexturesLoaded && ForegroundNeeded` (FableWin 0x02DFA0F2/0x02DFA105). FIX8 had
   `!TexturesLoaded || ForegroundNeeded`.

Both fitted departures may be artefacts of the capture block, which is still unfused. If a later form fuses it, re-fit both
in FableWin order first.

## What is left: 0xBF45A0 (evidence/HUNKS_g1.txt, mnemonics only)
- Retail: `inc dword ptr [ecx] ; shl dword ptr [eax+2814h],1 ; mov bl,[VertexShadersEnabled] ; cmp bl,1`.
- Built: `mov edx,[eax+2814h] ; mov esi,[ecx] ; inc esi ; shl edx,1 ; mov [ecx],esi ; mov [eax+2814h],edx ; mov al,[..] ; cmp al,1 ; mov bl,al`.

These are two independent defects:
- (a) Neither read-modify-write is fused.
- (b) The CScopedShadersEnable old-vertex flag is loaded through al instead of straight into bl. c2prio shows OldVertexEnable
  (local 62) split into eax #17 and ebx #16.

**Evidence that this is a property of the source form, not allocator noise:** Ego_r 0x00A39260 is a second release build of the
same function. It also has both RMWs fused and a direct `mov bl,[..]`, with a different order: shl before `add [..],ebp`.

### Probes, all local compiles (no grades) unless noted
- **StartCaptureBlock spellings in the CRenderStateManager.h overlay** (~13 variants), no change to the site:
  - `StateStackSize++`, `+= 1`, `= x + 1`, `<<= 1` vs `= x << 1`;
  - order swaps;
  - a pointer-slot form;
  - FableWin's two ASSERTSZ as dead arms (`StateStackSize>=0 && StateStackSize<STATE_STACK_SIZE`; `CurrentBookmarkMask<(1<<31)`,
    lib_render_state_manager_inline.hpp lines 93/99, read from FableWin 0x018B1FA0), before, between, or both.
- **The only movers were `CurrentBookmarkMask *= 2` (hv3) and increment-before-store (hv8).** Each fused exactly one of the two
  RMWs and built to 4880, but disturbed 20+ regions elsewhere.
  - It looks like mutual blocking: when one RMW cannot fuse, the other does. That points at the scheduling or ordering of the
    block, not at the spelling of either statement.
  - Crossed with bodies b0/b2/b4, no cell gives both RMWs fused, and no cell gives a direct `mov bl`.
  - hv3 has no source evidence. hv8 contradicts FableWin's store-then-increment order. Both are diagnostics only.
- **CRenderStateScopedCaptureBlock as a standalone class** (FableWin ??0 0x018B1C40 / ??1 0x018B1DF0 call StartCaptureBlock /
  RestoreCaptureBlock on the static directly, with no base constructor and no Open). Tried with and without the dead asserts:
  no change. The worktree header's default (non-INLINE) path already has this shape.
- **Earlier probes (FIX8 and FIX9):** CRENDERSTATECAPTUREBLOCK_INLINE / SCOPED_FORCEINLINE / neither, CAPTURE_STORE_SEQUENCE
  on/off, ORIGINAL_METHOD_ORDER, SCOPEDSHADERSENABLE_FORCEINLINE, each single define of the 81 dropped, declaration moves, and
  extra scopes. No change.
- **Minimal TUs.** Capture + call-result branch + work after it splits. Capture alone, capture + member-test branch, and capture +
  call with no branch all fuse.
- **Whole-function control (new):**
  - The landed 0x00B54890 CEngineWeatherRenderer::RenderRain compiles locally to retail's mnemonic sequence (428/428). That
    includes `lea ecx,[eax+2808h] ; ... ; inc dword ptr [ecx] ; shl dword ptr [eax+2814h],1`.
  - The same TU with its body cut to `capture; if (!f()) return; g(this);` **splits**.
  - So fusion depends on the rest of the function body (register pressure and scheduling), not on the capture headers.
  - Inferred: the capture site in RenderForeground needs some change elsewhere in the 4.8 KB body, possibly the same change that
    makes RN-FIX9-1/2 unnecessary.

### Suggested next steps
- Use c2dbg to trace where RenderRain's local temp assignment differs from its cut-down form.
- Morph RenderRain's body toward RenderForeground one feature at a time, to find what keeps the RMW fused.

Grades: 3 of 43 (evidence/GRADES.log).
