# GEN_V02: 76 generated link-only stand-in names (`<stem>_<addr>`) for addresses with no name evidence; each was one of many rows sharing a stand-in spelling

GEN3 batch of the generated-names tool, the pattern of GEN_PILOT_2 (landed 01082ec962) (owner 2026-12-21: "Allow generated names"; EXTRA_RULES "generated link-only stand-in names for addresses with no name evidence", the 2026-12-21 amendment, rulings 35870614a5 Q1-Q4 and "a callee can fix T"). Rows re-classified at HEAD after the last census refresh (87823cd6ef, census refresh 39), before the build; stems from the main-reviewed body-hash table. Built with `gen_kit2.py` (GEN2 / GEN3 scratch tool) over `respell_batch.py prep / build` at 0fa794a277.

**Problem.** Each self was a stand-in spelling shared by many rows at different addresses (link-first group 1 collision: LNK2005, or callers bound to another body). RP1 found no name evidence for any of these addresses (recipe R9: no PDB set, symbol map, RTTI, string or SDK name), and none has a landed binder of its spelling. GEN2 step 1 compared every body (masked, catalog size, callees checked) with every Ego_r / FableWin function and every named retail row: rows whose body is a known template member X<T>::m with T not determinable take the member as stem and basis `generated:link-only:template=X::m` (several keys: all listed, `*` = descriptive-only); rows where a caller, binder, typed member, same-instance run or a callee whose landed source names the instance fixes T went to the agent list; deleting destructors are held.

**Edit.** Identifier tokens of code only (never comments or strings): the free / C function name, or the member name (the class token, a pre-existing stand-in, is kept: renaming it would move other symbols), becomes `<stem>_<addr>`. Stems come from the main-reviewed FAMILY_STEMS.tsv, keyed on (family, masked-body hash, size): behavioural stems for bodies with no template match, the member name for template-member bodies. Each row source gets the `// Leaf:` of the new self and a `// Name:` note (insufficient naming evidence, generated link-only); tests that spell the old identifier are respelt the same way.

**Proof.** Per row, before the kit: HEAD and new text compiled at the row path with the catalog flags; the symbol diff is exactly old self -> new self, and objeq_rename PASSes on the whole object (GEN1 step 3 probe: byte-identical for every symbol shape). respell_batch then proves each row again (objeq_rename, RENAME.tsv).

**Rows (76).** Shapes: c_cdecl 1, free_fastcall 9, member 4, member:T 62.

