**27 Dec 21:40: C_CLOTHSIM_1, C_IPRIM_3, C_BILLBOARD_1, C_PRIMHOMES_1 have LANDED inside C_PRIMTAB_2/_3 (26 Dec); this list is history.**
# Kits prepared before the pause of 24 Dec 04:50, resting since (found again 15:3x by main)
Details: lanes/CB2/RESUME.md (nine kits + texts), lanes/CB3/STATE.md (C_RESLOT_3), CB1 STATE (C_ATEXIT_2, in CB1's plan).
| Kit | Rows | State | Who |
|---|---|---|---|
| C_BASECLASS_1 | 17 | built, LAND_PRE passed 04:44 | CB2 1st |
| C_TABLES_A | 31 | built (30), cure in ta.patch | CB2 2nd |
| C_RES_2 | 15 | ready to build | CB2 |
| C_SIMPLEPOOL_1 | 13 | ready to build | CB2 |
| C_CWADFILE_1 | 20 | texts ready | CB2 |
| C_CLOTHSIM_1 | 14 | prepared | CB2 |
| C_SHAPES_1 | 23 | prepared; PK_DEBT copies 0x0096C2E0: main reads | CB2 |
| C_QUADRICS_2 | 20 | prepared | CB2 |
| C_IPRIM_3 | 27 | prepared, before PRIMHOMES | CB2 |
| C_BILLBOARD_1 | 8 | prepared | CB2 |
| C_PRIMHOMES_1 | 28 | after RES_2, IPRIM_3 | CB2 |
| table kit OTHER | 40 | half done | CB2 |
| C_RESLOT_3 | 5 | ready since 10:05; engine/CScriptThing.h landed | CB3 |

## Given by A 2026-12-24 16:48 UTC (ED1's plans, agents/A/WIP/ED1/<name>); claim line when a builder starts one, take each as a whole, read what landed on its rows since
- CCPY_1 (48, claimed): copy constructors, edit.py merges RS2 class text with RS3 pointer text; 00784b30 00842ec0 008e8bb0 0090151a are ordinary constructors. 00693c70 goes into C_ACTTAB_2.
- PTR_1 (65), PTR_2 (19), SETPTR_1 (21), OWN_1 (77), OWN_2 (56), DTOR_2 (23, waits for C_MAPCTOR_1/2, shares 006e7630 with C_SIG_*), TABDTOR_2 (10, waits for C_GROUP_1), DEL_2 (22)
- CALLS_4 (36), CALLS_5 (38): CB4, with ALLOC_ARG.tsv
- DEL_1, DEL_3, THIN_3: CB3. Deleting destructors SDD_NAMES.tsv: CB1
order: C_DEL1_2 (CB3) after C_SIG_2 (CB4): 00880800

- Movie handle ??_G (home 006e7bd0, 87 bytes): 00d732f0 00d823a0 00deb000 00e292c0 00e2a900 00e96660 00eb10c0 00eb15c0 00eb19c0 00eb23e0 00eb3740 00eb4f80 00edf3a0 00edfa00 00ee2db0 00efc500 00ce15e0 00df4be0 00d22880 00d29db0 00d2a180: 006e7ab0 declared only = own function right, copy 46 bytes; body visible = copy right, own function wrong (CB2 20 compiles, D1 35, 2026-12-27). Needs whole script files.
- 00f051d0: rests, four natural forms give 1272 1384 1416 1480 bytes for 1224 (CB2, 2026-12-27)
00ef6f40 00ef6fe0 00ef7060: closed by D1 2026-12-27, B2/WIP/IDEAS
movie rows 2026-12-27: loop-head screen negative, B2/WIP/DONOR/LOOP_HEADS.tsv
class records 2026-12-27: no cure either (B2/WIP/DONOR/METHOD_DONOR.md); movie rows rest for good
REOPENED (owner decision 2026-11-08 allows it): 00f051d0 2026-12-27: donor text + macro loop = 1,224 equal only with FABLE_RETAIL_CISTHINGALIVE_CALLED_THING_COPY (inline_depth(0)): refused; natural form 1,240
REOPENED (owner decision 2026-11-08 allows it): 00f051d0 2026-12-27: also without the pragma 1,240 of 1,224: closed, B2/WIP/00f051d0
