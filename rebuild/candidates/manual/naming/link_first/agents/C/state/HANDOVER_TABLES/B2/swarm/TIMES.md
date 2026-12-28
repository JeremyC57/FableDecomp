# Real minutes per step, kits of machine 2 (lanes CB3, CD2, gate lane GATE), 25 to 28 December 2026

Taken 28 December, 21:06 UTC. 63 full gates that passed, 61 of them with build logs. Scripts and raw data: swarm/times/ (t.py, fit.py, more.py, d2.json).

## Short answer
- For a kit of n rows on this machine, fitted (seconds):
  - build line, start to stage sha: **294 + 14.0 n + 0.011 h** (h = readers of the changed headers)
  - full gate: **93 + 3.5 n + 0.019 h + 0.013 p** (p = files the orphan step must preprocess again after other landings)
  - together **about 6.5 min + 0.29 min per row + 0.5 min per 1,000 readers**. The build line is the large part, not the gate.
- The other account runs the same full gate again when it lands the kit: 97 + 3.6 n + 0.017 h s, plus 94 s around it (medians).
- Fixed cost per kit: 6.5 min here and 3.2 min at landing, 9.6 min in all. Joining two kits saves that once, three kits twice. Rows cost the same either way.
- Elapsed, start of build to landing: median 41 min. Fit over the 54 kits under 90 min: 30 min + 0.4 min per row (R2 0.48). About 20 of the 30 fixed minutes are hand-overs, not machine time.
- Size: up to 114 rows are proven in one gate here. No limit was found in the scripts. Up to 521 rows passed elsewhere. Suggested: 100 rows, up to 200 when only names change (last section).

