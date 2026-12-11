# 00BF4570 CEngineLandscapePatch::RenderForeground

| Probe | VC7.1 result | Instruction evidence |
|---|---:|---|
| Packet FIX9 and private typed map without the ClipPatch body | 4896/4880 | The writes at +0x30 split into loads, arithmetic and stores. The old vertex-shader flag is copied through AL. |
| Normal for loop, loop update expression, while loop, visible-patch outer block | 4896 | The capture sequence stays split. |
| Move the rendering body under a successful ClipPatch condition | 4800 | Removes the editor's distinct early destructor exit. |
| Expose ClipPatch in the shared patch class using the camera's existing box clipper | 4880 | Plain inline and noinline probes both retain a 140-byte out-of-line call. Retail's two memory updates and BL load appear together. |
| Camera wrapper with the editor's current_render_mode and GetCount sites | 4880 | The capture block matches, while the loop register roles and four switch arms differ. |
| Restore the two recorded FIX9 inferences and the scalar dot grouping | 4880 | All 177 relocation-masked operands pass, all bytes outside them match. |
| Plain distance and FlushRender helper bodies together | 4456 | VC7.1 calls both helpers. Plain distance only gives 4560. Plain flush only gives 4776. |
| Compare the emitted shadow-clip copy to its landed self at 00B9C2E0 | 496/494 with Z squared first | The leaf matches, but the copy inserts an x87 stack pop after the squared sum. |
| Accumulate the squared sum one statement per component | 494/494 for the copy | The foreground leaf differs. |
| Group X squared and Z squared in one expression, then add Y squared | 4880/4880, 494/494 and 140/140 | The leaf, standalone shadow clip and ClipPatch all match. Calling the vector GetSquaredMagnitude accessor yields 62 leaf byte differences. |

The leaf calls ClipPatch at 00BF45DA. The 29-byte FableWin implementation at 02DF94E0 passes BoundingBox to GPCamera's one-argument ClipWorldSpaceBoundingBox. The Ego_d object places ClipPatch before RenderForeground. The 140-byte VC7.1 copy matches its full retail owner at 00BF3860, including four verified relocations.

Retail code ends with the return at 00BF586B. Five 4-byte switch entries occupy 00BF586C through 00BF587F. The exclusive end is 00BF5880, 4880 bytes from the start. The previous catalog length was 4431.

The leaf expands two established retail-assembly helpers. They are declared on the source, including the second site's x87 rounding instruction at 00BF4EA1. The five new header changes are recorded in HEADER_PATCHES.json. The existing landscape shader, lighting and maximum-light accessors come from the combined pass32 patch set.

RELOCATIONS.tsv records every leaf operand and the first ten mapped copies. RELOCATIONS_EXTENDED.tsv additionally uses the full spelling tables and the corrected 0041C260 owner. All eighteen address-mapped inline copies now match after full relocation. The leaf matches all 4880 bytes with 177 operands individually verified. No vftable was emitted. The authoritative 00BE6F70 neighbor rebuilt on the final combined tree to 2654/2654 with all 71 relocation masks (NEIGHBOUR.tsv).

The fixture builds at /Od /W3 without /EHsc. Both the standalone source and a separately compiled /O2 object print 00bf4570_TEST PASS. The release function can select four of the enum's five shader paths. Its switch also contains the spot-light-only arm, but none of the branches constructing its two render-mode values assign that mode. All five switch targets are pinned by the COFF operand audit.

The name for the leaf is unchanged. NEW_NAMES.tsv records the twelve FIX9 bindings after direct rechecking against the original PDB public/procedure sets, including all four map transform/index tables. No vtable or new descriptive name is required.

## Final original helper restoration

The scalar fallback follows the original FableWin calls at 02CD32C1..02CD3314. It copies the point, applies three GFLimit calls, subtracts the closest position and calls GetSquaredMagnitude. The independently emitted distance owner at 00B49810 now matches 282/282. In the shadow clipper FableWin 02DFB264..02DFB2A2 uses GFSqr for the sphere radius and obtains both box corners once. At 02DFB2DA..02DFB2EC it directly indexes ClipPlanes[i], calls GetNormal and copy-constructs the local normal. Writing the copy through the separately named plane reference instead left three bytes in SetTextureUVModeU's bookmark operands. The direct indexing source restores those bytes and the 494-byte 00B9C2E0 shadow clipper. The historical scalar-expression inference in the earlier trial no longer appears in the final leaf.

The release object SHA-256 is c5981d1aa5a67f2abbf16eefe04d68ed840043aad7d10b8c3885a70ea1dc5729. The real VC7.1 build, link, runtime and native operand logs are in this row folder. The 0041C260 same-pass const-member correction has its own native fixture and six verified mapped copies in respell/0041c260.

The landed caller CEngineLandscapeMap::RenderForeground at 00BDC2D0 recompiled to 237/237 with five relocation masks. Its call operand at 00BDC3A5 names CEngineLandscapePatch::RenderForeground and resolves to 00BF4570 (CALLER.tsv).
