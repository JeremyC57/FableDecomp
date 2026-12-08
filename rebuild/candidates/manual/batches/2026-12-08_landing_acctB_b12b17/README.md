# B12B run-17 landing, 2026-12-08 (Account B): six rows

All six are RELOCATION_MATCH + test PASS under strict headers; each negative copy fails its test. All 44 includers of the three changed headers
regrade PASS (8 MATCH, 36 RELOCATION_MATCH).

- **0x00BF32B0 CEngineDynamic3DResourceManager<...>::ReleaseResources**, `/d2inlS48`, 23 grades.
  - S48 is the smallest working value (S<=47 fail); the source has an `// Inline-budget:` line.
  - New add-only opt-in: engine/CEngineTreeFiler.h FABLE_RETAIL_CENGINETREEFILER_KEYWALK (FableWin's inline NextKey / FirstKey). Its copies are EQ to
    0x00BF31D0 / 0x00BF3210.
  - One RELOC_NAME warning: 0x00AC20D0 is landed as ?func_00ac20d0@CSlot4Owner_Retail. It is ?Sizeof@CVertexBufferBase@@QBEKXZ (Ego_r + FableWin);
    queued.
- **0x00A5A9D0 std::transform<const C3DVector*, back_insert_iterator<vector<C2DVector>>, CTransformWorldCoordsToPlaneCoords>**, `/Gr`, 2 grades.
  - The PDB's anonymous-namespace hash is ?A0xfeefc00d.
  - Every copy is EQ, including the leaf-called 0x004416E0.
  - Two name fixes queued: 0x00A58720's functor ??R, and the __false_type spelling for 0x004416E0.
- **0x00C75050 CFloatDiffuser::Create**, 2 grades.
  - The text is the landed isPrime row 0x00C74EE0's verbatim, so Create is strongly defined in both. It carries a `// Debt (R3 ...)` line; the
    isPrime copy is EQ.
  - It waits for object mode, since both come from one retail object.
- **0x00B84B20 CEngineSubPrimitiveRenderer::SortSingleRadix**, 2 grades.
  - Opt-in: a nested declaration-only SORTSINGLERADIX.
  - Its `__chkstk` RELOC_NAME warning is a checker artefact: the checker maps `__chkstk` to `alloca_probe`.
- **0x007EDA90 CTCCarriedActionUseFood::OnActionUse**, 5 grades.
  - New opt-in: engine/CBonusItemDef.h STATGETTYPENAME. 25 asserts are pinned _AT, line numbers only.
  - The leaf-called GetSubDef<CBonusItemDef> copy is EQ to 0x007E1D30.
  - 0x007E1D30 is landed as a strong `template<>` specialization, so this COMDAT copy and that row double-define it (GOTCHAS nf135). That row
    should be re-authored on the shared body; this is debt.
- **0x00A60410 GFRemoveComments**, 1 grade.
  - FableWin's /Od body with Ego_d locals, and the same-TU helper GFCountNewLines inlined at both calls.
  - The emitted GFCountNewLines copy (18 B) is byte-identical to retail 0x00A603F0, which has no callers or row. Ego_r names it
    ?GFCountNewLines@@YIJPBD0@Z.
  - The source has a `// Pick-any:` line. If 0x00A603F0 ever becomes a row, this row gets an R3 line.

Open: 0x00C72D00, DIFFER(258v256), 22 grades (pending/2026-12-08_b_authoring/00c72d00). It is CSalOpenALVoice slot 3, and its class and leaf name
are undecided; the CODAApiDbg dump would settle it.