- 0x00C09E80 `?IsNewDestinationGoingToResetNavigation@@YI_NPAVCTCCreatureNavigation@@HPAVC3DVector@@@Z` -> `?Remove_00c09e80@@YI_NPAVCTCCreatureNavigation@@HPAVC3DVector@@@Z` (free_fastcall; family `Remove`)
- 0x00C0A120 `?Do@T@@QAEXPAH@Z` -> `?ForwardToMemberVirtual_00c0a120@T@@QAEXPAH@Z` (member:T; family `ForwardToMemberVirtual`)
- 0x00C0A410 `?Do@T@@QAEXPAH@Z` -> `?ForwardToMemberVirtual_00c0a410@T@@QAEXPAH@Z` (member:T; family `ForwardToMemberVirtual`)
- 0x00C0F2F0 `?IsNewDestinationGoingToResetNavigation@@YI_NPAVCTCCreatureNavigation@@HPAVC3DVector@@@Z` -> `?Remove_00c0f2f0@@YI_NPAVCTCCreatureNavigation@@HPAVC3DVector@@@Z` (free_fastcall; family `Remove`)
- 0x00C0F3E0 `?IsNewDestinationGoingToResetNavigation@@YI_NPAVCTCCreatureNavigation@@HPAVC3DVector@@@Z` -> `?Find_00c0f3e0@@YI_NPAVCTCCreatureNavigation@@HPAVC3DVector@@@Z` (free_fastcall; family `Find`)
- 0x00C0F540 `?Do@T@@QAEXPAH@Z` -> `?ForwardToMemberVirtual_00c0f540@T@@QAEXPAH@Z` (member:T; family `ForwardToMemberVirtual`)
- 0x00C0F740 `?Do@T@@QAEXPAH@Z` -> `?ForwardToMemberVirtual_00c0f740@T@@QAEXPAH@Z` (member:T; family `ForwardToMemberVirtual`)
- 0x00C0F940 `?Do@T@@QAEXPAH@Z` -> `?ForwardToMemberVirtual_00c0f940@T@@QAEXPAH@Z` (member:T; family `ForwardToMemberVirtual`)
- 0x00C0FB40 `?Do@T@@QAEXPAH@Z` -> `?ForwardToMemberVirtual_00c0fb40@T@@QAEXPAH@Z` (member:T; family `ForwardToMemberVirtual`)
- 0x00C15400 `?Do@T@@QAEXPAH@Z` -> `?ForwardToMemberVirtual_00c15400@T@@QAEXPAH@Z` (member:T; family `ForwardToMemberVirtual`)
- 0x00C154B0 `?Do@T@@QAEXPAH@Z` -> `?ForwardToMemberVirtual_00c154b0@T@@QAEXPAH@Z` (member:T; family `ForwardToMemberVirtual`)
- 0x00C18A60 `?Hook@T@@QAEXH@Z` -> `?DoNothing_00c18a60@T@@QAEXH@Z` (member:T; family `DoNothing`)
- 0x00C18A70 `?Hook@T@@QAEXH@Z` -> `?DoNothing_00c18a70@T@@QAEXH@Z` (member:T; family `DoNothing`)
- 0x00C18A80 `?RotateLeft@PKCTRRedblackTree_00c18a80@@QAEXPAUPKCTRRedblackNode_00c18a80@@@Z` -> `?RotateLeft_00c18a80@PKCTRRedblackTree_00c18a80@@QAEXPAUPKCTRRedblackNode_00c18a80@@@Z` (member; family `RotateLeft`)
- 0x00C18AD0 `?RotateRight@PKCTRRedblackTree_00c18ad0@@QAEXPAUPKCTRRedblackNode_00c18ad0@@@Z` -> `?RotateRight_00c18ad0@PKCTRRedblackTree_00c18ad0@@QAEXPAUPKCTRRedblackNode_00c18ad0@@@Z` (member; family `RotateRight`)
- 0x00C1AFC0 `?AtLeast@T@@QAEHXZ` -> `?CompareMembersGreaterEqual_00c1afc0@T@@QAEHXZ` (member:T; family `CompareMembersGreaterEqual`)
- 0x00C1E210 `?Get@T@@QAEHH@Z` -> `?ReturnConstant_00c1e210@T@@QAEHH@Z` (member:T; family `ReturnConstant`)
- 0x00C23590 `?IsNewDestinationGoingToResetNavigation@@YI_NPAVCTCCreatureNavigation@@HPAVC3DVector@@@Z` -> `?Remove_00c23590@@YI_NPAVCTCCreatureNavigation@@HPAVC3DVector@@@Z` (free_fastcall; family `Remove`)
- 0x00C237B0 `?IsNewDestinationGoingToResetNavigation@@YI_NPAVCTCCreatureNavigation@@HPAVC3DVector@@@Z` -> `?Remove_00c237b0@@YI_NPAVCTCCreatureNavigation@@HPAVC3DVector@@@Z` (free_fastcall; family `Remove`)
- 0x00C238A0 `?IsNewDestinationGoingToResetNavigation@@YI_NPAVCTCCreatureNavigation@@HPAVC3DVector@@@Z` -> `?Find_00c238a0@@YI_NPAVCTCCreatureNavigation@@HPAVC3DVector@@@Z` (free_fastcall; family `Find`)
- 0x00C24380 `?Do@T@@QAEXPAH@Z` -> `?ForwardToMemberVirtual_00c24380@T@@QAEXPAH@Z` (member:T; family `ForwardToMemberVirtual`)
- 0x00C24430 `?Do@T@@QAEXPAH@Z` -> `?ForwardToMemberVirtual_00c24430@T@@QAEXPAH@Z` (member:T; family `ForwardToMemberVirtual`)
- 0x00C244E0 `?Do@T@@QAEXPAH@Z` -> `?ForwardToMemberVirtual_00c244e0@T@@QAEXPAH@Z` (member:T; family `ForwardToMemberVirtual`)
- 0x00C249A0 `?Do@T@@QAEXPAH@Z` -> `?ForwardToMemberVirtual_00c249a0@T@@QAEXPAH@Z` (member:T; family `ForwardToMemberVirtual`)
- 0x00C24BA0 `?Do@T@@QAEXPAH@Z` -> `?ForwardToMemberVirtual_00c24ba0@T@@QAEXPAH@Z` (member:T; family `ForwardToMemberVirtual`)
- 0x00C26610 `?Get@T@@QAE_NH@Z` -> `?ReturnTrue_00c26610@T@@QAE_NH@Z` (member:T; family `ReturnTrue`)
- 0x00C266D0 `?Get@T@@QAEHH@Z` -> `?ReturnZero_00c266d0@T@@QAEHH@Z` (member:T; family `ReturnZero`)
- 0x00C28050 `?FindLargestFreeArea@PKCHandleBasedMemoryPool@@QAEPAUSFreeArea_00c28050@@XZ` -> `?FindLargestFreeArea_00c28050@PKCHandleBasedMemoryPool@@QAEPAUSFreeArea_00c28050@@XZ` (member; family `FindLargestFreeArea`)
- 0x00C2AF80 `?IsNewDestinationGoingToResetNavigation@@YI_NPAVCTCCreatureNavigation@@HPAVC3DVector@@@Z` -> `?Remove_00c2af80@@YI_NPAVCTCCreatureNavigation@@HPAVC3DVector@@@Z` (free_fastcall; family `Remove`)
- 0x00C2B090 `?Do@T@@QAEXPAH@Z` -> `?ForwardToMemberVirtual_00c2b090@T@@QAEXPAH@Z` (member:T; family `ForwardToMemberVirtual`)
- 0x00C2B130 `?Do@T@@QAEXPAH@Z` -> `?ForwardToMemberVirtual_00c2b130@T@@QAEXPAH@Z` (member:T; family `ForwardToMemberVirtual`)
- 0x00C2B1E0 `?Do@T@@QAEXPAH@Z` -> `?ForwardToMemberVirtual_00c2b1e0@T@@QAEXPAH@Z` (member:T; family `ForwardToMemberVirtual`)
- 0x00C2C130 `?Do@T@@QAEXPAH@Z` -> `?ForwardToMemberVirtual_00c2c130@T@@QAEXPAH@Z` (member:T; family `ForwardToMemberVirtual`)
- 0x00C2DD30 `?IsNewDestinationGoingToResetNavigation@@YI_NPAVCTCCreatureNavigation@@HPAVC3DVector@@@Z` -> `?Remove_00c2dd30@@YI_NPAVCTCCreatureNavigation@@HPAVC3DVector@@@Z` (free_fastcall; family `Remove`)
- 0x00C2DE50 `?Do@T@@QAEXPAH@Z` -> `?ForwardToMemberVirtual_00c2de50@T@@QAEXPAH@Z` (member:T; family `ForwardToMemberVirtual`)
- 0x00C2EBA0 `_Forward` -> `_ForwardCall_00c2eba0` (c_cdecl; family `ForwardCall`)
- 0x00C2F9E0 `?Do@T@@QAEXPAH@Z` -> `?ForwardToMemberVirtual_00c2f9e0@T@@QAEXPAH@Z` (member:T; family `ForwardToMemberVirtual`)
- 0x00C2FC30 `?Do@T@@QAEXPAH@Z` -> `?ForwardToMemberVirtual_00c2fc30@T@@QAEXPAH@Z` (member:T; family `ForwardToMemberVirtual`)
- 0x00C2FE80 `?Do@T@@QAEXPAH@Z` -> `?ForwardToMemberVirtual_00c2fe80@T@@QAEXPAH@Z` (member:T; family `ForwardToMemberVirtual`)
- 0x00C307D0 `?Hook@T@@QAEXH@Z` -> `?DoNothing_00c307d0@T@@QAEXH@Z` (member:T; family `DoNothing`)
- 0x00C30C40 `?Do@T@@QAEXPAH@Z` -> `?ForwardToMemberVirtual_00c30c40@T@@QAEXPAH@Z` (member:T; family `ForwardToMemberVirtual`)
- 0x00C32150 `?Hook@T@@QAEXH@Z` -> `?DoNothing_00c32150@T@@QAEXH@Z` (member:T; family `DoNothing`)
- 0x00C34B20 `?Get@T@@QAEHH@Z` -> `?ReturnConstant_00c34b20@T@@QAEHH@Z` (member:T; family `ReturnConstant`)
- 0x00C35130 `?IsSet@T@@QAE_NXZ` -> `?IsMemberNotNull_00c35130@T@@QAE_NXZ` (member:T; family `IsMemberNotNull`)
- 0x00C35140 `?Get@T@@QAEHHH@Z` -> `?GetIntMember_00c35140@T@@QAEHHH@Z` (member:T; family `GetIntMember`)
- 0x00C35150 `?Get@T@@QAEHH@Z` -> `?GetIntMember_00c35150@T@@QAEHH@Z` (member:T; family `GetIntMember`)
- 0x00C36920 `?Do@T@@QAEXPAH@Z` -> `?ForwardToMemberVirtual_00c36920@T@@QAEXPAH@Z` (member:T; family `ForwardToMemberVirtual`)
- 0x00C37A20 `?Hook@T@@QAEXHH@Z` -> `?DoNothing_00c37a20@T@@QAEXHH@Z` (member:T; family `DoNothing`)
- 0x00C37A80 `?Hook@T@@QAEXHH@Z` -> `?DoNothing_00c37a80@T@@QAEXHH@Z` (member:T; family `DoNothing`)
- 0x00C37AB0 `?Get@T@@QAE_NH@Z` -> `?ReturnTrue_00c37ab0@T@@QAE_NH@Z` (member:T; family `ReturnTrue`)
- 0x00C37AC0 `?Get@T@@QAEHH@Z` -> `?ReturnConstant_00c37ac0@T@@QAEHH@Z` (member:T; family `ReturnConstant`)
- 0x00C380D0 `?Do@T@@QAEXPAH@Z` -> `?ForwardToMemberVirtual_00c380d0@T@@QAEXPAH@Z` (member:T; family `ForwardToMemberVirtual`)
- 0x00C39EF0 `?IsSet@T@@QAE_NXZ` -> `?IsMemberNotNull_00c39ef0@T@@QAE_NXZ` (member:T; family `IsMemberNotNull`)
- 0x00C3A0F0 `?IsSet@T@@QAE_NXZ` -> `?IsMemberNotNull_00c3a0f0@T@@QAE_NXZ` (member:T; family `IsMemberNotNull`)
- 0x00C3A2F0 `?IsSet@T@@QAE_NXZ` -> `?IsMemberNotNull_00c3a2f0@T@@QAE_NXZ` (member:T; family `IsMemberNotNull`)
- 0x00C3A500 `?IsSet@T@@QAE_NXZ` -> `?IsMemberNotNull_00c3a500@T@@QAE_NXZ` (member:T; family `IsMemberNotNull`)
- 0x00C3A6E0 `?IsSet@T@@QAE_NXZ` -> `?IsMemberNotNull_00c3a6e0@T@@QAE_NXZ` (member:T; family `IsMemberNotNull`)
- 0x00C3AE50 `?Do@T@@QAEXPAH@Z` -> `?ForwardToMemberVirtual_00c3ae50@T@@QAEXPAH@Z` (member:T; family `ForwardToMemberVirtual`)
- 0x00C3B3E0 `?Do@T@@QAEXPAH@Z` -> `?ForwardToMemberVirtual_00c3b3e0@T@@QAEXPAH@Z` (member:T; family `ForwardToMemberVirtual`)
- 0x00C3D990 `?Get@T@@QAE_NXZ` -> `?ReturnTrue_00c3d990@T@@QAE_NXZ` (member:T; family `ReturnTrue`)
- 0x00C41310 `?Set@T@@QAEXH@Z` -> `?SetIntMember_00c41310@T@@QAEXH@Z` (member:T; family `SetIntMember`)
- 0x00C45140 `?IsNewDestinationGoingToResetNavigation@@YI_NPAVCTCCreatureNavigation@@HPAVC3DVector@@@Z` -> `?Find_00c45140@@YI_NPAVCTCCreatureNavigation@@HPAVC3DVector@@@Z` (free_fastcall; family `Find`)
- 0x00C45280 `?Do@T@@QAEXPAH@Z` -> `?ForwardToMemberVirtual_00c45280@T@@QAEXPAH@Z` (member:T; family `ForwardToMemberVirtual`)
- 0x00C46B50 `?Do@T@@QAEXPAH@Z` -> `?ForwardToMemberVirtual_00c46b50@T@@QAEXPAH@Z` (member:T; family `ForwardToMemberVirtual`)
- 0x00C47890 `?Do@T@@QAEXPAH@Z` -> `?ForwardToMemberVirtual_00c47890@T@@QAEXPAH@Z` (member:T; family `ForwardToMemberVirtual`)
- 0x00C47940 `?Do@T@@QAEXPAH@Z` -> `?ForwardToMemberVirtual_00c47940@T@@QAEXPAH@Z` (member:T; family `ForwardToMemberVirtual`)
- 0x00C48DF0 `?AtLeast@T@@QAEHXZ` -> `?CompareMembersGreaterEqual_00c48df0@T@@QAEHXZ` (member:T; family `CompareMembersGreaterEqual`)
- 0x00C49640 `?M@S@@QAEXXZ` -> `?CallMemberAndCount_00c49640@S@@QAEXXZ` (member; family `CallMemberAndCount`)
- 0x00C49B20 `?AtLeast@T@@QAEHXZ` -> `?CompareMembersGreaterEqual_00c49b20@T@@QAEHXZ` (member:T; family `CompareMembersGreaterEqual`)
- 0x00C4BC10 `?AtLeast@T@@QAEHXZ` -> `?CompareMembersGreaterEqual_00c4bc10@T@@QAEHXZ` (member:T; family `CompareMembersGreaterEqual`)
- 0x00C540E0 `?Hook@T@@QAEXH@Z` -> `?DoNothing_00c540e0@T@@QAEXH@Z` (member:T; family `DoNothing`)
- 0x00C540F0 `?Hook@T@@QAEXH@Z` -> `?DoNothing_00c540f0@T@@QAEXH@Z` (member:T; family `DoNothing`)
- 0x00C54100 `?Get@T@@QAE_NXZ` -> `?ReturnTrue_00c54100@T@@QAE_NXZ` (member:T; family `ReturnTrue`)
- 0x00C6AC10 `?Get@T@@QAE_NXZ` -> `?ReturnFalse_00c6ac10@T@@QAE_NXZ` (member:T; family `ReturnFalse`)
- 0x00C888B0 `?Get@T@@QAEHHH@Z` -> `?ReturnConstant_00c888b0@T@@QAEHHH@Z` (member:T; family `ReturnConstant`)
- 0x00C888C0 `?Get@T@@QAEHHH@Z` -> `?ReturnConstant_00c888c0@T@@QAEHHH@Z` (member:T; family `ReturnConstant`)

