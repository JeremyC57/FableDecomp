# GEN_SO_2: 16 self-only collision renames: each self leaves a shared catalog label for a generated `<stem>_<addr>` name; callers keep their spelling and resolve through the alias table

GEN4 self-only batch of the generated-names tool (owner 2026-12-21: "Allow, link-fix only"; EXTRA_RULES "owner decisions after the FZ2 automation review", self-only generated rename; the generated-names rules of "generated link-only stand-in names for addresses with no name evidence", the 2026-12-21 amendment and rulings 35870614a5). Rows chosen by `so_cands.py` (FZ2 binder table, PLAN section 5) and classified at HEAD after the last census refresh (87823cd6ef, census refresh 39); built with `gen_kit2.py` (GEN_SELF_ONLY=1) over `respell_batch.py prep / build` at b1124e0a6a.

**Problem.** Each self was a catalog label propagated to several addresses (link-first group 1 collision: LNK2005, or callers bound to another copy). The callers of each row spell it differently (a row-local declaration of their own), so the address is split_unknown in the tracker.

**Selection.** Group 1, tracker split_unknown; the self is still the self of another row; no binder spells the old self at this address; every caller spelling is defined by no row and every census binding of it goes to this address alone, and FZ2's binder probe saw it only as a reference (no emitted copy); the caller spellings are declared row-locally (not header-made). Excluded to agents (AGENT_ROWS): a symbol map name in either map, a PDB-set proposal, a tracker PDB / RTTI name, a PDB or header class token or a possible free real name on either spelling, a caller spelling that is a template / std instance (the caller fixes T), and every step 1 agent class. Special-member selves are held (class-rename path off). The checks run again at the build HEAD from the census.

**Edit.** Identifier tokens of code only in the row source (and its test): the function or member name becomes `<stem>_<addr>` (stems from the main-reviewed body-hash table). No caller is edited: each caller spelling is then undefined with one retail target, and the generated alias table (`/ALTERNATENAME`, link-first group 4) maps it to the new self. Each row gets the `// Leaf:` of the new self and a `// Name:` note (insufficient naming evidence; callers resolve through the alias table; the caller spelling is kept as the other, unproven candidate).

**Proof.** Per row: HEAD and new text compiled at the row path with the catalog flags; the symbol diff is exactly old self -> new self, and objeq_rename PASSes on the whole object. respell_batch then proves each row again.

**Rows (16).** Shapes: free_fastcall 6, member 8, smember 2.

