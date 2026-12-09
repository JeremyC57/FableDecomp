# agent DEF77 hand-back (2026-12-09, naming lane, account A)

Work dir: this directory. Base: wt_T1B2 at 005cac7000. No git was run (shim); nothing was written outside this directory. Each run was handed back by message when closed.

## Hand-backs
| run | rows | what | tables | tracker / queue (measured on main) | state |
|---|---|---|---|---|---|
| cbb | 00b86a10 | RN76-1 as one run: the row is re-identified as CEngineScreenEffectDisplacementRenderer::CaptureBackBuffer (Ego_r + FableWin); self, class, catalog label (relabel.tsv) and both binders (0x01436E1C NEngineInternal::GPDisplayManager, 0x009BF5E0 CDisplayManager::CopyBackBufferToTexture) | 2 deletes; header add-only opt-in; test shipped | 00b86a10 standin -> agree_pdb; 01436e1c split_fixable -> agree_pdb; line 8889 closed | landing-ready, all gates pass |
| tm3 | 00463334 00475026 0047550f | the TransferMap trio: 0x009E2560 callee -> CPersistTraitsSLONG::TransferOut; the T3 nf291 port inside 00475026 (GFSerialiseMapBinaryIn / Out PDB templates); the STLport _M_increment callee in 00475026 / 0047550f | 3 deletes | 004314c8 split_fixable -> agree_pdb; line 8148 closed | HELD pending RN77-1: gates pass, but land_check pre stops on the nf291 hold (rest with REL=nf291 passes). The brief asked for the nf291 port and the trio as separate runs; I merged them because both edit 00475026. nf291 0x0043151d is only half done (binder ported, self row not): with T3_PULL alone land_check still holds 00475026 until that line is rewritten (T3_REWRITE.tsv) |
| gsd | 009f0240 009f02c0 009f02f0 | GetSectionDesc self + two binders onto engine/CCodeSectionManager.h and the PDB spellings; static `desc`; the map find under its self row's spelling | 4 deletes, 2 adds; DESCRIPTIVE_NAMES 2 lines | 009f0240 split_fixable -> agree_pdb; 013caa54 split_unknown -> agree_descriptive; lines 3947 3948 3949 3961 closed | landing-ready, all gates pass; needs the two DESCRIPTIVE_NAMES.tsv lines applied by hand (data addresses; RN77-2), else 013caa64 regresses to agree_unverified |

## Verified (ran it / read it)
- Ownership of every row: rowchk + bchk + bchk2 (evidence/ROWCHK.txt = OWNERSHIP.txt per run). No B trace on any of the 7 rows.
- Bytes: every row RELOCATION_MATCH + test PASS at head, new and after-tables; copycmp HEAD object v new object per row: differing sections have equal bytes, equal relocation offsets and types, symbol substitutions only.
- Identity of 0x00B86A10: the public at the byte-matching function in ego_r.exe (0x00A2D560) and at the matching debug function in FableWin.exe (0x02DBA910, through its incremental-link thunk), the seven-caller order pairing, the Ego_r layout (runs/cbb/evidence/IDENTITY.txt; tools/pdbcallers.py).
- Names: every new spelling read from the new objects with llvm-nm and looked up in the Ego_r / FableWin publics (evidence/PDB_names.txt per run); the static `desc` in both symbol streams.
- Compile censuses at HEAD (census3.py): cbb 1 source, tm3 186 sources, gsd 50 sources. The gsd census found the third binder 0x009F02F0 that the table line did not show.
- Gates per run: allgates (after-tables grade, relsym, pk worktree + main tables, ppcheck, vtgate, purity, passchk, land_check pre + rest, postsim, tracker on main, witness), mainchk (all rows equal main when measured), ppid for the cbb header (26 includers same).

## Inferred, not proven
- cbb: that the coordinator's relabel step changes the catalog Module / label as it did for def71_ctex (the STANDIN_LEAF warning in GRADE_new / GRADE_after quotes HEAD's catalog; graded once with a relabelled payload: GRADE_relabelled_st.txt).
- tm3: that nothing outside the 186 census sources binds another spelling at 0x0043151D / 0x004314C8.
- gsd: the STLport find spelling at 0x009F0D90 is the landed self row's Leaf line (no PDB has STLport instances); the scope ordinal `?4` of the static `desc` is this compile's (and row 0x0122A940's), not a PDB fact.
- Tracker moves were measured against main as it stood at gate time (runs to2..to4 / rvb / rel / ip were landing); they can differ by the time of landing.

## Not started
- Scope 2 rest: the T3 nf303 0x009E2560 pull and the 0x009E2560 self respell (need to1..to4 and tm3 landed: a newer HEAD).
- Scope 3 rest: 0x009F0E30 / 0x009F0D90's second spelling (row 0x009F03B0's CodeSections views) and row 0x009F1560's Erase stand-ins.
- Scope 4 (qcand.py not rerun), scope 5 (0x0070A570 re-port). See HELD.tsv.

## For the successor
- runwork/chain.sh <run> does regrade + allgates + copycmp + queue status + mainchk and cleans up; a run takes 1 to 4 minutes now. `REL=<t3 source>` in front releases a T3 line the run resolves (land_check rest only; pre still shows the stop).
- tools/pdbcallers.py <exe> <va>: rel32 callers in ego_r.exe / FableWin.exe; with the publics dump it maps a retail function to its PDB name by call-site order.
- tools/finx.sh <run> adds evidence/GATES.txt and OWNERSHIP.txt; fin.sh writes the README from NOTES_FRAGMENT.md (fix the "old = new" header and the relabel sentence by hand when a self changes).
- A descriptive-name change needs x/<run>_descriptive_names_after_main.tsv before qstat.sh (trkrunm picks it up); shipped as DESCRIPTIVE_NAMES.tsv in the run dir (the batch form).
- x/trk_before and x/trkm_before are deleted (disk); allgates rebuilds the main one.
