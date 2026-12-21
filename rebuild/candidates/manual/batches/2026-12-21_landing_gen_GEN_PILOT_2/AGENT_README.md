# GEN_PILOT_2: 20 generated link-only stand-in names (`<stem>_<addr>`) for addresses with no name evidence; each was one of many rows sharing a stand-in spelling

GEN2 pilot of the generated-names tool, body-hash stems and template-member classes (amendment 2026-12-21; rulings 35870614a5) (owner 2026-12-21: "Allow generated names"; EXTRA_RULES "generated link-only stand-in names for addresses with no name evidence"). Built with `gen_kit2.py` (GEN2 scratch tool) over `respell_batch.py prep / build` at 51180ab2df. **REVIEW** (replaces the held GEN_PILOT_1). Gated at 51180ab2df: `KIT_GEN_PILOT_2_GATES_PASS` (`logs/land_check.log`; owner link 7b: HEAD owner objects 5 LNK2005 lines, kit owner objects 0); FILES.tsv column 6 fresh at 51180ab2df. hpcheck OK (20 rows).

**Problem.** Each self was a stand-in spelling shared by many rows at different addresses (link-first group 1 collision: LNK2005, or callers bound to another body). RP1 found no name evidence for any of these addresses (recipe R9: no PDB set, symbol map, RTTI, string or SDK name), and none has a landed binder of its spelling. GEN2 step 1 compared every body (masked, catalog size, callees checked) with every Ego_r / FableWin function and every named retail row: rows whose body is a known template member X<T>::m with T not determinable take the member as stem and basis `generated:link-only:template=X::m` (several keys: all listed, `*` = descriptive-only); rows where a caller, binder, typed member or same-instance run fixes T went to the agent list; deleting destructors are held.

**Edit.** Identifier tokens of code only (never comments or strings): the free / C function name, or the member name (the class token, a pre-existing stand-in, is kept: renaming it would move other symbols), becomes `<stem>_<addr>`. Stems come from the main-reviewed FAMILY_STEMS.tsv, keyed on (family, masked-body hash, size): behavioural stems for bodies with no template match, the member name for template-member bodies. Each row source gets the `// Leaf:` of the new self and a `// Name:` note (insufficient naming evidence, generated link-only); tests that spell the old identifier are respelt the same way.

**Proof.** Per row, before the kit: HEAD and new text compiled at the row path with the catalog flags; the symbol diff is exactly old self -> new self, and objeq_rename PASSes on the whole object (GEN1 step 3 probe: byte-identical for every symbol shape). respell_batch then proves each row again (objeq_rename, RENAME.tsv).

**Rows (20).** Shapes: c_cdecl 2, free_fastcall 4, member 7, member:T 6, vmember 1.

