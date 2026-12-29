# C_GETSUBDEF_3: BUILT at 6f19eb851e, stage sha d86974175207435beddcc50742ca39681695383c, 35 files, 16 rows (29 December)
Next: main reads, then the gate. Do not touch codex_review/kits/C_GETSUBDEF_3, lanes/CB3/b/C_GETSUBDEF_3, runb_C_GETSUBDEF_3 until it has landed. Logs: lanes/CB3/sh2/buildg3.out, fin_C_GETSUBDEF_3.log, close_C_GETSUBDEF_3.out, g3j (all checks on the new base), C_GETSUBDEF_3.pb.log; kit logs retail.tsv, exe.txt, HEAD_PAIRS*. Tracker trial: C_GETSUBDEF_3.fin/trk.out.
Open for C_NTEXT_7: 0041e6d3 calls 0x005F4519 with W4EHeroAbility; the PDBs have ?AssignAbilitySwappingPC@CTCInventoryAbilities@@QAEXJKJPAVCComponent@NUISystem@@0@Z.
Below: the state before the build.
# C_GETSUBDEF_3 (lane 3), 29 December: READY TO BUILD after the cures, nothing built. The coordinator reads the four header diffs first
- Base 6abb1be221 (PIN; basesame: none changed). BASE.tsv: 16 rows, 4 headers (two new: CAtmosProcess.h, CSoundThemeDef.h).
- Input lanes/CB3/in/C_GETSUBDEF_3, README lanes/CB3/sh2/README_C_GETSUBDEF_3.md, header diffs swarm/hdr/C_GETSUBDEF_3 (4, text as in in/KIT/hdr).
- Cured: all nine must_fix faults of the checker, also 10 and 11, and three more (005c770c WC_HEAVY / WC_LIGHT, IS_THING_ALIVE of 005c3180 from engine/ThingAlive.h, GetTC in 008954a0).
- Checks on the final sources, all in sh2/g3i: retail.tsv (16 EQUAL, copiesonly --retail), vtpre, uckpre (0 NEWDIFF), ut3_n / ut3_h (12 / 25 used and different, 0 new), calltgt (NEW 0), sd6b_t (clashes 0), clash_t (2 HEAD pairs), slots, leaf, lm, hdrpol, off.out (10, 4, 153, 171 readers, 0 differ), rt2.out (11 rows), localclasses.txt, pdb_records.txt. Tests d1/pt_C_GETSUBDEF_3.log.
- rt2 of 008c0900, 008f3020, 008f3100 and rt41 of 0041e6d3 stand in sh2/g3e and hn/own_0041e6d3: these sources and tests have not changed since.
- sd6b.out reads an old tree (wt_gen): void; sd6b_t.out counts.
- 006ea5f0: `PeekTC(TCI_CARRYING, &carrying)` with two arguments on purpose: the short form leaves an unused copy that differs from its home 0x0059422B.
- Tests: hn/tests7.py -> hn/mkt.py; 0041e6d3 only by hn/own_0041e6d3/make.py.
- Open for later, both HEAD's text: no shared header has NSoundDefines::EGainBits (006b1f30) or EPhysicsInteractionType (008c89d0); CRegionDef in 006b1f30 needs a switch for the type of ReverbEnvironmentType.
- FINISH: ticket lane3; start sh2/afterg3.sh (written, never run) as in HOWTO step 7; read C_GETSUBDEF_3.pk5.txt; fill @BUILT@ in the README; put HEAD_PAIRS.tsv and HEAD_PAIRS_CONTROL.txt from sh2/hp_C_GETSUBDEF_3 into the kit's logs; close.sh; give the ticket back.
- FINISH 01:35: ticket lane3 taken, base 6f19eb851e, all checks again in sh2/g3j (good), in/KIT/EXPECTED_ADD.tsv (5 moves, measured by C_GETSUBDEF_3.fin/trk.sh), build by sh2/afterg3.sh running (sh2/buildg3.out).
