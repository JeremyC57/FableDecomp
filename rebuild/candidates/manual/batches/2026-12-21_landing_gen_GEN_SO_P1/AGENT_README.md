# GEN_SO_P1: 53 self-only collision renames: each self leaves a shared catalog label for a generated `<stem>_<addr>` name; callers keep their spelling and resolve through the alias table

GEN4 self-only batch of the generated-names tool (owner 2026-12-21: "Allow, link-fix only"; EXTRA_RULES "owner decisions after the FZ2 automation review", self-only generated rename; the generated-names rules of "generated link-only stand-in names for addresses with no name evidence", the 2026-12-21 amendment and rulings 35870614a5). Rows chosen by `so_cands.py` (FZ2 binder table, PLAN section 5) and classified at HEAD after the last census refresh (87823cd6ef, census refresh 39); built with `gen_kit2.py` (GEN_SELF_ONLY=1) over `respell_batch.py prep / build` at df928a409f.

**Problem.** Each self was a catalog label propagated to several addresses (link-first group 1 collision: LNK2005, or callers bound to another copy). The callers of each row spell it differently (a row-local declaration of their own), so the address is split_unknown in the tracker.

**Selection.** Group 1, tracker split_unknown; the self is still the self of another row; no binder spells the old self at this address; every caller spelling is defined by no row and every census binding of it goes to this address alone, and FZ2's binder probe saw it only as a reference (no emitted copy); the caller spellings are declared row-locally (not header-made). Excluded to agents (AGENT_ROWS): a symbol map name in either map, a PDB-set proposal, a tracker PDB / RTTI name, a PDB or header class token or a possible free real name on either spelling, a caller spelling that is a template / std instance (the caller fixes T), and every step 1 agent class. Special-member selves are held (class-rename path off). The checks run again at the build HEAD from the census.

**Edit.** Identifier tokens of code only in the row source (and its test): the function or member name becomes `<stem>_<addr>` (stems from the main-reviewed body-hash table). No caller is edited: each caller spelling is then undefined with one retail target, and the generated alias table (`/ALTERNATENAME`, link-first group 4) maps it to the new self. Each row gets the `// Leaf:` of the new self and a `// Name:` note (insufficient naming evidence; callers resolve through the alias table; the caller spelling is kept as the other, unproven candidate).

**Proof.** Per row: HEAD and new text compiled at the row path with the catalog flags; the symbol diff is exactly old self -> new self, and objeq_rename PASSes on the whole object. respell_batch then proves each row again.

**Rows (53).** Shapes: c_cdecl 5, c_fastcall 1, free_fastcall 33, member 7, member:T 7.

