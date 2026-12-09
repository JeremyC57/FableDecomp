# agent DEF76 hand-back (2026-12-09, naming lane, account A)

Work dir: this directory. Base: wt_T1B2 at 02a2b04326. No git was run (shim); nothing was written outside this directory. Each item was handed back by message when closed.

## Hand-backs
| item | rows | what | tables | tracker / queue | state |
|---|---|---|---|---|---|
| runs/qstat_tool | - | naming_status.py QUEUE_STATUS uses the resolved self symbol (RN75-2); two variants | - | totals unchanged (rec.json identical) | variant A landed by the coordinator; B filed for the owner |
| dm | 00bea110 00b2cb40 00b5a160 00b99d90 | 0x01436E1C: three made-up spellings -> NEngineInternal::GPDisplayManager | 3 deletes | no move (00b86a10's stand-in line stays; line 8889 partial) | handed back |
| wm | 00b77e20 00b63010 | 0x01436E8C: two stand-ins -> NEngineInternal::GPEngineWorldMap | 2 deletes | 01436e8c -> agree_pdb; lines 9903 12521 closed | handed back |
| to1 | 0040e910 0040f970 004b8680 00685860 007ad7d0 006859f0 0057f95e | 0x009E2560 callee -> CPersistTraitsSLONG::TransferOut (three stand-in spellings) | 3 deletes | none | handed back |
| to2 | 0040fba0 0040fa20 004aa410 004cbd30 004cbe00 0057f78f 005cc6c0 005d8185 | same, pointer-form TransferOutLong | none | none | handed back; land before to3; 1 test shipped |
| to3 | 00614080 00614290 006c7960 006c78f0 006d3880 00755a30 00405a10 | same, rest of pointer form + the line | 1 delete | none | handed back; 3 tests shipped |
| to4 | 004aa340 0077fdc0 007b41a0 00cdcc00 00cdcf60 | same, TransferOut_009e2560 | 1 delete | none | handed back in the final report; any order; gates clean |
No run changes a header, the catalog, descriptive_names or a self symbol.

## Verified (ran it / read it)
- Ownership of every row: rowchk + bchk + bchk2 (every file of every acctB / hand3c / landB batch; landed row v mention). One mention only (00bea110 inside B's payload text for 00b53f60).
- Bytes: every row RELOCATION_MATCH + test PASS at head, new and after-tables; copycmp HEAD object v new object for every row: differing sections have equal bytes, equal relocation offsets and types, one symbol substitution each.
- Names: both new spellings and the TransferOut spelling are S_PUB32 in Ego_r.pdb and FableWin.pdb (evidence/PDB_names.txt per run); new objects read with llvm-nm.
- Compile censuses at HEAD: 215 sources for the two NEngineInternal globals, 106 for 0x009E2560 (evidence/CENSUS_compile.txt).
- Tracker patch: before / after of every output file for both variants on wt_T1B2; main's naming_status.py equals variant A after the coordinator's landing (cmp).
- Gates per run: allgates (after-tables grade, relsym, pk worktree + main tables, ppcheck, vtgate, purity, passchk, land_check pre + rest, postsim, tracker on main, witness), mainchk.

## Inferred, not proven
- That no source outside a census list binds a further spelling: the lists are greps (plus header includers for the worldmap); the argument is that the table has no other line at the address and an untabled symbol cannot grade RELOCATION_MATCH.
- 00b86a10's identity and the PDB name of its callee 0x009BF5E0 are taken from the queue line and DEF74's flag, not re-derived.
- The three held TransferMap rows: graded in the 8-row to4 pass only; no gate pass exists for them as a run.
- Tracker variant B's 232 lines: tracker status of each address read from rec.json, objects not inspected.

## Not started
Scope 4 (0x009F0240 / 0x009F02C0 GetSectionDesc, 0x009F0E30 / 0x009F0D90), scope 5 beyond the above (qcand.py not rerun), scope 6 (0x0070A570, CTCFineDialogue, 0x0093D580). See HELD.tsv.

## For the successor
- A respell run costs about 8 minutes of gates; chain runs in one background command (runwork/chain2.sh) and wait on the done-file with a background until-loop.
- Census first, with tools/census3.py (absolute paths). Grep lists were wrong in both directions here (FLAGS F-DEF76-6).
- Check `grep -l "LINKED test"` on a row's test before a callee respell (F-DEF76-7) and run land_check pre early on any row a T3 line mentions anywhere (00475026 cost a regate).
- tools/to_edit.py did the 30 TransferOut edits; tools/fin.sh writes the README; tools/mkres.py takes self_override.json.
- x/keep/: 00b5a160_header_form.cpp (the header port that fails the clang gate), to4_tmap/ (three held sources).