**Families.** `?Do@T@@QAEXPAH@Z` x30; `?IsNewDestinationGoingToResetNavigation@@YI_NPAVCTCCreatureNavigation@@HPAVC3DVector@@@Z` x9; `?Hook@T@@QAEXH@Z` x6; `?IsSet@T@@QAE_NXZ` x6; `?Get@T@@QAEHH@Z` x5; `?AtLeast@T@@QAEHXZ` x4; `?Get@T@@QAE_NXZ` x3; `?Get@T@@QAEHHH@Z` x3; `?Get@T@@QAE_NH@Z` x2; `?Hook@T@@QAEXHH@Z` x2; `?Set@T@@QAEXH@Z` x1; `?RotateRight@PKCTRRedblackTree_00c18ad0@@QAEXPAUPKCTRRedblackNode_00c18ad0@@@Z` x1; `?RotateLeft@PKCTRRedblackTree_00c18a80@@QAEXPAUPKCTRRedblackNode_00c18a80@@@Z` x1; `?M@S@@QAEXXZ` x1; `?FindLargestFreeArea@PKCHandleBasedMemoryPool@@QAEPAUSFreeArea_00c28050@@XZ` x1; `_Forward` x1. Each family keeps its other definers; this kit reads "definers reduced", not "cleared".

