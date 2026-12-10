# ESCALATE 0x00BDC510 CEngineLandscapeMap::UpdateForeground (FIX7, 2026-12-10): unmatched within budget

Verdict: unmatched within budget (FIX5 + FIX6 + FIX7). Not proven unmatchable. Source = FIX6's near match, unchanged
(`00bdc510_nearmatch.cpp`); DIFFER(1134v1134) against the true 1134-byte extent (q.py QLEN=1134). The single defect is unchanged:
0x00BDC6F7 new[] count, retail `mov edi,[esi+0x10] ; imul edi,[esi+0xc]`, ours `mov edi,[esi+0xc] ; imul edi,[esi+0x10]`.
FIX7 grades: 3 of the 15 cap (baseline, f1, l6). Diagnostic c2 probes (no grade, about 15 s each): about 45.

## What the c2 trace shows (measured, c2.dll 13.10.3077, kit of GOTCHAS line 466 adapted: tools here)
- `meas.sh` (dump2 IL at the lowering loop + `mulk.py`) prints the new[] count product (the only `ty=2004` mul tuple). Its two operands are
  IND nodes over two kind-15 temporaries that both hold `this`: W = IND(temp #0x247), H = IND(temp #0x246) (W/H identified by the
  loop-bound compares `x < W` / `y < H` that reuse the same temps). Their sort keys are
  W 0xC008, H 0x8008, i.e. `((temp# << 6) << 8) + 8` truncated to 16 bits = `(temp# mod 4) << 14 | 8`. c2 sorts descending, so the
  operand whose base temp has the larger `temp# mod 4` is loaded first. Retail needs H's base temp to have the larger residue.
- `symlog2.py` + `k15lines.py` (every kind-15 allocation with the IL tuple and line from stack slot 5): the two base temps are not
  made at the new[] statement. They are made at the read-size statement (`long size = W * H * GetFileHeaderSize();`, two `0x278` tuples
  at that line) and reused by CSE at new[] and in all four loops. The kind-15 pool is strictly sequential within the function (numbers
  0x200.. with no reuse); 70 kind-15 temps come before them: lines MemoryFreeingLocked = true (2), camera_pos (1), if (PatchTree) (4),
  the distance test with the inlined x87 CalcShortestDistanceToPointSquared (47), each of the three `if` tests before the read (4 each).
- Changing that count moves the block base by 32 (other pools take blocks from the shared counter) or the in-block index. Only the
  index matters (mod 4).

## Variants measured (kind-15 index of the first base temp, i.e. temps made before the read-size statement)
Index 70 (H #x6 residue 2, W #x7 residue 3 -> W loaded first; base and every code-neutral variant): size local removed; camera_pos
inlined; `const C3DVector&` moved into the if; nested `if (!Patches) { if (MapFileEntry.get())`; `!Patches` / `== 0` spellings;
`PatchesFilePointer == 0`; `GetFileHeaderSize() * W * H`; `PatchTree && dist < fade` merged; a `dist_sq` local (before or after a
settings / renderer / fade_end local); a `fade_end` or `fade_end_sq` float local; a `const C3DBoundingBox& box` local;
`IsFinished() == false`; a `CBankFileAsyncData* data` local for the stream; both FableWin release ASSERT dead arms
(fable_assert.h FABLE_RETAIL_ASSERT_DEAD_ARM: `!MemoryFreeingLocked` at the top, `!IsDynamic` after `!Patches`, the FableWin
0x02CC7885 / 0x02CC79C0 checks) alone and together; PeekBoundingBox as a member access instead of the cast stub (three forms);
distance body: `C3DVector delta` local, `else` wrap, `float result` hoisted or named, `closest = point` copy-init; C3DVector operator-
opt-ins INITIALISE_SUB and SUBTRACT_NAMED_RESULT (both only move the block base by 32).
Index 71 (H #x7 residue 3, W #x8 residue 0 -> H loaded first = retail's new[] order, verified in the built bytes):
- f1: a `const CLandscapeSettings& settings = GPLandscapeRenderer->GetSettings();` local before the distance test (graded: the new[]
  site matches, but the settings address `add edi,0x608` is hoisted to the top: 20+ hunks);
- l6: `C3DVector closest; closest = point;` in the distance body (graded: the x87 clamp code changes: frame 0x30 v 0x3c, 40+ hunks).

## Reading
The target is now known: retail's first base temp has kind-15 index 3 mod 4 (71, 67, 75, ...): one more (or three fewer) kind-15
temps before the read-size statement than our text makes, with the same code. Both spellings found that add one change the code, so
neither is retail's. Every code-neutral spelling tried keeps 70. The missing temp lies in something before line 181 that emits no
code and that no evidence names (a header inline body is the likeliest place: PeekCameraPos, GetSettings, PeekBoundingBox, GFSqr,
C3DVector copy / subtract / GetSquaredMagnitude). Not attempted: a header-level search over those inline bodies (each is a shared
header used by many landed rows) and decoding why index 70 makes H first at the read-size statement.

## Table work if it ever lands
As FIX5's ESCALATE_00bdc510/ESCALATE.md lists (CEngineLandscapePatch ??_U / Initialise / ctor / LoadHeader / UpdateForeground bindings, the
`?DAT_01436ea8@@3PAEA 01436ea8` delete with witness 00bdc510, the catalog length 1131 -> 1134).