- 0x0040D870 `?Get@T@@QAEHXZ` -> `?GetIntMember_0040d870@T@@QAEHXZ` (member:T; stem `GetIntMember`; callers keep `?true_value@CRendererPtr@@QBEXXZ`)
- 0x00451303 `?CList_AllocateNode@@YIPAPAXPAPAXPAX1@Z` -> `?Construct_00451303@@YIPAPAXPAPAXPAX1@Z` (free_fastcall; stem `Construct`; callers keep `?CList_AllocateNode@@YGXK@Z`)
- 0x004519C2 `?CActiveFile_OnReadFinished@@YIXPAUCActiveFile@@@Z` -> `?dtor_004519c2@@YIXPAUCActiveFile@@@Z` (free_fastcall; stem `dtor`; callers keep `?MemberAt3C_dtor@@YIXPAX@Z`)
- 0x00451A03 `?CActiveFile_OnReadFinished@@YIXPAUCActiveFile@@@Z` -> `?dtor_00451a03@@YIXPAUCActiveFile@@@Z` (free_fastcall; stem `dtor`; callers keep `?member_dtor@@YIXPAX@Z`)
- 0x00460EA7 `?CActiveFile_OnReadFinished@@YIXPAUCActiveFile@@@Z` -> `?FreeStorage_00460ea7@@YIXPAUCActiveFile@@@Z` (free_fastcall; stem `FreeStorage`; callers keep `?_M_clear@CMusicEntryVector@@QAEXXZ`)
- 0x00461009 `?CActiveFile_OnReadFinished@@YIXPAUCActiveFile@@@Z` -> `?FreeStorage_00461009@@YIXPAUCActiveFile@@@Z` (free_fastcall; stem `FreeStorage`; callers keep `?_M_clear@CMusicSetEntryVector@@QAEXXZ`)
- 0x00462CA2 `?CActiveFile_OnReadFinished@@YIXPAUCActiveFile@@@Z` -> `?FreeStorage_00462ca2@@YIXPAUCActiveFile@@@Z` (free_fastcall; stem `FreeStorage`; callers keep `?_M_clear@CBrainBehaviourVector@@QAEXXZ`)
- 0x00471A4F `?OnReadFinished@@YIXPAUAutoTinyActiveFile@@@Z` -> `?DestroyElements_00471a4f@@YIXPAUAutoTinyActiveFile@@@Z` (free_fastcall; stem `DestroyElements`; callers keep `?_Tidy@CAnimationVector@@QAEXXZ`)
- 0x00472033 `_Forward` -> `_ForwardCall_00472033` (c_cdecl; stem `ForwardCall`; callers keep `?COpinionDeedReactionDef_Member_dtor@@YIXPAUCOpinionDeedReactionDef_Member@@@Z`)
- 0x004C3550 `?SortTreeRecursively_00436900@@YIXPAUTreeList@@@Z` -> `?dtor_004c3550@@YIXPAUTreeList@@@Z` (free_fastcall; stem `dtor`; callers keep `??1CComponentListObject@@QAE@XZ`)
- 0x004E1BBB `?CActiveFile_OnReadFinished@@YIXPAUCActiveFile@@@Z` -> `?dtor_004e1bbb@@YIXPAUCActiveFile@@@Z` (free_fastcall; stem `dtor`; callers keep `?DestructMember_004e1bbb@@YIXPAX@Z`)
- 0x004E70C1 `?OnReadFinished@@YIXPAUS@@@Z` -> `?FreeStorage_004e70c1@@YIXPAUS@@@Z` (free_fastcall; stem `FreeStorage`; callers keep `?_M_clear@CTextureMorphEntryVector@@QAEXXZ`)
- 0x004E740F `?OnReadFinished@@YIXPAUS@@@Z` -> `?FreeStorage_004e740f@@YIXPAUS@@@Z` (free_fastcall; stem `FreeStorage`; callers keep `?_M_clear@CSkeletalMorphEntryVector@@QAEXXZ`)
- 0x0056CF20 `?SortTreeRecursively_00436900@@YIXPAUTreeList@@@Z` -> `?dtor_0056cf20@@YIXPAUTreeList@@@Z` (free_fastcall; stem `dtor`; callers keep `??1CAttractorList@@QAE@XZ`, `?Release_0056cf20@Part@@QAEXXZ`)
- 0x0057F525 `?Buynode@CRetailList_node0xc_dword@@QAEPAUSNode@1@ABJ@Z` -> `?create_node_0057f525@CRetailList_node0xc_dword@@QAEPAUSNode@1@ABJ@Z` (member; stem `create_node`; callers keep `?AllocateInsertNode_0057fe01@@YGPAUInsertNode_0057fe01@@K@Z`)
- 0x00592AD3 `?Buynode@CRetailList_node0xc_dword@@QAEPAUSNode@1@ABJ@Z` -> `?create_node_00592ad3@CRetailList_node0xc_dword@@QAEPAUSNode@1@ABJ@Z` (member; stem `create_node`; callers keep `?AllocateInsertNode_005931b5@@YGPAUInsertNode_005931b5@@K@Z`)
- 0x0062E2B0 `?clear@CRetailList_CountedPointer@@QAEXXZ` -> `?clear_0062e2b0@CRetailList_CountedPointer@@QAEXXZ` (member; stem `clear`; callers keep `?base_0x62e2b0@@YIXPAUCActiveFile@@@Z`, `?base_helper@@YIXPAUCActiveFile@@@Z`, `?clear@CStrikeEventList@@QAEXXZ`)
- 0x0070A7F0 `?SortTreeRecursively_00436900@@YIXPAUTreeList@@@Z` -> `?dtor_0070a7f0@@YIXPAUTreeList@@@Z` (free_fastcall; stem `dtor`; callers keep `?DestructSecondMember_0070a7f0@@YIXPAX@Z`)
- 0x00758B00 `?SortTreeRecursively_00436900@@YIXPAUTreeList@@@Z` -> `?dtor_00758b00@@YIXPAUTreeList@@@Z` (free_fastcall; stem `dtor`; callers keep `??1CWoundList@@QAE@XZ`)
- 0x00780000 `?SortTreeRecursively_00436900@@YIXPAUTreeList@@@Z` -> `?dtor_00780000@@YIXPAUTreeList@@@Z` (free_fastcall; stem `dtor`; callers keep `?DestructMember_00780000@@YIXPAX@Z`)
- 0x007B7E70 `?SortTreeRecursively_00436900@@YIXPAUTreeList@@@Z` -> `?dtor_007b7e70@@YIXPAUTreeList@@@Z` (free_fastcall; stem `dtor`; callers keep `??1CValueList@@QAE@XZ`)
- 0x007B9830 `?Destroy@Vec@@QAEXXZ` -> `?DestroyElements_007b9830@Vec@@QAEXXZ` (member; stem `DestroyElements`; callers keep `?DestructSecondMember_007b9830@@YIXPAX@Z`)
- 0x00874CC0 `?SortTreeRecursively_00436900@@YIXPAUTreeList@@@Z` -> `?dtor_00874cc0@@YIXPAUTreeList@@@Z` (free_fastcall; stem `dtor`; callers keep `?DestructMember_00874cc0@@YIXPAX@Z`)
- 0x0090B750 `?SortTreeRecursively_00436900@@YIXPAUTreeList@@@Z` -> `?dtor_0090b750@@YIXPAUTreeList@@@Z` (free_fastcall; stem `dtor`; callers keep `?Invoke_0090b750@AutoTinyThunkTarget@@QAEXXZ`)
- 0x00A0BB40 `@DeleteIfSet@4` -> `@DeleteIfSet_00a0bb40@4` (c_fastcall; stem `DeleteIfSet`; callers keep `?Destroy_00a0bb40@@YIXPAX@Z`)
- 0x00A47EF0 `?SortTreeRecursively_00436900@@YIXPAUTreeList@@@Z` -> `?dtor_00a47ef0@@YIXPAUTreeList@@@Z` (free_fastcall; stem `dtor`; callers keep `?Invoke_00a47ef0@AutoTinyThunkTarget@@QAEXXZ`)
- 0x00A61D20 `?SortTreeRecursively_00436900@@YIXPAUTreeList@@@Z` -> `?dtor_00a61d20@@YIXPAUTreeList@@@Z` (free_fastcall; stem `dtor`; callers keep `??1CInterfaceList@@QAE@XZ`)
- 0x00BF3160 `?OnReadFinished@@YIXPAUCActiveFile@@@Z` -> `?ReleaseAndFreeBuffer_00bf3160@@YIXPAUCActiveFile@@@Z` (free_fastcall; stem `ReleaseAndFreeBuffer`; callers keep `??1CResourceOwner_00bf3160@@QAE@XZ`)
- 0x00C16670 `?Dtor@@YIXPAUT@@@Z` -> `?ForwardToGlobalVirtual_00c16670@@YIXPAUT@@@Z` (free_fastcall; stem `ForwardToGlobalVirtual`; callers keep `?PoolAlloc@@YIPAXK@Z`)
- 0x00C16680 `?Dtor@@YIXPAUT@@@Z` -> `?ForwardToGlobalVirtual_00c16680@@YIXPAUT@@@Z` (free_fastcall; stem `ForwardToGlobalVirtual`; callers keep `?PoolFree@@YIXPAX@Z`)
- 0x00C167C0 `?CActiveFile_OnReadFinished@@YIXPAUCActiveFile@@@Z` -> `?ReleaseAndFreeBuffer_00c167c0@@YIXPAUCActiveFile@@@Z` (free_fastcall; stem `ReleaseAndFreeBuffer`; callers keep `??1CBaseIntelligentPointer_00c48300@@QAE@XZ`, `??1CBaseIntelligentPointer_00c483a0@@QAE@XZ`, `??1CBaseIntelligentPointer_00c48430@@QAE@XZ`, `??1CBaseIntelligentPointer_00c484b0@@QAE@XZ`, `??1CBaseIntelligentPointer_00c48560@@QAE@XZ`, `??1CI`)
- 0x00C16890 `_Forward` -> `_ForwardCall_00c16890` (c_cdecl; stem `ForwardCall`; callers keep `?GetString@CName@@QAEPBDXZ`)
- 0x00C168A0 `_Forward` -> `_ForwardCall_00c168a0` (c_cdecl; stem `ForwardCall`; callers keep `?Get@CIntelligentPointer_00c16900@@QBEPBGXZ`)
- 0x00C1BEC0 `?Get@T@@QAEHH@Z` -> `?ReturnConstant_00c1bec0@T@@QAEHH@Z` (member:T; stem `ReturnConstant`; callers keep `?Find@CTarget_00c10c10@@QAEPAXPAX@Z`)
- 0x00C1EE00 `?Init@T@@QAEPAU1@HH@Z` -> `?StoreMembersReturnThis_00c1ee00@T@@QAEPAU1@HH@Z` (member:T; stem `StoreMembersReturnThis`; callers keep `??0CItemAction@@QAE@PAUCItemDispatcher@@PAUCListItem@@@Z`)
- 0x00C21E90 `?Op@C@@QAEXXZ` -> `?ForwardToMemberVirtual_00c21e90@C@@QAEXXZ` (member; stem `ForwardToMemberVirtual`; callers keep `?Add@CPlayerList@@QAEXPAUCPhysicalPlayer@@@Z`)
- 0x00C21EA0 `?Op@C@@QAEXXZ` -> `?ForwardToMemberVirtual_00c21ea0@C@@QAEXXZ` (member; stem `ForwardToMemberVirtual`; callers keep `?Remove@CRegistry_00c27a60@@QAEXPAUCInventoryItem_00c27a60@@@Z`)
- 0x00C27540 `_Forward` -> `_ForwardCall_00c27540` (c_cdecl; stem `ForwardCall`; callers keep `?Apply@CEntry@@QAEXPAUCEntryOwner_00c12000@@@Z`)
- 0x00C28290 `?ResizeArea@CHandleBasedMemoryPool_Methods@@QAEXPAUCHeader@@J@Z` -> `?ResizeArea_00c28290@CHandleBasedMemoryPool_Methods@@QAEXPAUCHeader@@J@Z` (member; stem `ResizeArea`; callers keep `?ResizeArea@PKCHandleBasedMemoryPool@@QAEXPAUCHeader@@J@Z`)
- 0x00C2D0C0 `?Init@T@@QAEPAU1@HH@Z` -> `?StoreMembersReturnThis_00c2d0c0@T@@QAEPAU1@HH@Z` (member:T; stem `StoreMembersReturnThis`; callers keep `??0CDiceSeedPair@@QAE@JJ@Z`)
- 0x00C2D0F0 `?Get@T@@QAEHXZ` -> `?GetIntMember_00c2d0f0@T@@QAEHXZ` (member:T; stem `GetIntMember`; callers keep `?GetTime@CClock@@QBEKXZ`)
- 0x00C2D900 `?DrawGetEnvironment@@YIHPBE@Z` -> `?GetIntMember_00c2d900@@YIHPBE@Z` (free_fastcall; stem `GetIntMember`; callers keep `?GetLoopStart@CAudioFormat@@QBEKXZ`, `?GetLoopStart@CSampleInfo@@QBEKXZ`)
- 0x00C38330 `?Init@T@@QAEPAU1@HH@Z` -> `?StoreMembersReturnThis_00c38330@T@@QAEPAU1@HH@Z` (member:T; stem `StoreMembersReturnThis`; callers keep `??0CFindKey_00c2bb10@@QAE@PAX0@Z`, `??0CPart_00c37c90@@QAE@PAX0@Z`)
- 0x00C38830 `?op_call@@YI_NPAUS@@PAX@Z` -> `?IsMemberEqualConstant_00c38830@@YI_NPAUS@@PAX@Z` (free_fastcall; stem `IsMemberEqualConstant`; callers keep `?IsFinished@CInstance@@QBE_NXZ`)
- 0x00C38840 `?op_call@@YI_NPAUS@@PAX@Z` -> `?IsMemberNull_00c38840@@YI_NPAUS@@PAX@Z` (free_fastcall; stem `IsMemberNull`; callers keep `?IsIdle@CInstance@@QAE_NXZ`, `?IsIdle@CInstance@@QBE_NXZ`)
- 0x00C38870 `?DrawGetEnvironment@@YIHPBE@Z` -> `?GetIntMember_00c38870@@YIHPBE@Z` (free_fastcall; stem `GetIntMember`; callers keep `?GetInfo178@CInstance@@QBEJXZ`)
- 0x00C38880 `?DrawGetEnvironment@@YIHPBE@Z` -> `?GetIntMember_00c38880@@YIHPBE@Z` (free_fastcall; stem `GetIntMember`; callers keep `?GetInfo174@CInstance@@QBEJXZ`)
- 0x00C38890 `?DrawGetEnvironment@@YIHPBE@Z` -> `?GetIntMember_00c38890@@YIHPBE@Z` (free_fastcall; stem `GetIntMember`; callers keep `?GetInfo170@CInstance@@QBEJXZ`)
- 0x00C42A60 `?Init@T@@QAEPAU1@XZ` -> `?ZeroMembers_00c42a60@T@@QAEPAU1@XZ` (member:T; stem `ZeroMembers`; callers keep `??0CPlaybackEntry@@QAE@XZ`)
- 0x00C4C010 `?DrawGetEnvironment@@YIHPBE@Z` -> `?GetIntMember_00c4c010@@YIHPBE@Z` (free_fastcall; stem `GetIntMember`; callers keep `?GetHeadPadding@CRACBuffer@@QAEKXZ`)
- 0x00C4C020 `?DrawGetEnvironment@@YIHPBE@Z` -> `?GetIntMember_00c4c020@@YIHPBE@Z` (free_fastcall; stem `GetIntMember`; callers keep `?GetSize@CRACBuffer@@QAEKXZ`)
- 0x00C763C0 `_Forward` -> `_ForwardCall_00c763c0` (c_cdecl; stem `ForwardCall`; callers keep `??2CDspOps@@SAPAXI@Z`)
- 0x00CD283C `?CList_AllocateNode@@YIPAPAXPAPAXPAX1@Z` -> `?Construct_00cd283c@@YIPAPAXPAPAXPAX1@Z` (free_fastcall; stem `Construct`; callers keep `?ListNode_AllocateNode_00cd2d37@@YGXK@Z`)

**Names.** DESCRIPTIVE.tsv adds one line per row, basis `generated:link-only:self-only` (template rows add `:template=...`); the tracker counts a row as `generated_linkonly` only once its callers are respelt, so these rows stay open in the tracker (link-fixed, not tracker-fixed).

**Moves.** EXPECTED_MOVES.tsv (the tracker simulation with the kit's lines applied): 0 row moves.

**Link effect.** Each row's new object no longer defines its old label (the collision loses a definer); each caller spelling has exactly one target and no definer, so the alias table resolves it to the new self.

**Left.** 0 (LEFT.tsv).

## Landing
- Queue subject: `land: 53 self-only collision renames: shared catalog labels leave their selves for generated <stem>_<addr> names, callers resolve through the alias table, 53 rows, 0 tracker moves (GEN kit GEN_SO_P1)`
- Body: `Owner 2026-12-21 "Allow, link-fix only": collision rows whose self was a shared catalog label take <stem>_<addr> (stems from the reviewed FAMILY_STEMS table); callers keep their spelling, each now undefined with one target, and resolve through the generated alias table. Identifier-only edits, objeq_rename PASS per row; descriptive_names basis generated:link-only:self-only. Built at df928a409f.`