- 0x0040D850 `?Release@CIVCP@@QAEXXZ` -> `?Release_0040d850@CIVCP@@QAEXXZ` (member; family `Release`)
- 0x0041BCD0 `?Adopt@CIVCP@@QAEXPAUObj@@@Z` -> `?Reset_0041bcd0@CIVCP@@QAEXPAUObj@@@Z` (member; family `Reset`)
- 0x004293DB `?Fixup@T@@QAEPAU1@XZ` -> `?Increment_004293db@T@@QAEPAU1@XZ` (member:T; family `Increment`)
- 0x0042A6C3 `?Assign@CIVCP@@QAEXPBU1@@Z` -> `?SetDynamicCast_0042a6c3@CIVCP@@QAEXPBU1@@Z` (member; family `SetDynamicCast`)
- 0x0043E0A0 `_Forward` -> `_ForwardCall_0043e0a0` (c_cdecl; family `ForwardCall`)
- 0x00441670 `?CActiveFile_OnReadFinished@@YIXPAUCActiveFile@@@Z` -> `?dtor_00441670@@YIXPAUCActiveFile@@@Z` (free_fastcall; family `dtor`)
- 0x004853D8 `?AddChildPrimitive@T@@QAEDXZ` -> `?ReturnZeroChar_004853d8@T@@QAEDXZ` (member:T; family `ReturnZeroChar`)
- 0x004A7EE0 `?Get@T@@QAEHXZ` -> `?GetIntMember_004a7ee0@T@@QAEHXZ` (member:T; family `GetIntMember`)
- 0x004AB570 `?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z` -> `?clear_004ab570@@YIXPAVCTCCarryable@@@Z` (free_fastcall; family `clear`)
- 0x004C3530 `?StdList_Initialize@@YIPAPAXPAPAXPAX1@Z` -> `?Construct_004c3530@@YIPAPAXPAPAXPAX1@Z` (free_fastcall; family `Construct`)
- 0x00685300 `?Hook@T@@QAEXXZ` -> `?DoNothing_00685300@T@@QAEXXZ` (member:T; family `DoNothing`)
- 0x00696710 `?Dest_val@@YIXPAUPair@@@Z` -> `?DestroyCountedPairValue_00696710@@YIXPAUPair@@@Z` (free_fastcall; family `DestroyCountedPairValue`)
- 0x006D36F0 `?Reset@AutoTinyCountedHandle@@QAEXXZ` -> `?Release_006d36f0@AutoTinyCountedHandle@@QAEXXZ` (member; family `Release`)
- 0x006D9E70 `_Advance` -> `_OffsetPointer_006d9e70` (c_cdecl; family `OffsetPointer`)
- 0x0072E630 `?Reset@AutoTinyCountedHandle@@QAEXXZ` -> `?Release_0072e630@AutoTinyCountedHandle@@QAEXXZ` (member; family `Release`)
- 0x007BE66A `?Release@CIVCP@@QAEXXZ` -> `?Release_007be66a@CIVCP@@QAEXXZ` (member; family `Release`)
- 0x007E6CA0 `?Clear@List@@QAEXXZ` -> `?clear_007e6ca0@List@@QAEXXZ` (member; family `clear`)
- 0x00CDCC00 `?TransferOut@CTransferableLong_009e2560@@UAEXPAVCPersistContext@@J@Z` -> `?TransferOut_00cdcc00@CTransferableLong_009e2560@@UAEXPAVCPersistContext@@J@Z` (vmember; family `TransferOut`)
- 0x00D34EF0 `?Get@T@@QAEHXZ` -> `?ReturnConstant_00d34ef0@T@@QAEHXZ` (member:T; family `ReturnConstant`)
- 0x00E1E920 `?Get@T@@QAEHXZ` -> `?GetIntMember_00e1e920@T@@QAEHXZ` (member:T; family `GetIntMember`)

**Families.** `?Get@T@@QAEHXZ` x3; `?Reset@AutoTinyCountedHandle@@QAEXXZ` x2; `?Release@CIVCP@@QAEXXZ` x2; `?Clear@List@@QAEXXZ` x1; `?StdList_Initialize@@YIPAPAXPAPAXPAX1@Z` x1; `?Assign@CIVCP@@QAEXPBU1@@Z` x1; `?CActiveFile_OnReadFinished@@YIXPAUCActiveFile@@@Z` x1; `?Adopt@CIVCP@@QAEXPAUObj@@@Z` x1; `?TransferOut@CTransferableLong_009e2560@@UAEXPAVCPersistContext@@J@Z` x1; `?Fixup@T@@QAEPAU1@XZ` x1; `?AddChildPrimitive@T@@QAEDXZ` x1; `_Forward` x1; `_Advance` x1; `?Hook@T@@QAEXXZ` x1; `?Dest_val@@YIXPAUPair@@@Z` x1; `?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z` x1. Each family keeps its other definers; this kit reads "definers reduced", not "cleared".

**Names.** DESCRIPTIVE.tsv adds one line per row, basis `generated:link-only` (template rows: `generated:link-only:template=...`) (the tracker counts these as `generated_linkonly`, apart from proven and hand descriptive names, eda20beeb4). No spelling is in a PDB name set or the symbol map; tier A / C names always win and replace these when evidence turns up.

**Moves.** EXPECTED_MOVES.tsv: 20 rows -> generated_linkonly (predicted, and checked with the tracker on the worktree with the kit's lines applied).

**Left.** 0 (LEFT.tsv).

## Landing
- Queue subject: `land: 20 generated link-only stand-in names (<stem>_<addr>) for addresses with no name evidence, each one of a shared stand-in spelling (Construct, DestroyCountedPairValue, DoNothing, ForwardCall, GetIntMember, Increment, OffsetPointer, Release, Reset, ReturnConstant, ReturnZeroChar, SetDynamicCast, TransferOut, clear, dtor), 20 rows, 20 tracker moves to generated_linkonly (GEN kit GEN_PILOT_2)`
- Body: `Owner 2026-12-21 "Allow generated names": rows with no name evidence (RP1 R9) that shared one stand-in spelling each take <stem>_<addr>, the stem from the reviewed FAMILY_STEMS.tsv. Identifier-only edits (function or member name), objeq_rename PASS per row on the whole object; descriptive_names basis generated:link-only; the tracker counts them as generated_linkonly. Built at 51180ab2df.`