**Names.** DESCRIPTIVE.tsv adds one line per row, basis `generated:link-only` (template rows: `generated:link-only:template=...`) (the tracker counts these as `generated_linkonly`, apart from proven and hand descriptive names, eda20beeb4). No spelling is in a PDB name set or the symbol map; tier A / C names always win and replace these when evidence turns up.

**Moves.** EXPECTED_MOVES.tsv: 73 rows -> generated_linkonly (predicted, and checked with the tracker on the worktree with the kit's lines applied).


**No move.** 0x00C18A80 (split_unknown), 0x00C18AD0 (split_unknown), 0x00C28050 (split_unknown): the self respells, but the tracker status stays because callers still bind other spellings of the address (it leaves the shared stand-in spelling; those bindings are agent work).
**Left.** 26 (LEFT.tsv; GEN_LEFT.tsv has the generator's own refusals).

## Landing
- Queue subject: `land: 76 generated link-only stand-in names (<stem>_<addr>) for addresses with no name evidence, each one of a shared stand-in spelling (CallMemberAndCount, CompareMembersGreaterEqual, DoNothing, Find, FindLargestFreeArea, ForwardCall, ForwardToMemberVirtual, GetIntMember, IsMemberNotNull, Remove, ReturnConstant, ReturnFalse, ReturnTru), 76 rows, 73 tracker moves to generated_linkonly (GEN kit GEN_V02)`
- Body: `Owner 2026-12-21 "Allow generated names": rows with no name evidence (RP1 R9) that shared one stand-in spelling each take <stem>_<addr>, the stem from the reviewed FAMILY_STEMS.tsv. Identifier-only edits (function or member name), objeq_rename PASS per row on the whole object; descriptive_names basis generated:link-only; the tracker counts them as generated_linkonly. Built at 0fa794a277.`
