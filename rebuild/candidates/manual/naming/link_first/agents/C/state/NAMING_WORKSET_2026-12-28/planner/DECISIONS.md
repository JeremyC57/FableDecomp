# Decisions of main for the combined order (each: what, evidence)
1. rebuild/oracles/reloc_bindings.tsv `??0?$CArray@VCDataElement@CVertexStreamFormat@@@@QAE@ABV0@@Z`: 00a5e0a0 -> 00a5e5c0. 00a5e0a0 is the vector copy constructor (calls operator new); 00a5e5c0 is the 19-byte wrapper calling it. Same kit as 00ab3b40 00ab4450 00ab4490 00ab4540 00ab4640 00a5e9c0.
2. The same table, `??0CLipSyncFrameData@@QAE@ABV0@@Z` -> 00a49c60 is wrong (00a49c60 = vector<CLipSyncPhoneme> copy constructor). Candidates 00a4a4f0 and 00a4a870 are byte-identical, uncalled wrappers: one is CLipSyncFrameData, the other CArray<CLipSyncPhoneme> (FableWin lib_speech_analyser.obj 258 and 270; both classes, no order proof). Kit of 00a4b1d0 / 00a495f0: remove the line when no row refers to the name any more; else settle which is which by the order in our own compiled unit, not by guess. Tables in rebuild/oracles are changed by A at landing: put the line in the kit's README.
3. 00a90fc0 ConvertAnimatedVertices, 00a91390 ConvertStaticVertices: descriptive names (no PDB list has them) -> DESCRIPTIVE.tsv; caller 00a92740 loses its extern "C" declaration; one kit.
4. 008adf90: take drafts/008adf90_M06.cpp (shared headers) unless the pair report proves otherwise.
5. 00f3e120: owner_00f3e120.cpp + inc_M04 headers + /GS on host and thin rows. 00b3fc40 with thin row 00b3f5e0: /d2inlT449.
6. A draft with a BAD line of owncheck.py is not cured: open until mended. Used copies without a home (NOHOME lines) are read before the kit.
7. 004db5bb is ~_List_base (needs 004e366b): one kit with 00770350 00770790 00770990 00770810.
8. New `strong function` lines of check.py that are the row's own function under its right name are fine; its callers go into the same kit (0079fe90 + 007a0310; 004fe630; 004b1670).
