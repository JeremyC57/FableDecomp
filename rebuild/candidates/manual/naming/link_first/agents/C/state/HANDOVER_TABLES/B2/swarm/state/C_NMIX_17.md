# C_NMIX_17 (lane 3): PREPARED, 29 December 06:40. Head 4c8d6bf941. 58 rows. Only the build is left; it waits for main to read the 9 header diffs (swarm/hdr/C_NMIX_17). Answer needs_main.
Input: lanes/CB3/in/C_NMIX_17 (rows.txt, src 55, tests 56, hdr 9, tables, logs). README draft: lanes/CB3/sh2/README_C_NMIX_17.md (marks BASESHA, GATEDSHA). Tools: lanes/CB3/n17. Objects: lanes/CB3/nv/vtp/C_NMIX_17/{h,n}.
Joined: 00e80cd0 00e80cf0 (order of 04:18; 00e801a0 of C_WCURE_16 is then EQUAL, logs/C_WCURE_16_00e801a0.txt), 00d6ed60 00d83350 0065ad37 006c1ed0 (step 6b).
Left: 00cb9740 (no edit), 00cd27b4 00cd2c1e (6b: 41 objects outside hold a differing ~pair; BACK.tsv; texts n17/left).
Order: before C_WCURE_16. engine/CTCVillage.h lies on the text of C_NMIX_11 (OVERLAPS.tsv): if C_NMIX_11 lands first, take the new BASE sha; the row 006c1ed0 is also in C_WSCRIPT_4.
Checks on the final texts: retail 58 of 58 EQUAL; 6b clashes 0 (3 pairs of HEAD); used differing copies new 0; calltgt NEW 0; pretest 58 of 58; header readers 0 differ; local models 0; class tables stopping 0 (n17/vtk.sh reads them with the kit's bindings; vtpre.sh alone says STOP for 00c888f0 and 00c88900).
hdr.sh / rt scripts: a test that includes its row's source (009a25d0) must not go through rt2.py (cl hangs on the missing file); n17/ctl.sh runs it.