- 0x0042A1E3 `?Clear@List@@QAEXXZ` -> `?clear_0042a1e3@List@@QAEXXZ` (member; stem `clear`; callers keep `?clear@list_T_0042ac25@std@@QAEXXZ`)
- 0x004DA3E7 `?Clear@List@@QAEXXZ` -> `?clear_004da3e7@List@@QAEXXZ` (member; stem `clear`; callers keep `?clear@list_T_004db68f@std@@QAEXXZ`)
- 0x00592CCD `?Clear@List@@QAEXXZ` -> `?clear_00592ccd@List@@QAEXXZ` (member; stem `clear`; callers keep `?clear@list_T_005932a3@std@@QAEXXZ`)
- 0x00C22820 `?GetNoLevels@@YIJPAVCTexture@@HPAX@Z` -> `?ReleaseAndClearArgument_00c22820@@YIJPAVCTexture@@HPAX@Z` (free_fastcall; stem `ReleaseAndClearArgument`; callers keep `?remove_00c22820@TList@@QAEXABQAVCTCBase@@@Z`)
- 0x00C22A20 `?GetNoLevels@@YIJPAVCTexture@@HPAX@Z` -> `?ReleaseAndClearArgument_00c22a20@@YIJPAVCTexture@@HPAX@Z` (free_fastcall; stem `ReleaseAndClearArgument`; callers keep `?Add@SubObj1F8@@QAEXAAJ@Z`)
- 0x00C22B20 `?GetNoLevels@@YIJPAVCTexture@@HPAX@Z` -> `?ReleaseAndClearArgument_00c22b20@@YIJPAVCTexture@@HPAX@Z` (free_fastcall; stem `ReleaseAndClearArgument`; callers keep `?Insert@LearnedSet@@QAEXPAJ@Z`)
- 0x00C2D8E0 `?IsBetting@@YI_NPAVCTCTavernGame@@@Z` -> `?IsAnyMemberNonZero_00c2d8e0@@YI_NPAVCTCTavernGame@@@Z` (free_fastcall; stem `IsAnyMemberNonZero`; callers keep `?HasLoop@CAudioFormat@@QAEJXZ`)
- 0x00C31B60 `?BeginInputLoading@CMainGameComponent@@QAEXPAX@Z` -> `?ForwardWithConstant_00c31b60@CMainGameComponent@@QAEXPAX@Z` (member; stem `ForwardWithConstant`; callers keep `?Serialise@CPKSerialiseParser_00c3b850@@QAE_NAAM@Z`, `?TransferInt@CArchive@X_00c3b970@@QAE_NAAJ@Z`)
- 0x00C31B70 `?BeginInputLoading@CMainGameComponent@@QAEXPAX@Z` -> `?ForwardWithConstant_00c31b70@CMainGameComponent@@QAEXPAX@Z` (member; stem `ForwardWithConstant`; callers keep `?Serialise@CPKSerialiseParser_00c3b850@@QAE_NAAG@Z`, `?TransferShort@CArchive@X_00c3b970@@QAE_NAAG@Z`)
- 0x00C31B80 `?BeginInputLoading@CMainGameComponent@@QAEXPAX@Z` -> `?ForwardWithConstant_00c31b80@CMainGameComponent@@QAEXPAX@Z` (member; stem `ForwardWithConstant`; callers keep `?TransferFloat@CArchive@X_00c3b970@@QAE_NAAM@Z`)
- 0x00C62780 `?DrawGetWorldMap@@YIPAXPAUS@@@Z` -> `?GetMemberIfSet_00c62780@@YIPAXPAUS@@@Z` (free_fastcall; stem `GetMemberIfSet`; callers keep `?GetPosition@CPKDecompressedStream@@QAEJXZ`)
- 0x00C628A0 `?GetCurrentStateGroupDebugText@CAIBrain@@QAEHXZ` -> `?ForwardToMemberVirtualIfSet_00c628a0@CAIBrain@@QAEHXZ` (member; stem `ForwardToMemberVirtualIfSet`; callers keep `?GetUnitSize@CPKDecompressedStream@@QAEJXZ`)
- 0x00C628C0 `?DrawGetWorldMap@@YIPAXPAUS@@@Z` -> `?GetMemberIfSet_00c628c0@@YIPAXPAUS@@@Z` (free_fastcall; stem `GetMemberIfSet`; callers keep `?GetUserData@CPKDecompressedStream@@QAEJXZ`)
- 0x00C628D0 `?GetCurrentStateGroupDebugText@CAIBrain@@QAEHXZ` -> `?ForwardToMemberVirtualIfSet_00c628d0@CAIBrain@@QAEHXZ` (member; stem `ForwardToMemberVirtualIfSet`; callers keep `?GetRate@CPKDecompressedStream@@QAEJXZ`)
- 0x00C70040 `?Set@CPreTransposedBoneMatrix@@SAXPAU1@PBVCMatrix3x4@@@Z` -> `?CopyBlock_00c70040@CPreTransposedBoneMatrix@@SAXPAU1@PBVCMatrix3x4@@@Z` (smember; stem `CopyBlock`; callers keep `?CopyHistory128MMX@@YAXPAFPBF@Z`)
- 0x00C70A60 `?Set@CPreTransposedBoneMatrix@@SAXPAU1@PBVCMatrix3x4@@@Z` -> `?CopyBlock_00c70a60@CPreTransposedBoneMatrix@@SAXPAU1@PBVCMatrix3x4@@@Z` (smember; stem `CopyBlock`; callers keep `?CopyHistory128SSE@@YAXPAFPBF@Z`)

**Names.** DESCRIPTIVE.tsv adds one line per row, basis `generated:link-only:self-only` (template rows add `:template=...`); the tracker counts a row as `generated_linkonly` only once its callers are respelt, so these rows stay open in the tracker (link-fixed, not tracker-fixed).

**Moves.** EXPECTED_MOVES.tsv (the tracker simulation with the kit's lines applied): 0 row moves.

**Link effect.** Each row's new object no longer defines its old label (the collision loses a definer); each caller spelling has exactly one target and no definer, so the alias table resolves it to the new self.

**Left.** 0 (LEFT.tsv).

## Landing
- Queue subject: `land: 16 self-only collision renames: shared catalog labels leave their selves for generated <stem>_<addr> names, callers resolve through the alias table, 16 rows, 0 tracker moves (GEN kit GEN_SO_2)`
- Body: `Owner 2026-12-21 "Allow, link-fix only": collision rows whose self was a shared catalog label take <stem>_<addr> (stems from the reviewed FAMILY_STEMS table); callers keep their spelling, each now undefined with one target, and resolve through the generated alias table. Identifier-only edits, objeq_rename PASS per row; descriptive_names basis generated:link-only:self-only. Built at b1124e0a6a.`
