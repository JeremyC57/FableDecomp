# agent DEF75 hand-back (2026-12-09, naming lane, account A)

Work dir: this directory. Base: wt_T1B2 at d25509e7fb. No git was run; nothing was written outside this directory. Each run was handed back by message when closed.

## Runs (5, 33 rows), all RELOCATION_MATCH + test PASS at head / new / after, allgates run, land_check pre + rest PASS, postsim holds 0
| run | rows | what | tables | tracker / queue | state |
|---|---|---|---|---|---|
| envdef | 00b54890 00b54e30 00b625e0 00b72180 00b751f0 00b77370 00be9920 | RN74-2 (a): g_pEngineEnvironmentDef -> NEngineInternal::GPEnvironmentDef; folded in: GPDisplayManager (00b54e30), GPEngineWorldMap (00b54890, 00b54e30; existing header opt-in) | 1 delete + 1 hand add (witness move to B's 00b53f60) | no move; line 10122 stays partial | handed back; strict differs from HEAD by 7 RELOC_NAME warnings (stale label, LABEL_FIXES.tsv) |
| rn741 | 0069e980 00435530 (+ both tests) | RN74-1: 0x013B7D70 is GWorldFrame (research), g_RenderFrame_013b7d70 respelled | 1 delete | 013b7d70 -> agree_pdb; line 12517 refuted | handed back |
| fina | 008c55b0 008c8f70 008c91e0 008cd820 008cda30 008cf610 008cf700 008ec470 008ec700 008f47e0 | FinishAction base -> protected virtual (MAEXXZ); ten selfs QAEXXZ -> UAEXXZ | 1 delete; SELF_SYMBOLS 10 | 11 moves; lines 894 3873 3888 7593 12970 13811 closed | handed back; RN75-1 (five short vtable copies grow a slot) |
| cdef | 005d9630 005d96a0 005d9730 005d9830 005d9870 005d98f0 005d9930 005d9970 005d9c60 | CacheDef -> private static (CI) in nine of eleven binders | none | none (two binders held) | handed back |
| occm | 00babf70 00b9a4a0 00b91140 00b92450 00b936e0 | g_pPrimitiveOcclusionManager (two spellings) -> NEngineInternal::GPPrimitiveOcclusionManager | 2 deletes | 01436e58 -> agree_pdb; line 7126 closed, 2375 superseded | handed back |
No run changes a header, the catalog or descriptive_names. Landing order: any (no shared row or table line).

## Verified (ran it / read it)
- Every row: rowchk + bchk + bchk2 (bchk2 greps every file of every acctB / hand3c / landB batch and tells a landed payload row from a mention): none is B's, UNMATCHED or in the B authoring pool. 00b53f60 is B's (positive control) and untouched.
- Bytes: copycmp (HEAD object v new object, all non-debug sections) for every row of every run: leaf bytes equal, relocation offsets and types equal, only the named symbol substitutions; the one exception is fina's five grown stand-in vtables (RN75-1); fina's renamed selfs are paired old -> new.
- Names: every new spelling is S_PUB32 in Ego_r.pdb and FableWin.pdb (evidence/PDB_names.txt per run).
- RN74-1: PDB section offsets of both names in both PDBs; byte scan of ego_r.exe / FableWin.exe DoRender, CView3DBase::Render, CMainGameComponent::Render / UpdateForcedTickSpeed for the two globals' addresses (runs/rn741/evidence/PDB_BUILD_USERS.txt).
- Compile censuses for fina (201 sources), cdef (28), occm (31) at HEAD; new-object symbol lists for fina / cdef.
- Main re-read at each hand-back: every run row's HEAD source and test byte-equal in main (evidence/MAINCHK.txt).
- F-DEF75-2: read in naming_status.py and the row's Leaf line.

## Inferred, not proven
- envdef: that 00b53f60 is the only OTHER user of g_pEngineEnvironmentDef is an identifier grep (worktree + main). That B's row emits exactly the old symbol is verified by compiling it (evidence/CENSUS_B_row_00b53f60.txt).
- fina / cdef census candidate lists are greps (files naming the class and the member); a binder under a different class spelling would be missed; no other table spelling exists, but untabled spellings do occur (g_pEngineWorldMap).
- F-DEF75-2's 409 lines: string relation only.
- NOPRECHECK = HEAD condition: read from the witness tool's pre-check code, not rerun on HEAD sources.

## Not started (see HELD.tsv)
GPDisplayManager / GPEngineWorldMap remaining binders; 0x009E2560 TransferOut family; 0x009F0240 / 0x009F02C0 GetSectionDesc; 0x009F0E30 / 0x009F0D90; 0x0070A570 re-port; CTCFineDialogue / 0x0093D580.

## For the successor
- Cost: a respell run is ~8 minutes wall (grade 1-2, allgates 4-5, cpc 1). Chain them in one background command and poll a done-file.
- New tools here: bchk2.sh (full B check), mainchk.sh (main v orig), copycmp.py + cpc.sh (HEAD v new object proof), frameuse.py (PDB-build byte scan). x/keep/cdef/ holds the two held cdef sources.
- Always compile-census before an access / virtual fix (F-DEF75-1).
- A row whose base member must become virtual changes any stand-in vtable the row emits: check copycmp for `??_7` sections.
