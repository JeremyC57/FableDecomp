# C_NHARD_4 (with C_NHARD_11 and C_NHARD_8), lane 2, prepared 29 Dec 09:46, HEAD dd6956f607
Folder: lanes/CB2/r/C_NHARD_4. Tables and logs: lanes/CB2/extra/C_NHARD_4. State: CURED 29 Dec 10:31 (see the end), NEEDS_MAIN for the prekit lines, then only the build is left.
- 64 rows (in.txt), 113 name pairs (pairs.tsv = HAND0.tsv), 38 homes with another name. No local class is left (localdefs empty).
- Five shared headers, one new switch each, off by default (inc/engine, diffs in swarm/hdr/C_NHARD_4): CMusicManager.h, CTCBuyableHouse.h, CParticleEmitter.h, CParticleSystem.h, CPSCBase.h. Readers: 501 rows, 0 differ. C_NTEXT_10 changes CPSCBase.h and CParticleSystem.h at other lines; its CPSCBase switch declares the same SetUpdateStarted.
- Left out, HEAD's text stays, drafts in dropped/: 00770350 00770790 006dba50 006e2570 006c3a70 006c3ac0 (reasons in the README and in tmp1/ord/BACK.tsv).
- Results: chain.out CHAIN_DONE (09:34), exe.txt and retail.txt 64 of 64, copies NEW 0, lmod OK, outclash 0, newdef 0, sd7 0, tests 64 PASS, controls 243 of 243 caught (006be080 run a second time after its control was pointed at the header), pre2.out all 0.
- README text: readme.txt (made by mk.sh from rd.py; tables from extra/). NAMES file for exe.py and retail.sh: new_datum.tsv.
Questions for main:
1. The five header diffs.
2. prekit.ok.proposed: 11 lines (9 NO PAIR: every one of these calls lies in Fable.exe behind the end of the landed function it is put down to, measured on the call sites; 2 KIT ROWS: 006e2570 left out, 00aee9f0 belongs to C_NTEXT_5). It is NOT in force; main copies it to prekit.ok if it agrees.
3. MODEL_TESTS.tsv: 0076e6a0 (no test can link its object) and 7 rows whose text changes in names only.
4. 006be080 keeps HEAD's helper GetWideText, now with a comment that calls it scaffolding, because 00415d90 is a strong home. FableWin.pdb has it inline (lib_definition_string.hpp line 67): make 00415d90 pick-any?
Not run: the build, the gate, go.sh (rk1, rk2, hp).

## Cure, 29 Dec 09:55 to 10:31 (all nine points of the checker were true; none is open but the ones named)
- 00770810, 00770990: ctl.py takes the flags from the catalog now (both /Gr) and stops if a Flags line says otherwise. Run again: 12 of 12 caught; controls.tsv and ctl_all.txt written again, 243 of 243.
- 004c3760: comment names the two real calls (0x004BFE3C in ClearMeshEffect, 0x004C3DFB in 0x004C3DF0), SetPMeshEffect is gone.
- 00770d60: the Pick-any line is gone (the object holds no _List_base::clear).
- README: home 0x0076FDE0 has 30 bytes; the sentence on 0x006BF6A0 names its three callers rightly. swarm/NEW_UNUSED.tsv has a correction line: mode s gives a copy of 28 bytes, which also differs from the home, and an own function of 27 bytes (not 80; 80 is the right length).
- 006bf500: 107 bytes. 00560720: 508 bytes (0x1FC). 006c0fd0: bit 4 is LevelPersistent; found besides: its length line said 384, now 374. The lengths in all 64 head comments were compared with Fable.exe by script (cure/len.py).
- 16 homes strong to pick-any: 16 lines in swarm/MAY_WANTED.tsv, six with the line in FableWin.pdb.
- Only comments changed in the five sources, so no own byte. Controls of these five run again too: 24 of 24.
- On the final texts: chain.out CHAIN_DONE (10:27); exe.txt and retail.txt 64 of 64; copies NEW 0; lmod OK; localdefs empty; outclash 0; newdef 0; sd7 0; KIT_TESTS 64 rows, 0 not PASS; header readers 501 rows, 0 differ; pre2.out clean but for the 11 prekit lines (10:30).
- The five header diffs are the ones main accepted at 09:00, unchanged. After C_NTEXT_10 has landed the finish step writes SetUpdateStarted in CPSCBase.h once under both switches (OVERLAP.tsv).
- No header changed in the cure. Not run: the build, the gate, go.sh (rk1, rk2, hp).

## Second cure, 29 Dec, answers of 10:01/10:02 worked in (no build, no gate)
- 73 rows. New: 00415d90 (inline, pick-any), 006e11a0, 006e2570 (thin row of 006e11a0), 00aee9f0 (shared headers, no own class), 006614f0 006dfda0 006e1b10 (thin rows of 00aee9f0, pick-any), 00415d70 00415dd0 (run along, files as at HEAD). 006be080 calls CDefString::ToWideString, GetWideText is gone.
- Headers: two more switches, FABLE_RETAIL_PARTICLE_EMITTER_CURRENT_POS_INLINE and FABLE_RETAIL_CPARTICLESYSTEM_ISDEAD; diffs in swarm/hdr/C_NHARD_4.
- Chain CHAIN_DONE: trial 73 equal, tests 73, copies NEW 0, sd7 0, header readers 501 without a difference. exe.py 73 of 73, retail.sh 73 EQUAL. Controls 291 of 291 on 64 rows (54 of them on the 10 rows of this round, 237 on 54 rows from the earlier runs).
- prekit.ok holds the nine accepted lines (one wrong letter: stops).
- 11:30: 00aed2f0 joined (GetPosition is GetCurrentPos, nothing else; its test gets the new name). 74 rows: chain CHAIN_DONE, exe.py 74 of 74, retail.sh 74 EQUAL, prekit fits the nine lines, outside includers 0. LATER_ROWS.tsv has a line for C_NCURE_21. KIT READY, no build run.
