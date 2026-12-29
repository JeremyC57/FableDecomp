# C_NHEAD_3 (lane 3): CURED, waits for main's look at the new header diffs, then for the order to build. Head 4c8d6bf941. 29 December 06:58
S=SCRATCH ; L=$S/lanes/CB3
- Input `$L/in/C_NHEAD_3`: 81 src (76 + the five rows of the pool switch: 00c22100 01212b26 00c28380 00c28540 00c28560), 81 tests, 25 headers (24 changed, 1 new; HDRPATH.tsv), all tables, SELF_ADD.tsv (Unwind@ marks of 01214558 0121456a), hand_fix.py. README `$L/sh2/README_C_NHEAD_3.md`; open marks BASESHA, GATEDSHA, @ACCESS@ and the figures of the built objects.
- How the input is made: `nh3/pkc.py` (pool header), `nh3/hdr2.py` (other headers of the cure), `nh3/cure.py` (sources, from nh3/old/src, nh3/try and HEAD), `nh3/tests.py` + `nh3/handtests`; then `nh3/mkin.py; nh3/tables.py; hn/hand.py C_NHEAD_3; in/C_NHEAD_3/hand_fix.py; nh3/mkt.py` (mkt needs the trial objects of nh3/vtpre.sh). README: `bash nh3/rd.sh` (rdedit.py + readme.py). `nh3/old` = the texts before the cure.
- Header diffs: `$S/swarm/hdr/C_NHEAD_3/` (25). New or changed since the coordinator's yes of 06:25: PKCHandleBasedMemoryPool.h (switch FABLE_RETAIL_PKC_POOL_ENGINE_TWIN, today's text in the other branch), CLandscapeBackgroundTreeNode.h (FABLE_FASTCALL, + PeekMinZ/PeekMaxZ), and eight small ones with one declaration or accessor each: CEngineMap.h CEngineLocalDetailGenerator.h CEngineCamera.h CLandscapeBackgroundPatch.h CEnginePrimitiveSimulationInfo.h CParticleProgram.h CEngineClothRenderer.h CEngineClothSimulationStaticMesh.h. The other 15 are as accepted.
- For the build: nh3/line6.sh in place of sh2/line6.sh; it calls nh3/chain_hdr.sh (new: puts SELF_ADD.tsv into the built kit's SELF_SYMBOLS.tsv), nh3/aphdr.py, nh3/catcommit.py. None of them has run.
## Results (trial objects, 06:42 to 06:56)
- sh2/n3/*.out: vtpre 81 OK; uckpre no NEWDIFF; tests d1/pt_C_NHEAD_3.log 81 PASS, all need the own object; clash 0 new, 1 HEAD pair; testinc 0; lm 0 new; hdrpol 0; sel 0 change of 239; 6b 0 clashes, 1 HEAD debt; calltgt NEW 6 = one callee 00c29480 (C_NTEXT_5), bytes equal; callers "to look at 6" are the same six as before the cure.
- Fable.exe alone: nh3/retail.tsv 79 EQUAL; 01214558 0121456a DIFFERS, because swarm/tool/exe.py and copiesonly.py take the Unwind@ mark from the tree's self_symbols.tsv only. With the marks (own copies nh3/utool): exe_u.txt 81 of 81 equal, retail_u.txt 2 EQUAL.
- Headers: nh3/off4.log: 2,915 rows outside the kit, 0 with another text (sources and tests).
- Pool: nh3/pool2.txt: 19 old names of 17 functions, 26 HEAD objects name one, all in the kit; no object with both CHeader spellings. LATER_ROWS: 1,048 readers of the pool header without the switch.
- Errors: ctl.log rtD.log ctl2.log ctl3.log rtE.log rtE2.log (the last run of a row counts): 836 in 81 rows, 808 noticed, no row with 0.
- Local classes (localdefs.py, nh3/locals_head.txt, locals_new.txt): 178 at HEAD, 3 now (00b812f0 CEngineSimulationManager, 00c37840 CSoundEventManager, 00c36cc0 C00c361e0).
- Compiler lines of the five rows: nh3/nocomp.tsv, nocomp_pk.txt.
## Order with other kits (OVERLAPS.tsv)
- CLandscapeBackgroundTreeNode.h: this kit, then C_NHEAD_1. 00c37840 and its test: this kit, then C_NMIX_21 (left there: CSoundEventManager). CSalPlatform.h stands on C_NMIX_1's text, which is in the head.
## Left out
- 00c2d0c0 (BACK.tsv).
## Next
1. main and the coordinator read the ten new or changed diffs. 2. Order to build: nh3/vtpre.sh is not needed again; line with nh3/line6.sh, then the figures of the built objects, retail.tsv + exe.txt into the kit's logs. Deleted: nv/vtp/C_NHEAD_3/t, nv/off_NHEAD3.
