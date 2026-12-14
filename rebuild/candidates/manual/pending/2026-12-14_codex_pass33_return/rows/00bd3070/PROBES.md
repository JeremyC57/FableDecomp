# Final local build

The selected C++ matches all 11,288 bytes after rebinding 343 fields. See [the integration report](../../owner-checks/render63/README.md) for the exact shader and parent access changes, owner requirements, compiler controls and the unoptimized driver-first counterexample. The earlier notes below describe superseded builds.

# Animated mesh renderer

The original 11288-byte candidate had 32 differing non-field bytes. Ten bookmark
updates use equivalent register pairs in the opposite order, and two
texture references have the base and index swapped. The three error paths
in FableWin were tested as release assertion arms, including typed string
temporaries. They changed the frame or code size. Returning at the bad mode
changed the body to 11320 bytes. No such change was selected.

Keeping the four texture helper definitions visible gives the compiler
escape information. Declarations alone gave 11384 bytes. Ordinary inline
definitions preserve the primary and make all four helpers selectable.
The new copies match 00BA9360, 00BA95D0, 00BA9830 and 00BA9A70. The default
C3DVector magnitude body now agrees with 00C25970. The shader path packs
the RGB channels before alpha in a local PackTextureFactor helper. This
descriptive helper has no external retail target and no callers after
expansion. It avoids an unequal copy of the registered CRGBFloatColour
member at 00429880. Direct packing in SetTextureFactor gave 11160 bytes.
There are no extra strong definitions and no NEQ in the branch copy report.

The 7168 linked cases exercise the seven pass types, the texture mode in
the combined pass, alpha and stencil flags, both vertex transform paths,
occlusion, bump-dependent depth stage, bones, indexed block delivery and
device cleanup. Additional material modes, decals and loading failures
remain outside this fixture's coverage. Keep this row open.

The last switch field ends at 00BD5C88. Eight alignment bytes precede the following prologue. The four env_factor debug locals have C4DVector type. Retaining all four as explicit vector objects raised the difference from 32 to 40, with no change to the ten mismatching bookmark tests. Stage-loop spellings, stage types and parent access through the mesh or the subprimitive did not close the remaining differences. The 343 field offsets remain usable as comparison sites on the retained build, pending a full byte match.

## Further renderer checks

Compiler tracing isolated 38 bookmark tests in the emitted body and
39 inlined SetRenderState calls before lowering. The discrepant groups
include five consecutive tests in the blend setup and three consecutive
tests in the later material path. The original 32 non-field bytes comprised ten
three-byte changes to test and merge operand order and two indexed
address bytes. None of the three error arms has been invented to mask
a difference. Additional diagnostics changed local numbering, manager
access, the helper visibility and the handling of the dirty flag. They
either retained those differences or introduced others. No diagnostic
variables, compiler instrumentation or output edits belong in the row.

## Revised local candidate

Three of 11288 bytes remain different, at +2695, +26A4 and +26AA (hex).
All three exchange the base and index registers at scale one in the
texture stage loop. All 38 bookmark operations now agree. The function
has 343 COFF fields. Keep this comparison open pending full equality.

The local header opt-in passes bool directly to unsigned render states,
uses 15 times the flag for the four-channel mask and clamps the number
of lights the same way as the adjacent shader setup. The vector map
lookup returns end on either invalid condition before returning the
iterator. Literal pixel shader selections read the same shared data
members as the inline accessors. No new external names are required.
The real translation unit and its /Od driver were rebuilt. All 7168
runtime cases passed. All 209 copy comparisons reported no unequal
bodies. The alternative with a local texture handle agrees on indexed
accesses but reverses the operands of an earlier bookmark update.

## Alpha mask argument correction

FableWin module 905, 02E74030, gives the argument records stage (+8),
mask_objects_outside_mask (+12) and filter (+16). Only the last bool
controls DisableTextureFiltering. UV clamping is unconditional. The three
debug calls in module 904, at +9FE, +B26 and +C53 in 02E7E830, pass
MaskObjectsOutsideAlphaMask and FilterMask in that order, at stages 1, 1
and 2. Replaced the previous filter/clamp parameter names and the constant
true argument in the local opt-in. The remaining two sites retain the
expanded operations. Calling the shared helper at all three sites in
this build gives 25 differences. The corrected first call preserves
the 11288-byte body and the three indexed addressing differences.
The standalone fixture passed 7168 cases. See WORLD_AND_SHADOW.md for
the separately proved name corrections and remaining warning.

The outline paths now use CIVCountedPointer<CEngineMeshEffect>::operator*
and a reference downcast. FableWin 02E7E830 calls operator* at +1092,
+112D, +1206, +1389 and +1423. The earlier stencil argument still uses
Get at +1B6. A separately named effect reference in all five arms changed
eight additional non-relocation bytes. Keeping the direct expressions in
four arms preserves the best body. The branch copy check now has 14
mapped equal copies and 196 unmapped ones. All 32 combinations of stage
0 through 7 and both bool arguments passed the new direct helper test.
It checks UV, minification, magnification and mip states on every stage.
The 7168 existing renderer cases continue to pass.

## Loop scopes

Replaced the old for-scope workarounds with ordinary compound statements for
the two c_stage lifetimes and a direct loop for c_overlay. VC7.1 generated
the same 11,288 bytes and 343 relocation fields. The one changed compiler
label resolves to the same internal offset. All emitted functions agree
after normalizing internal labels. The three differences at 2695, 26a4 and
26aa remain. The separate fixture still passes 7,168 mesh paths and all 32
mask combinations.

## Extended fixture

The current separate /Od driver runs 13,824 renderer calls plus 32 direct
mask combinations. This supersedes the earlier coverage figures. All three
executables passed, including both link orders with the 151-byte world
transform owner at 00a0b140. The new cases do not change the production
object, its 343 relocation fields or its three remaining mismatches.

| Calls | Coverage |
|---:|---|
| 7,168 | Seven render passes, transforms, bones, alpha and stencil flags, occlusion |
| 3,840 | 256 per combined mode, all 15 modes including 2D masks, bump, spot, environment, untextured and shadow |
| 256 | Missing diffuse graphic with both blocking settings, cleanup without draw, stream selection or occlusion start |
| 2,560 | Ten decal cases covering a missing key, zero alpha, beyond range, failed load, zero through two overlays, intermediate fade and both fade boundaries |

The device checks opaque texture identities on attachment and removal in
stage order, including the duplicated mask at stages 2 and 3 for 2D bump.
The 2D environment path uses diffuse, mask and reflection in that order.
A negative driver with only two expected stages stopped at case 10496.
Shadow setup checks the target transform, receiving stage and pack indices.
The test checks the selected shader for every combined mode. Decal tests
exercise the subject's map lookup and fading, with synthetic composed and
overlay texture providers. The temporary overlay list uses its own allocator
and the subject frees it. Attached device, resource, lighting and shader
services are still test doubles. No live graphics device or file loading
is exercised. C4146 in the shared enum header and LNK4078 remain.

## Texture and stream follow-up

Using a local texture shifted all three remaining differences from the
stage loop to the earlier blend operation. Binding the blend state and
its table selection to local references or values did not fix the pair.
The direct stream-reset variants of FlushRender combined with local
texture and stage-count handling gave at least five differences in the
49 additional compiler comparisons. None displaced the saved three-byte
case. These diagnostic comparisons do not replace the row's strict grade.
