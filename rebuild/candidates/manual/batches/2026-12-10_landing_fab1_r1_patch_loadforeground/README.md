# Landing fab1_r1 (2026-12-10, account A, agent FAB1): 0x00BF3B60 CEngineLandscapePatch::LoadForegroundPatch, now byte-exact

FIX4 escalated the row (closest DIFFER(1417v1480)); HEAD graded DIFFER(825v1480) under a stand-in leaf. The owner asked for a hand-authored,
portable clean C++ match. RELOCATION_MATCH PASS non-strict and strict; new test (8 cases); purity genuine; pk_all 2 EQ (incl. the
~CCountedPointer<CBankFileAsyncEntry> COMDAT 0x009C9FC0), no NEQ. No asm, intrinsic, volatile, pragma, flag or bare __forceinline.
- Self respelled to the PDB `?LoadForegroundPatch@CEngineLandscapePatch@@AAE?AW4LS_LOADING_STATUS@@V?$CCountedPointer@VCBankFileAsyncEntry@@@@@Z`.
- Retail's two FAILED cleanup tails come from c2's per-site inline score on ~CCountedPointer: the layer loop is spelled `if (0) ; else for (...)`
  (the VC6 for-scope macro expansion, whose `xor eax,eax; je; jmp` prefix FableWin.exe shows ~4,500 times) and the id loop `while (layer)`;
  the water block goes through the inline CEngineWaterRenderer members FableWin calls; the AllocVirtual register tie closes through the inline
  GetMemoryManager() accessor. Frequencies were read from c2.dll 13.10.3077 at its decision point.
- Headers (add-only, default-off, FABLE_FORCEINLINE per ASM_RULES "Portability"; ppid 837 landed includers identical):
  engine/CMemoryDataInputStream.h FABLE_RETAIL_CMEMORYDATAINPUTSTREAM_READCONSTDATA_FORCEINLINE (FIX4's);
  engine/CEngineWaterRenderer.h FABLE_RETAIL_CENGINEWATERRENDERER_FOREGROUNDPATCH_INLINE (inline LoadPatch, forced; DeleteForegroundPatch).
- Table: 4 adds (witness 00bf3b60): ?StaticMapLoadingPriority@@3JA 0139a728, CLandscapeLayerMesh operator new 00bfdcc0, ctor 00bfddd0,
  LoadForeground 00bfe050.
- Name-fix debt: 0139a728 `g_HighLoadingPriority` callers (witness 00be0420) to StaticMapLoadingPriority; 0x00BF5A30 landed as descriptive
  CWaterPatchMesh::CreateFromStream is ?LoadPatch@CEngineWaterRenderer@@... (byte-EQ with this header's LoadPatch COMDAT).
- Debt: candidates/landscape_patch_load_foreground_compiled.h has no includer left; delete.
- Tracker: 00bfddd0 agree_descriptive -> split_fixable (the PDB ctor binding joins the landed descriptive spelling; name-fix debt).
