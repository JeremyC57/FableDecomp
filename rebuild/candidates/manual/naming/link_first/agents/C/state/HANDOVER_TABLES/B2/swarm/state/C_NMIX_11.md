# C_NMIX_11 (lane 3), begun 29 December 04:06, head 4c8d6bf941
S=SCRATCH ; L=$S/lanes/CB3 ; work folder $L/nx11 ; prepared text $L/ord/C_NMIX_11
04:15 second agent went on from here (nx11/: mv.py trial, run.sh, t/ = trial texts, inc/ = trial headers CTCDExplosion CTCHitOnCollision CTCVillage; t*.log)
Found: 007119c0 (landed right in C_SHARED_3), 008954a0 and 008c89d0 (landed in C_GETSUBDEF_3 with better texts) leave the kit: nothing left to do, their prepared texts were older. 009054f0 joins:
 0x013BB660 is ?LungeLastFrameUsed@NBalverineCombat@@3JA (public record in Ego_r, Ego_d, FableWin.pdb; FableWin 4:086d94 = 0x4ac6d94 is what its CanLungeThisFrame 0x2b3bf75 reads), was the stand-in g_lastLungeFrame in 00905550 and 009054f0.
0080d0b0: engine/CTCDExplosion.h gives 575 of 580 (CDefPointer member; 60 trials, nx11/t); final = local class with shared element types (t/0080d0b0.cpp, equal). No change of CTCDExplosion.h then.
04:38 texts of all 46 rows in in/C_NMIX_11/src: own bytes equal to Fable.exe (nx11/retail.tsv); headers with new switches: CTCAvoidRegionExit, CTCHitOnCollision, CTCVillage (hdr/C_NMIX_11). Own-object tests for all rows: nx11/tests.py + mkt.py (40 rows), nx11/tinc.py (6 rows that compile their source: unnamed namespace), controls rtrun.sh -> rt_*.log, ctlsrc.py -> ctl.log.
Left: controls, copies (uckpre), chkkit parts, header readers, README, tables.
04:45 0071fe70 joined (home of __make_heap; its name was the stand-in that 00721400 no longer uses): 47 rows. nx11/chain.sh runs: rt_b, rt_c (controls), chkkit (sh2/nx11, chkkit.log), rt_d; end = nx11/chain.done. Header readers: hdr.log (11, 9, 216; 0 differ). nx11/desc.py writes DESCRIPTIVE.tsv and EXPECTED_ADD.tsv.
