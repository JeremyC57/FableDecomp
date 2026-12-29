# C_NMIX_17 (lane 3): BUILD step, begun 29 December 17:38 (builder)
- 17:45 cures of lanes/ahead/PROPOSALS.md: rows 61 (00d69450 00d6ed40 00d80e10 joined, only the constructor's parameter types); in/: EXPECTED_ADD (52), DESCRIPTIVE (17 SDK lines, 2 deletes), TABLE_ADD (19 dead lines of gIME). Accepted input: lanes/CB3/n17/in_accepted.
- Hand staging of 00404a90 00405350: n17/ho + n17/hown.sh (shared handown.py, leafeq --data-addend); build line sh2/after17.sh -> n17/line6.sh -> n17/chain_hdr.sh.
- Next: trial checks n17/pre18.sh, README, then wait for HEAD MOVED in go/C_NMIX_17.
# C_NMIX_17 (lane 3): PREPARED and CURED after the check, 29 December 08:25. Head 4c8d6bf941. 58 rows. Only the build is left. Answer needs_main: (1) the second switch in engine/CTCVillage.h is new since the acceptance of 06:33; (2) 0065fbe1 has to stand on account A's MAY list (home_change.py says "none of the rows the file may hold").
Input: lanes/CB3/in/C_NMIX_17 (rows.txt, src 55, tests 56, hdr 9, tables, logs). README draft: lanes/CB3/sh2/README_C_NMIX_17.md (marks BASESHA, GATEDSHA). Tools: lanes/CB3/n17 (tests come from tests_a/b/c.py through mkt.py). Objects: lanes/CB3/nv/vtp/C_NMIX_17/{h,n}.
## Cured (all faults of the checker were true)
- Tests: known pattern below the stack before each call (all but 01224c20 and 009a25d0); counts and logs compared (00cbac70 00cbb4d0); neighbours of each searched component and an entry behind the end (0065ac83 0065b598 007ed2c0 0095f9a0); what free gets (00cbc660 00d6ed60 00d83350); registers and stack after the call (00c52e40 00c6b260 00c6b490 00c888a0 to 00c888f0); all paths and throws of 00c74360 and 012167d0; the cache table in 00c52e40. 929 errors, 864 noticed (before 786); the 65 others one by one in logs/tests_unnoticed.tsv.
- ~list and ~_List_base of the people list: once, engine/CTCVillage.h, switch FABLE_RETAIL_CTCVILLAGE_PEOPLE_LIST_DTORS_SPEED_BODY (0065b598 0065c36e). Not in stlport/fable_containers.h, because aphdr.py and pt2.sh place headers of in/KIT/hdr in engine/ only.
- 00405350: the union DefaultValue is gone, plain temporaries, EQUAL. One local class is left: CCpuInfo in 00c52e40.
- PDB counts (raw search of the three files), HOME_CHANGE.tsv (only 0065fbe1), comment of HasBuildingAsHomeOrWork.h, README sentences, list of the 41 rows (lanes/CB3/n17/left/ROWS_41.tsv, line in BACK.tsv).
## Checks on the final texts (n17/chkkit.sh, 08:18)
retail 58 of 58 EQUAL; 6b clashes 0 (3 pairs of HEAD); used differing copies new 0, unused new 0; calltgt NEW 0; pretest 58 of 58; readers of the two changed headers 0 differ; local models 0; class tables stopping 0 (n17/vtk.sh reads them with the names of the kit; vtpre.sh alone says STOP for 00c888f0 and 00c88900, whose new table name it does not know).
## Notes
Order: C_NMIX_11, this kit, C_WCURE_16. CTCVillage.h lies on the text of C_NMIX_11 (OVERLAPS.tsv): when that kit has landed, take the new BASE sha; 006c1ed0 is also in C_WSCRIPT_4.
Left: 00cb9740 (no edit), 00cd27b4 00cd2c1e (6b, 41 objects outside; texts n17/left). Joined: 00e80cd0 00e80cf0 (04:18), 00d6ed60 00d83350 0065ad37 006c1ed0 (6b).
A test that includes its row's source (009a25d0) must not go through rt2.py; n17/ctl.sh runs it. Its text did not change in the cure.
