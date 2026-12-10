# r1_lbp_loadcomp: CLandscapeBackgroundPatch::LoadCompressed (agent FIX3)

| address | function | HEAD | new |
|---|---|---|---|
| 0x00BE8920 | CLandscapeBackgroundPatch::LoadCompressed | DIFFER(328v365) PASS | RELOCATION_MATCH PASS (ns + st) |
| 0x00BF8030 | CLandscapeBackgroundTreeNode::ProcessBackgroundLoading (callee respell) | RELOCATION_MATCH PASS | RELOCATION_MATCH PASS (ns; st HEADER_POLICY as at HEAD) |
| 0x00BF84C0 | CLandscapeBackgroundTreeNode::ProcessLoadTask (callee respell) | RELOCATION_MATCH PASS | RELOCATION_MATCH PASS (ns; st HEADER_POLICY as at HEAD) |

0x00BE8920 is re-authored on the shared headers: engine/CMemoryDataInputStream.h (inline ReadSLONG / ReadConstData, out-of-line
ReadWithSrcChunkOverflow / SetPositionAssumeWithinSourceChunk), engine/CEngineLandscapeRenderer.h (NEngineInternal::GPLandscapeRenderer,
MemoryManager +0x6B0), engine/CEngineLandscapeMemoryManager.h (VirtualMemPool +0x08), engine/CMovableResourceMemoryPool.h (its
CHandleBasedMemoryPool base, for the CTemporaryBuffer argument) and engine/CLandscapeBackgroundPatch.h. The statement order comes from
FableWin.pdb's debug body 02cdf170 (two ReadSLONG, the buffer of uncompressed + 3 bytes, output_size = uncompressed + 3 after the
constructor, lzo1x_decompress_asm_fast(stream.ReadConstData(compressed), compressed, buffer.GetBuffer(), &output_size, 0), the sub-stream
over GetBuffer(), return Load(sub_stream, minz, maxz)); parameter and local names from FableWin.pdb. The renderer / manager accessors
(GetMemoryManager / GetVirtualMemPool in FableWin) are spelled as the members they return, the landed ClearTextures 0x00BE5C30 form.
It graded RELOCATION_MATCH at the first compile; no flag.

CTemporaryBuffer has no shared header: it is modelled in the row as the landed 0x00A9AD80 / 0x00BDE860 rows do (Ego_r layout, 0x18 bytes,
virtual ~CTemporaryBuffer) plus FableWin's inline ?GetBuffer@CTemporaryBuffer@@QAEPAXXZ. lzo1x_decompress_asm_fast is `extern "C"`
(`_lzo1x_decompress_asm_fast`, already bound to 0x00C069D0).

Header: engine/CLandscapeBackgroundPatch.h gets an add-only, default-off opt-in in the retail branch, `FABLE_RETAIL_LANDSCAPE_BACKGROUND_PATCH_LOAD`:
declarations of `Load(CDataInputStream&, float, float)` (0x00BE7D70) and `LoadCompressed(CMemoryDataInputStream&, float, float)` (0x00BE8920),
Ego_r + FableWin spellings. Built on the worktree version (no other pending run changes this header). ppid: the 153 landed includers are
unchanged (evidence/PPID.txt).

Name fix (NAME_FIXES.tsv, done in this run): landed 0x00BF8030 ProcessBackgroundLoading and 0x00BF84C0 ProcessLoadTask (the only landed
callers of 0x00BE8920: grep of rebuild/src/compiled) declared it as `Load(CDataInputStream&, float, float)`, which is the PDB name of
0x00BE7D70; the reloc table bound that symbol to 0x00BE8920 (witness 00bf8030). FableWin's ProcessBackgroundLoading calls LoadCompressed
(02de2918). The run carries both callers respelled (declaration and call only; same bytes, RELOCATION_MATCH PASS) and the table changes:
delete the `?Load@...` -> 00be8920 line, add `?Load@...` -> 00be7d70 (witness 00be8920) and `?LoadCompressed@...` -> 00be8920 (witness
00bf8030). Checked: all three rows regraded in a sandbox with the changed table: no RELOC_CONFLICT, pairs as expected (evidence/PAIRS_new_*).
**The three rows and the table changes must land together**: 00be8920 alone would point one symbol at two targets.
0x00BF8030 / 0x00BF84C0 stay HEADER_POLICY in strict, as at HEAD (local class models; not ported here). T3 nf314 (address column
0x00BF8C10, binder 0x00BF8030's ScalarDeletingDestructor stand-in) is not resolved by this run; it names 0x00BF8C10, not 0x00BF8030, so I
expect no hold, but the coordinator decides. Their tests are standalone models and are unchanged.

Not deleted: `?DAT_01436ea8@@3PAEA 01436ea8 00be8920` (this row no longer emits it, but HEAD rows 0x00BF4130 / 0x00BF4220 / 0x00BDC510 still
do; delete it when the last of them is re-authored). The scratch-buffer global keeps the landed spelling g_ScratchBuffer; its PDB name is
GScratchBuffer (NAME_FIXES.tsv, a family respell for the coordinator).

Cleanup after landing: `rebuild/include/candidates/landscape_background_patch_compressed.h` has no includer left (only the old row and test).

Inferred: nothing beyond the PDB-sourced names; the CTemporaryBuffer member names are Ego_r.pdb's.

No catalog, descriptive-name or T3 change; no naming-tracker move expected (the function names were already PDB; address 0x01436EA8 stays
split_fixable with one fewer emitter of the made-up ?DAT_01436ea8@@3PAEA). Landing order: lands as one unit (00be8920 + 00bf8030 + 00bf84c0 + TABLE_CHANGES); independent of other runs. Later FIX3 runs on
CLandscapeBackgroundPatch build on this run's header copy.
