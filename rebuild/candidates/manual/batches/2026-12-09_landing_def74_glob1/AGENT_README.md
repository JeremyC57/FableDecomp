# run glob1 (agent DEF74, 2026-12-09): three made-up data globals onto their PDB names (GEnableTutorials, the two PendingLoadedGlyphs cursors, GFastCosTable; GFastArcCosTable in passing)

HAND_TABLE_CHANGES: 0 lines. No header change. Tests unchanged (self-contained models that do not include the row), not shipped. No catalog or descriptive change; relabel.tsv empty. SELF_SYMBOLS: 0 lines. 4 tracker moves. T3_PULL: 0 lines. Base wt_T1B2 at af5aa756af.
Rows (7; rowchk + bchk 2026-12-09: UNMATCHED 0, B pools 0, acctB rows.txt 0, no B claim / B batch, T3 and claims as listed in evidence/ROWCHK.txt): 0040bb30 009a60d0 00aa0090 00aa0fa0 00aa2110 00a9f540 00b01900.

| row | self (old = new) | change |
|---|---|---|
| 0x0040BB30 | `?ProcessPendingTutorials@CUserProfileManager@@QAEXXZ` | data respell (queue p29 line 13882): the row-local `g_tutorialsEnabled` at 0x01375740 becomes the PDB `NGlobalConsole::GEnableTutorials` (?GEnableTutorials@NGlobalConsole@@3_NA |
| 0x009A60D0 | `?Uninitialise@CSystemManager@@QAEXXZ` | data respell (queue acctB_b12b10 lines 14412 / 14413): the row-local `void* g_RegisteredEntryCursor / g_RegisteredEntryLast` at 0x013C5A74 / 0x013C5A78 become the PDB `unsigned long NStreamingFontBankGlobals::g_HeadPendingLoadedGlyphs / g_TailPendingLoadedGlyphs` (Ego_r.pdb + FableWin.pdb publics, already bound by 0x009A2000) |
| 0x00AA0090 | `?CalcBlendedMeshTransformations@C3DAnimationManager@@QAEXABVC3DAnimationBlendState@@0MPBVC3DVector@@ABVC3DMesh2@@PAVCMatrix4x4@@K_N@Z` | data respell (queue land1011cr line 8888): the row-local `g_CosTable` at 0x013CD550 becomes the PDB `GFastCosTable` (?GFastCosTable@@3PAMA |
| 0x00AA0FA0 | `?CalcBoneTransformation@C3DAnimationManager@@QAEXABVC3DAnimationBlendState@@ABVC3DMesh2@@KAAVCMatrix3x4@@AAVC3DVector@@@Z` | data respell (queue land1011cr line 8888): the row-local `g_CosTable` at 0x013CD550 becomes the PDB `GFastCosTable` (?GFastCosTable@@3PAMA |
| 0x00AA2110 | `?CalcBlendedBoneTransformation@C3DAnimationManager@@QAEXABVC3DAnimationBlendState@@0MABVC3DMesh2@@KAAVCMatrix3x4@@AAVC3DVector@@@Z` | data respell (queue land1011cr line 8888): the row-local `g_CosTable` at 0x013CD550 becomes the PDB `GFastCosTable` (?GFastCosTable@@3PAMA |
| 0x00A9F540 | `?CalcMeshTransformations@C3DAnimationManager@@QAEXABVC3DAnimationBlendState@@PBVC3DVector@@ABVC3DMesh2@@PAVCMatrix4x4@@K_N@Z` | data respell (queue land1011cr line 8888): the row-local `g_CosTable` at 0x013CD550 becomes the PDB `GFastCosTable` (?GFastCosTable@@3PAMA |
| 0x00B01900 | `?AddToBoundingSphere@CPSCRenderMesh@NParticleEngine@@UAE_NAAVC3DBoundingSphere@@MAAVCParticleSystem@2@ABV?$CParticleUpdateParameters@KK@2@@Z` | data respell (queue land1011cr line 8888): the row-local `g_CosTable` at 0x013CD550 becomes the PDB `GFastCosTable` (?GFastCosTable@@3PAMA |

## What
Three made-up data spellings (four addresses) become their PDB names in every landed binder; a fifth name is fixed in passing.
- 0x01375740 `g_tutorialsEnabled` -> `NGlobalConsole::GEnableTutorials` (row 0x0040BB30, the only binder).
- 0x013C5A74 / 0x013C5A78 `void* g_RegisteredEntryCursor / g_RegisteredEntryLast` -> `unsigned long NStreamingFontBankGlobals::g_HeadPendingLoadedGlyphs / g_TailPendingLoadedGlyphs` (row 0x009A60D0, the only binder; the row only stores 0, so the type change moves no byte).
- 0x013CD550 `g_CosTable` -> `GFastCosTable` (rows 0x00A9F540, 0x00AA0090, 0x00AA0FA0, 0x00AA2110, 0x00B01900: all five code users).
- In passing, the same five rows: 0x013CB530 `g_ArcCosTable` -> `GFastArcCosTable` (the first gate pass showed the witness stage asking for a hand table line for `?g_ArcCosTable@@3PAMA`, which the table does not hold; relsym counted it as 5 problems at HEAD, 0 now). No table line changes for it: the old spelling has none, the new one is bound (witness 00a4d770).

## Evidence / inference
- Names: evidence/PDB_names.txt. All five are S_PUB32 in Ego_r.pdb and FableWin.pdb (two PDBs) and are in the Ego_d carved set; each is already bound in the table by another landed row (witnesses 0040b790, 009a2000, 00afcc30, 00a4d770). Types from the mangled names (bool, unsigned long, float[]).
- Nothing inferred. Bytes are unchanged (same relocation targets, new symbol text only).

## Not done / inherited
- 0x009A60D0 keeps `g_RegisteredEntries` (0x0138E074) and `g_RegisteredEntryCount` (0x0129AB30): made-up names, no queue line, not researched here (flag F-DEF74-1).
- `g_ArcCosTable` is still declared by seven rows outside this run (00a22590 00a9eb90 00aa3c50 00aa3390 00aa3560 00b03ca0 00b05620; census file). No table line holds it, so nothing is left dangling; queue line 11699 stays partial until they are respelled (next run arccos if context allows).
- pk NEQ at 0x00AA0FA0 / 0x00AA2110 (three vector<unsigned long> COMDAT copies) are HEAD's (postsim: debt also in HEAD / RN564-2 leafref).

## Table (TABLE_CHANGES, 4 lines: 4 deletes, 0 adds)
- delete `?g_tutorialsEnabled@@3_NA` -> 01375740 (witness 0040bb30)
- delete `?g_RegisteredEntryCursor@@3PAXA` -> 013c5a74 (witness 009a60d0)
- delete `?g_RegisteredEntryLast@@3PAXA` -> 013c5a78 (witness 009a60d0)
- delete `?g_CosTable@@3PAMA` -> 013cd550 (witness 00a9f540)
- Census before the deletes: evidence/CENSUS_only_binder.txt (grep of each old identifier over rebuild/src + rebuild/include, worktree and main, code positions): every code user is a row of this run unless the fragment above says otherwise.

## Queue lines (evidence/QUEUE_STATUS_diff.txt, main tracker before v after)
- 8888 | land1011cr | 013cd550 | ?GFastCosTable@@3PAMA | partial -> closed
- 11700 | landB1120b17 | 013cd550 | ?GFastCosTable@@3PAMA | partial -> closed
- 13882 | p29 | 01375740 | ?GEnableTutorials@NGlobalConsole@@3_NA | partial -> closed
- 14412 | acctB_b12b10 | 013c5a74 | ?g_HeadPendingLoadedGlyphs@NStreamingFontBankGlobals@@3KA | partial -> closed
- 14413 | acctB_b12b10 | 013c5a78 | ?g_TailPendingLoadedGlyphs@NStreamingFontBankGlobals@@3KA | partial -> closed

## Gates (evidence/)
- Non-strict: RELOCATION_MATCH PASS head 7, new 7, after 7 of 7 rows. Strict: head 5, new 5; verdict lines identical at head and new (R-NFB11-3: strict exactly as at HEAD).
- relsym: head `relsym: 7 objects, 5 problems, 0 vftables unbound at the retail address`; new `relsym: 7 objects, 0 problems, 0 vftables unbound at the retail address`; after `relsym: 7 objects, 0 problems, 0 vftables unbound at the retail address`.
- pk (main tables + run): 3 distinct NEQ: 00464931 `?resize@?$vector@KV?$allocator@K@std@@@std@@QAEXIABK@Z`, 0046496f `?erase@?$vector@KV?$allocator@K@std@@@std@@QAEPAKPAK0@Z`, 00464ace `?_M_insert_overflow@?$vector@KV?$allocator@K@std@@@std@@IAEXPAKABKABU__true_type@2@I_N@Z` (each also at HEAD: PK_WORKTREE.txt head column; postsim). postsim holds: 0.
- purity: ## crawl/purity.py classify, HEAD (orig/) / new (rows/): 0040bb30 genuine/genuine 009a60d0 genuine/genuine 00aa0090 retail_asm/retail_asm 00aa0fa0 retail_asm/retail_asm 00aa2110 retail_asm/retail_asm 00a9f540 retail_asm/retail_asm 00b01900 retail_asm/retail_asm
- passchk: passchk: 0 bad; ppcheck: 7 same / 0 DIFF; vtgate2 / vtmi: all OK.
- land_check pre: PASS pre: /tmp/claude-0/-home-user-FableDecomp/40effb6c-294b; rest: PASS (after the claim check).
- witness: {'reproduced': 12, 'reproduced_leaf': 12, 'table_lines': 12}; missing pairs: 0.
- Tracker (main, fresh before): 01375740 split_fixable -> agree_pdb; 013c5a74 split_fixable -> agree_pdb; 013c5a78 split_fixable -> agree_pdb; 013cd550 split_fixable -> agree_pdb.