## Kits
Build = LEFT.tsv of the kit less 27 s, to build.log. Chain = to end of chain.log (step 6, post, pk5, 4c, 4d, 6b). Pre-check = to pb.log. Closing = to shas.txt; it can hold hand time. `*` = the pre-check was run again later, the number holds waiting. Readers = "includers" in build.log / in step 4b of the gate. Waits in minutes: a = sha to the "for reading" commit, b = that commit to gate start (reading by C's main session), c = gate end to "stored", d = stored to "queue", e = queue to landing commit (holds the second gate).

| kit | rows | files | headers changed | readers build / gate | build | chain | pre-check | closing | gate min | second gate min | a | b | c | d | e |
|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|
| C_CTCTAB_4 | 61 | 105 | 19 | 178 / 159 | 5.4 | 4.3 | 2.6 | 3.4 | 4.8 | 4.4 | 2 | 7 | 3 | 2 | 6 |
| C_CTCPHYS_1 | 30 | 61 | 5 | 1542 / 1408 | 3.8 | 3.1 | 2.5 | 1.8 | 3.6 | 3.6 | 1 | 9 | 2 | 2 | 5 |
| C_CTCTAB_2 | 59 | 135 | 17 | 392 / 370 | 6.4 | 5.1 | 35.8* | - | 5.3 | 5.5 | 1 | 27 | 2 | 2 | 7 |
| C_SCRIPTSLOTS_1 | 87 | 118 | 24 | 413 / 373 | 6.2 | 6.8 | 3.1 | 6.3 | 4.8 | 6.5 | 1 | 15 | 4 | 2 | 19 |
| C_CTCTAB_6 | 77 | 177 | 23 | 899 / 845 | 6.7 | 6.6 | 8.2* | 5.3 | 7.0 | 8.5 | 1 | 7 | 2 | 2 | 16 |
| C_SCRIPTBIND_1 | 46 | 90 | 0 | 0 / 0 | 3.9 | 3.9 | 2.4 | 4.8 | 4.8 | 3.4 | 2 | 6 | 4 | 3 | 5 |
| C_BANKFILE_1 | 50 | 108 | 11 | 3925 / 3486 | 7.6 | 4.8 | 15.1* | 6.6 | 5.5 | 5.8 | 2 | 8 | 8 | 5 | 7 |
| C_SCRIPTCTOR_1 | 62 | 99 | 9 | 138 / 124 | 5.7 | 5.8 | 3.2 | 9.9 | 5.5 | 6.2 | 1 | 32 | 2 | 3 | 8 |
| C_LEVELWAD_1 | 3 | 6 | 0 | 0 / 0 | 1.3 | 0.8 | 1.5 | 1.4 | 1.3 | 1.6 | 0 | 4 | 3 | 2 | 7 |
| C_ANIMPHYS_1 | 31 | 61 | 4 | 80 / 75 | 3.1 | 2.9 | 2.4 | 2.1 | 3.2 | 4.3 | 1 | 5 | 2 | 3 | 6 |
| C_SCRIPTSPAWN_1 | 10 | 21 | 2 | 382 / 377 | 2.3 | 1.9 | 1.4 | 1.4 | 2.0 | 2.8 | 1 | 5 | 4 | 4 | 4 |
| C_INPUTCON_1 | 17 | 37 | 5 | 406 / 328 | 2.6 | 1.8 | 1.6 | 1.5 | 2.1 | 2.6 | 1 | 7 | 1 | 2 | 4 |
| C_SCRIPTHANDLE_1 | 38 | 40 | 0 | 0 / 0 | 3.4 | 3.9 | 2.2 | 5.7 | 4.2 | 4.6 | 3 | 10 | 2 | 2 | 6 |
| C_SCRIPTHANDLE_2 | 33 | 35 | 0 | 0 / 0 | 3.2 | 3.8 | 2.6 | 8.6 | 3.1 | 4.8 | 2 | 13 | 7 | 2 | 7 |
| C_CWADFILE_1 | 22 | 46 | 2 | 2135 / 1860 | 3.5 | 2.0 | 1.7 | 1.7 | 2.8 | 3.9 | 1 | 17 | 3 | 6 | 16 |
| C_FILEFONT_1 | 13 | 27 | 1 | 11 / 10 | 1.8 | 1.4 | 1.5 | 0.9 | 2.0 | 2.6 | 1 | 18 | 3 | 4 | 19 |
| C_SCRIPTPRED_1 | 15 | 30 | 0 | 0 / 0 | 2.1 | 1.9 | 1.4 | 4.7 | 2.4 | 2.7 | 3 | 5 | 3 | 2 | 6 |
| C_SPAWNEDHDR_2 | 101 | 102 | 0 | 0 / 0 | 7.0 | 7.3 | 3.1 | 7.7 | 6.9 | 7.2 | 2 | 10 | 3 | 5 | 9 |
| C_GRAPHBANK_1 | 36 | 80 | 9 | 1065 / 885 | 4.8 | 4.0 | 4.6* | 5.1 | 6.1 | 6.2 | 1 | 11 | 1 | 3 | 8 |
| C_SPAWNEDHDR_3 | 101 | 101 | 0 | 0 / 0 | 8.0 | 7.7 | 3.1 | 6.8 | 7.7 | 6.5 | 1 | 5 | 2 | 2 | 8 |
| C_CTCPLAIN_1 | 54 | 126 | 18 | 200 / 190 | 7.1 | 5.5 | 8.7* | 4.9 | 6.2 | 5.6 | 1 | 9 | 1 | 5 | 10 |
| C_SPAWNEDHDR_4 | 101 | 101 | 0 | 0 / 0 | 9.2 | 9.2 | 3.7 | 7.3 | 9.2 | 6.2 | 1 | 10 | 3 | 3 | 8 |
| C_THINGDTOR_1 | 12 | 23 | 0 | 0 / 0 | 1.8 | 1.4 | 1.7 | 1.1 | 2.2 | 1.5 | 1 | 6 | 2 | 5 | 3 |
| C_NAVSOUND_1 | 15 | 36 | 6 | 350 / 334 | 2.5 | 1.7 | 1.5 | 2.8 | 2.1 | 2.1 | 1 | 3 | 2 | 3 | 3 |
| C_SPAWNEDPROC_1 | 38 | 57 | 1 | 3 / 3 | 4.3 | 4.4 | 2.5 | 4.8 | 4.3 | 3.9 | 5 | 8 | 2 | 3 | 5 |
| C_SCRIPTBASE_1 | 5 | 8 | 1 | 2 / 2 | 1.5 | 0.7 | 1.3 | 1.1 | 1.3 | 1.1 | 1 | 14 | 1 | 2 | 6 |
| C_CTCPLAIN_2 | 18 | 28 | 0 | 0 / 0 | 2.6 | 2.6 | 2.5 | 3.1 | 2.6 | 2.7 | 3 | 5 | 2 | 5 | 4 |
| C_COMBATACT_1 | 34 | 62 | 8 | 84 / 53 | 4.5 | 3.7 | 4.4* | 4.6 | 4.3 | 4.2 | 1 | 8 | 2 | 3 | 6 |
| C_ACTPTR_2 | 7 | 18 | 4 | 1270 / 1066 | 3.9 | 1.4 | 1.5 | 1.8 | 3.1 | 2.2 | 1 | 7 | 2 | 2 | 13 |
| C_ACTPTR_3 | 6 | 13 | 1 | 4 / 4 | 1.7 | 1.2 | 1.5 | 3.1 | 1.7 | 1.4 | 4 | 3 | 3 | 2 | 8 |
| C_SCRIPTREST_1 | 7 | 14 | 0 | 0 / 0 | 1.8 | 1.4 | 1.5 | 0.8 | 1.4 | 1.5 | 3 | 4 | 1 | 2 | 9 |
| C_ENGCLASS_1 | 8 | 17 | 3 | 81 / 70 | 5.3 | 1.2 | 1.4 | 0.6 | 2.0 | 2.4 | 2 | 3 | 1 | 3 | 4 |
| C_SCRIPTREST_2 | 3 | 8 | 2 | 14 / 13 | 1.7 | 0.9 | 1.3 | 0.7 | 2.3 | 1.3 | 5 | 4 | 2 | 2 | 3 |
| C_ACTPTR_1 | 83 | 132 | 10 | 142 / 131 | 10.8 | 14.3 | 10.1 | 29.3 | 16.9 | 10.6 | 3 | 12 | 3 | 4 | 12 |
| C_APPEAR_1 | 26 | 61 | 9 | 351 / 317 | 4.7 | 4.7 | 4.3 | 10.3 | 7.9 | 4.1 | 3 | 31 | 3 | 3 | 9 |
| C_CAMPOINT_1 | 2 | 5 | 2 | 1217 / 1025 | 2.4 | 0.6 | 1.6 | 2.0 | 1.4 | 1.5 | 3 | 12 | 1 | 3 | 11 |
| C_QUESTSTRONG_1 | 6 | 7 | 1 | 40 / 35 | 2.2 | 1.1 | 1.5 | 1.1 | 1.8 | 1.9 | 3 | 7 | 1 | 6 | 7 |
| C_SCRIPTREST_3 | 3 | 6 | 0 | 0 / 0 | 1.9 | 0.7 | 1.2 | 0.6 | 2.0 | 2.0 | 8 | 3 | 2 | 4 | 4 |
| C_LOCALDETAIL_1 | 8 | 19 | 5 | 33 / 28 | 1.9 | 1.1 | 1.6 | 1.4 | 1.7 | 1.6 | - | 21 | 5 | 4 | 7 |
| C_SUMMONER_1 | 3 | 7 | 1 | 5 / 4 | 1.7 | 0.7 | 1.1 | 0.6 | 1.5 | - | 3 | 6 | - | - | - |
| C_ACTTAB_3 | 5 | 10 | 1 | 6 / 5 | 1.8 | 1.1 | 1.7 | 0.5 | 1.8 | 2.0 | 2 | 4 | 4 | 3 | 5 |
| C_HEROSOULS_1 | 3 | 7 | 1 | - / 4 | - | - | - | - | 1.3 | 1.3 | - | - | 2 | 6 | 3 |
| C_NEWROWS_1 | 2 | 5 | 1 | - / 11 | - | - | - | - | 1.4 | 1.1 | - | 5 | 3 | 4 | 3 |
| C_SHARED_1 | 38 | 83 | 7 | 4117 / 3232 | 5.1 | 4.2 | 3.5 | 3.6 | 6.6 | 6.0 | - | 36 | 5 | 3 | 7 |
| C_HOMENAME_1 | 34 | 68 | 0 | 0 / 0 | 4.0 | 4.0 | 19.6 | 2.0 | 4.1 | 4.6 | - | 60 | 1 | 3 | 6 |
| C_HOMENAME_2 | 23 | 59 | 13 | 12512 / 11210 | 5.4 | 2.1 | 2.8 | 1.4 | 5.9 | 5.3 | 7 | 5 | 3 | 2 | 7 |
| C_HOMENAME_3 | 12 | 28 | 4 | 665 / 565 | 2.9 | 1.8 | 2.3 | 1.0 | 2.4 | 2.6 | 3 | 5 | 1 | 10 | 4 |
| C_MASTEROBJ_1 | 114 | 67 | 5 | 103 / 38 | 7.8 | 7.7 | 15.5* | 11.7 | 5.7 | 5.3 | 1 | 8 | 2 | 10 | 8 |
| C_DISPLAYPRIV_1 | 4 | 9 | 1 | 256 / 220 | 1.5 | 0.7 | 1.6 | 0.4 | 1.6 | 1.6 | 2 | 12 | 3 | 4 | 3 |
| C_SHARED_1B | 44 | 89 | 2 | 649 / 578 | 5.2 | 4.9 | 4.0 | 5.2 | 7.1 | 4.6 | 2 | 4 | 2 | 8 | 6 |
| C_SALOUTKS_1 | 11 | 22 | 1 | 204 / 163 | 2.0 | 1.4 | 32.7* | 0.0 | 2.0 | 2.5 | 2 | 11 | 1 | 8 | 4 |
| C_MOVIE_3 | 7 | 14 | 0 | 0 / 0 | 1.6 | 1.3 | 1.4 | 0.6 | 1.6 | 1.4 | 6 | 4 | 2 | 2 | 3 |
| C_MOVIE_5 | 3 | 6 | 0 | 0 / 0 | 1.2 | 0.9 | 1.5 | 0.8 | 1.2 | 1.1 | 3 | 7 | 2 | 2 | 3 |
| C_SCRIPTEDTHING_1 | 3 | 6 | 0 | 0 / 0 | 1.2 | 0.5 | 1.3 | 0.6 | 1.1 | 0.9 | 1 | 6 | 2 | 5 | 2 |
| C_SCRIPTEDTHING_2 | 1 | 3 | 1 | 5 / 5 | 1.1 | 0.4 | 1.2 | 0.4 | 0.9 | 0.9 | 1 | 4 | 2 | 4 | 2 |
| C_THINGCONSCIOUS_1 | 1 | 2 | 0 | 0 / 0 | 1.1 | 0.5 | 1.1 | 0.3 | 1.4 | 1.4 | 3 | 4 | 1 | 2 | 3 |
| C_KRAKENBEAM_1 | 7 | 8 | 0 | 0 / 0 | 1.6 | 0.9 | 1.3 | 0.6 | 2.1 | 1.4 | 3 | 48 | 8 | 2 | 3 |
| C_SALOUTKS_2 | 6 | 12 | 1 | 211 / 163 | 1.7 | 0.9 | 6.2* | 1.3 | 1.7 | 1.7 | 2 | 11 | 5 | 4 | 4 |
| C_SHARED_2A | 17 | 38 | 4 | 501 / 443 | 3.5 | 2.6 | 180.0* | 1.7 | 5.5 | 3.5 | 7 | 12 | 2 | 2 | 6 |
| C_LASTTABLES_1 | 2 | 5 | 1 | 26 / 23 | 1.8 | 0.9 | 1.5 | 0.6 | 1.9 | 1.8 | 4 | 458 | 2 | 2 | 3 |
| C_LASTTABLES_2 | 3 | 6 | 0 | 0 / 0 | 1.7 | 1.1 | 2.2 | 3.4 | 1.6 | 1.3 | - | - | 4 | 4 | 3 |
| C_ACTIONDTOR_1 | 14 | 15 | 0 | 0 / 0 | 2.9 | 3.7 | 206.5* | 4.7 | 8.7 | 5.4 | 2 | 477 | 6 | 2 | 7 |
| C_SHARED_3 | 14 | 26 | 0 | 0 / 0 | 2.3 | 2.8 | 7.7* | 3.9 | 8.5 | - | 1 | 3 | 3 | - | - |

C_GETSUBDEF_1 (53 rows, 101 files, 5,365 readers) is built and not gated: build 7.9, chain 7.0, pre-check 6.4, closing 3.8 min (20:04 to 20:29). The gate queue refused it at 21:00 because engine/CTCBed.h had changed since (gates.C_GETSUBDEF_1.log: STALE); its build line was started again (buildg1.out, 21:02, still empty). C_SUMMONER_1 landed as C_HEROSOULS_1. C_HEROSOULS_1 and C_NEWROWS_1 have no build log.

## Gate by step (seconds, "steps (s)" line of land_check.log)
Admin = steps 0 0b 0e 1 1e 1b 2 2b 3 8 9 10.

| kit | rows | admin | 3d orphans | 3b | 4 regrade | 4b readers | 5 pick-any copies | 6 tables | 6b strong copies | 7* | total |
|---|---|---|---|---|---|---|---|---|---|---|---|
| C_CTCTAB_4 | 61 | 52 | 11 | 7 | 46 | 6 | 71 | 52 | 19 | 22 | 289 |
| C_CTCPHYS_1 | 30 | 44 | 11 | 12 | 30 | 37 | 37 | 12 | 21 | 13 | 219 |
| C_CTCTAB_2 | 59 | 49 | 37 | 17 | 38 | 8 | 65 | 42 | 40 | 19 | 317 |
| C_SCRIPTSLOTS_1 | 87 | 47 | 9 | 2 | 34 | 5 | 83 | 67 | 14 | 26 | 288 |
| C_CTCTAB_6 | 77 | 47 | 67 | 17 | 58 | 15 | 83 | 70 | 36 | 23 | 418 |
| C_SCRIPTBIND_1 | 46 | 56 | 1 | 0 | 38 | 0 | 83 | 59 | 33 | 19 | 290 |
| C_BANKFILE_1 | 50 | 45 | 24 | 10 | 39 | 61 | 60 | 34 | 39 | 16 | 330 |
| C_SCRIPTCTOR_1 | 62 | 57 | 5 | 2 | 48 | 6 | 95 | 66 | 21 | 26 | 327 |
| C_LEVELWAD_1 | 3 | 30 | 6 | 1 | 6 | 0 | 5 | 3 | 21 | 4 | 78 |
| C_ANIMPHYS_1 | 31 | 37 | 5 | 5 | 30 | 3 | 50 | 28 | 22 | 11 | 194 |
| C_SCRIPTSPAWN_1 | 10 | 34 | 15 | 7 | 12 | 8 | 13 | 10 | 15 | 5 | 121 |
| C_INPUTCON_1 | 17 | 32 | 5 | 2 | 15 | 12 | 22 | 12 | 21 | 7 | 129 |
| C_SCRIPTHANDLE_1 | 38 | 53 | 0 | 1 | 45 | 0 | 59 | 57 | 10 | 25 | 252 |
| C_SCRIPTHANDLE_2 | 33 | 44 | 0 | 1 | 29 | 0 | 40 | 43 | 11 | 15 | 184 |
| C_CWADFILE_1 | 22 | 30 | 7 | 2 | 26 | 40 | 22 | 16 | 14 | 7 | 167 |
| C_FILEFONT_1 | 13 | 29 | 16 | 1 | 17 | 2 | 17 | 9 | 23 | 6 | 122 |
| C_SCRIPTPRED_1 | 15 | 34 | 0 | 1 | 17 | 0 | 61 | 14 | 9 | 6 | 142 |
| C_SPAWNEDHDR_2 | 101 | 62 | 1 | 0 | 60 | 0 | 122 | 115 | 17 | 36 | 415 |
| C_GRAPHBANK_1 | 36 | 38 | 57 | 8 | 59 | 32 | 92 | 32 | 27 | 18 | 365 |
| C_SPAWNEDHDR_3 | 101 | 76 | 1 | 0 | 50 | 0 | 174 | 108 | 18 | 34 | 462 |
| C_CTCPLAIN_1 | 54 | 51 | 41 | 15 | 58 | 7 | 82 | 46 | 40 | 27 | 369 |
| C_SPAWNEDHDR_4 | 101 | 77 | 1 | 0 | 44 | 0 | 230 | 136 | 19 | 44 | 553 |
| C_THINGDTOR_1 | 12 | 50 | 1 | 1 | 19 | 0 | 25 | 15 | 9 | 11 | 133 |
| C_NAVSOUND_1 | 15 | 41 | 6 | 2 | 15 | 7 | 18 | 14 | 11 | 9 | 125 |
| C_SPAWNEDPROC_1 | 38 | 60 | 6 | 4 | 31 | 2 | 67 | 44 | 22 | 25 | 261 |
| C_SCRIPTBASE_1 | 5 | 41 | 1 | 0 | 11 | 2 | 7 | 5 | 5 | 3 | 77 |
| C_CTCPLAIN_2 | 18 | 38 | 6 | 7 | 30 | 0 | 26 | 14 | 26 | 9 | 157 |
| C_COMBATACT_1 | 34 | 56 | 10 | 1 | 54 | 3 | 44 | 36 | 26 | 24 | 257 |
| C_ACTPTR_2 | 7 | 46 | 25 | 2 | 12 | 58 | 17 | 7 | 15 | 5 | 188 |
| C_ACTPTR_3 | 6 | 40 | 7 | 2 | 11 | 2 | 12 | 6 | 14 | 6 | 101 |
| C_SCRIPTREST_1 | 7 | 32 | 1 | 0 | 13 | 0 | 17 | 8 | 6 | 5 | 83 |
| C_ENGCLASS_1 | 8 | 41 | 25 | 2 | 10 | 4 | 9 | 8 | 16 | 4 | 120 |
| C_SCRIPTREST_2 | 3 | 56 | 1 | 1 | 18 | 6 | 32 | 7 | 8 | 6 | 138 |
| C_ACTPTR_1 | 83 | 130 | 29 | 35 | 264 | 15 | 203 | 118 | 150 | 64 | 1011 |
| C_APPEAR_1 | 26 | 40 | 248 | 7 | 33 | 13 | 53 | 31 | 33 | 14 | 474 |
| C_CAMPOINT_1 | 2 | 37 | 1 | 0 | 10 | 21 | 4 | 2 | 5 | 3 | 84 |
| C_QUESTSTRONG_1 | 6 | 37 | 1 | 0 | 12 | 3 | 41 | 0 | 5 | 9 | 110 |
| C_SCRIPTREST_3 | 3 | 33 | 39 | 2 | 9 | 0 | 27 | 4 | 4 | 4 | 123 |
| C_LOCALDETAIL_1 | 8 | 40 | 6 | 3 | 14 | 3 | 14 | 3 | 10 | 5 | 100 |
| C_SUMMONER_1 | 3 | 39 | 7 | 2 | 8 | 2 | 18 | 4 | 3 | 3 | 88 |
| C_ACTTAB_3 | 5 | 32 | 5 | 3 | 11 | 2 | 15 | 4 | 30 | 5 | 109 |
| C_HEROSOULS_1 | 3 | 31 | 6 | 1 | 7 | 1 | 18 | 3 | 4 | 3 | 76 |
| C_NEWROWS_1 | 2 | 35 | 1 | 1 | 6 | 8 | 3 | 1 | 25 | 4 | 85 |
| C_SHARED_1 | 38 | 43 | 24 | 19 | 26 | 103 | 75 | 4 | 83 | 15 | 394 |
| C_HOMENAME_1 | 34 | 39 | 23 | 10 | 24 | 0 | 51 | 4 | 77 | 14 | 244 |
| C_HOMENAME_2 | 23 | 44 | 7 | 9 | 29 | 194 | 32 | 2 | 20 | 14 | 353 |
| C_HOMENAME_3 | 12 | 34 | 15 | 4 | 15 | 12 | 16 | 5 | 37 | 7 | 146 |
| C_MASTEROBJ_1 | 114 | 67 | 12 | 12 | 64 | 3 | 100 | 36 | 16 | 30 | 341 |
| C_DISPLAYPRIV_1 | 4 | 39 | 6 | 2 | 12 | 9 | 9 | 1 | 10 | 5 | 94 |
| C_SHARED_1B | 44 | 53 | 122 | 12 | 26 | 15 | 65 | 14 | 99 | 18 | 425 |
| C_SALOUTKS_1 | 11 | 40 | 8 | 5 | 9 | 4 | 19 | 6 | 26 | 4 | 123 |
| C_MOVIE_3 | 7 | 41 | 1 | 1 | 11 | 0 | 12 | 8 | 15 | 6 | 97 |
| C_MOVIE_5 | 3 | 36 | 1 | 0 | 9 | 0 | 12 | 4 | 6 | 4 | 74 |
| C_SCRIPTEDTHING_1 | 3 | 38 | 1 | 1 | 9 | 0 | 7 | 3 | 4 | 4 | 69 |
| C_SCRIPTEDTHING_2 | 1 | 33 | 1 | 1 | 6 | 2 | 3 | 2 | 5 | 2 | 57 |
| C_THINGCONSCIOUS_1 | 1 | 35 | 12 | 3 | 7 | 0 | 4 | 1 | 15 | 4 | 83 |
| C_KRAKENBEAM_1 | 7 | 51 | 1 | 1 | 29 | 0 | 26 | 0 | 4 | 12 | 127 |
| C_SALOUTKS_2 | 6 | 41 | 6 | 5 | 7 | 5 | 15 | 2 | 14 | 6 | 103 |
| C_SHARED_2A | 17 | 49 | 36 | 16 | 41 | 33 | 66 | 16 | 55 | 14 | 327 |
| C_LASTTABLES_1 | 2 | 39 | 33 | 3 | 9 | 3 | 5 | 2 | 14 | 4 | 113 |
| C_LASTTABLES_2 | 3 | 38 | 7 | 3 | 16 | 0 | 6 | 8 | 13 | 5 | 98 |
| C_ACTIONDTOR_1 | 14 | 48 | 6 | 2 | 44 | 0 | 116 | 20 | 266 | 15 | 519 |
| C_SHARED_3 | 14 | 43 | 249 | 5 | 15 | 0 | 26 | 3 | 156 | 10 | 508 |

## What costs what
| part | fixed | grows with | rate | fit |
|---|---|---|---|---|
| build | 94 s | rows; readers | 4.1 s a row; 15 s per 1,000 readers | R2 0.84, 61 kits |
| chain | 52 s | rows | 4.3 s a row | R2 0.93, 60 kits (without C_ACTPTR_1) |
| pre-check | 79 s | rows; readers | 1.9 s a row; 5 s per 1,000 readers | R2 0.51, 48 kits |
| closing | 65 s | rows | 4.6 s a row | R2 0.62, 59 kits |
| **whole line** | 294 s | rows; readers | 14.0 s a row; 11 s per 1,000 | R2 0.84, 47 kits |
| **gate** | 93 s | rows; readers; preprocessing | 3.5 s a row; 19 s per 1,000; 13 ms a file | R2 0.87, 61 kits |

- Fixed inside the gate: step 0 (median 11 s) and step 8 (12 s) do not move with rows.
- With rows: step 5 (1.3 s a row), 6 (0.9), 4 (0.5), 7d (0.3). They follow the size of the functions more than their number: C_ACTPTR_1, 83 rows, took 17 min.
- With readers: step 4b alone, 18 ms a reader (R2 0.92). C_HOMENAME_2: 11,210 readers, 194 s. Header kits of the other machines with about 32,000 readers: 594 and 1,505 s (C_WHDR_STL, two runs).
- With neither: step 3d after headers have landed (8.5 ms a file; 249 s in C_SHARED_3 for 25,130 files, 248 s in C_APPEAR_1), and step 6b when copies outside the kit must be compiled (266 s in C_ACTIONDTOR_1, 14 rows).
- Left out of the pre-check and line fits: C_HOMENAME_1 (pre-check 19.6 min in one run, formula 2.4; 16.6 min of it in the orphan check, orphan.txt 02:20:29), kits whose pre-check was run again, and C_ACTPTR_1 (line).
- Left out of the gate fit: C_ACTPTR_1 (1,011 s, formula 390) and C_ACTIONDTOR_1 (519 s, formula 142). A single kit can be 2 to 4 times slower than the formula.
- Load: 18 gates that ran beside a build took 1.01 of the formula, 39 without a build 0.89: about 13 % slower.

Formula in minutes (estimate): 
| rows | line | gate | with 5,000 readers |
|---|---|---|---|
| 5 | 6 | 2 | +2.5 |
| 20 | 10 | 3 | +2.5 |
| 50 | 17 | 4 | +2.5 |
| 100 | 28 | 7 | +2.5 |
| 150 | 40 | 10 | +2.5 |
| 200 | 52 | 13 | +2.5 |
More than 114 rows is extrapolated.

## Before the build
- Trial checks of a kit (chkkit.sh, hand.out to done3): 51 to 53 rows 15 to 16 min (C_GETSUBDEF_1, g1b, g1c); g3a and g3b (C_GETSUBDEF_3, 20 row sources in the order) 13 and 10 min; small kits 1 to 2 min.
- C_NSOUND_1 (201 rows, names): stage folder 19:43, build line started 20:54, so 71 min of staging, hand work and checks. One case only; builders worked on more than one kit.
- Between two finished kits of one builder (sha to sha, 51 gaps under 150 min): median 39 min. Rows explain little of it (R2 0.14). Hand work sets the pace.
- In 37 of 61 kits build.log is older than the last build start by more than 90 s, so the line was started more than once (0 to 9 rows 12 of 23, 10 to 39 rows 17 of 24, 40 and more 8 of 14). Reasons were not looked up.

## Waiting
| step | kits | median | middle half | longest |
|---|---|---|---|---|
| sha to "for reading" commit | 57 | 1.7 | 1.1 to 2.8 | 8 |
| that commit to gate start | 61 | 7.2 | 4.7 to 12.1 | 477 (pause) |
| gate end to "stored" | 62 | 2.1 | 1.7 to 3.4 | 8 |
| stored to queue | 61 | 2.8 | 2.1 to 4.1 | 10 |
| queue to landing commit | 61 | 5.9 | 3.7 to 7.9 | 19 |
| **gate end to landing** | 61 | 11.6 | 10.1 to 15.0 | 26 |
| **sha to landing** | 59 | 26.2 | 20.8 to 34.6 | 503 (pause) |

- Queue to landing: 50 s to the start of the second gate, the gate (median 162 s), 44 s to the commit. In 15 of 61 kits the start took over 2 min.
- The second gate repeats the first: 209 min in all against 227 min here for the same 61 kits.

## Joining kits (estimate from the formulas)
| | this machine | landing account | together |
|---|---|---|---|
| two kits into one | 6.5 min | 3.2 min | 9.6 min |
| three kits into one | 13 min | 6.4 min | 19 min |
- Up to 20 min of hand-over a kit goes too, but only when nothing else runs in that time.
- Header readers: the joined kit pays once for readers the headers share, and avoids the refresh of step 3d after the first landing (up to 4 min).
- Lanes 3 and 4 without the five kits built or landed: 59 kits, 3,661 row sources. Formula: line 19.0 h, gate 5.1 h, with one job at a time and no header readers. The fixed share is 6.3 h. Joining all in pairs would save about 3.2 h here and 1.6 h at the landing account.
- Most of those kits hold 50 to 100 rows already. Gain is in the small ones: C_NENGINE_3, C_NHARD_*, C_GETSUBDEF_2 and _3, C_NSTL_1.
- Against joining: one fault or one changed header sends the whole kit back through the line (C_GETSUBDEF_1: 25 min).

## Largest size for one gate
- No row limit found in land_check.sh. Its time limits: 9,000 and 6,000 s in step 4, 5,400 s in step 4b.
- Here: 114 rows (C_MASTEROBJ_1, 5.7 min), 101 rows (C_SPAWNEDHDR_2, _3, _4, 6.9 to 9.2 min), 177 files (C_CTCTAB_6, 7.0 min).
- Kits gated elsewhere (first gate / second gate): 201 rows 29 / 17 min (C_SCRIPTTAB_03), 239 rows 42 / 26 (C_PKTABLES_2), 281 rows 27 / 16 (C_BANK_CLASS_1), 521 rows 44 / 22 (C_BANK_CLASS_2). The formula gives 13 min for 201 rows, so expect up to twice the formula above 114.
- Suggested (judgement): 100 rows as normal size, about 30 min line and 7 to 9 min gate. Up to 200 rows for kits where only names change. Headers with many readers together in one kit.

## Not checked
- Whether a wait was reading, a busy gate or a pause. Waits come from commit times, so work before the commit counts to the step before.
- The fits do not separate the size of functions, tests or the load of the other builder.
- Joined kits were not tried; savings are arithmetic. Reading time per row could not be measured (R2 0.01 against rows).
- C_NSOUND_1 and the second build of C_GETSUBDEF_1 were running.
- Why lines were started again; the machines and load behind gates done elsewhere.
