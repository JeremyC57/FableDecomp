# C32X run k1n: four new Codex rows (S1A), graded against Fable.exe 2026-12-12

| Row | Leaf | Test |
|---|---|---|
| 0x0072FB70 | `?FrameUpdate@CTCDummyVillager@@UAEXXZ` | Codex test that compiles the row source with fixtures (graded path), PASS |
| 0x0091B570 | `?Update@CAIStateGroup_SeekPerceivedThing@@UAEXXZ` | Codex test that compiles the row source against a fixture class (FABLE_SEEK_PERCEPTION_FIXTURE), PASS |
| 0x009F73C0 | `?OnPostSwapScreens@CVsyncCallbackTimer@@QAEXXZ` | Codex test that compiles the row source with fixtures, PASS |
| 0x00CBF7FE | `?PlayCutsceneSound@@YIXAAV?$map@HVCCharString@@U?$less@H@std@@V?$allocator@U?$pair@$$CBHVCCharString@@@std@@@3@@std@@H@Z` | Codex model-only test, PASS (DEBT.tsv R-HOSTMODEL) |

## Landing order
With k1 and k2, after them (S1A lands as one group). The seven `add` lines that duplicated k1's `replace` results (the five
CVsyncCallbackTimer statics, AtmosMusicType, GlobalCutsceneOverridingMusic) are removed from TABLE_CHANGES.tsv (kept in
evidence/TABLE_DUPS_DROPPED.tsv): apply_table treats an add of an existing pair as a miss and then writes nothing. work/tabsim.py,
apply_table's logic in memory on the worktree table, applies k1 (14 replace, 6 delete), k2 (4 replace), then k1n (10 add) with 0 misses.
If k1 does not land first, those seven pairs are missing and k1n needs them back.

Oracle: STATUS proven_body_bytes cut from Fable.exe (0072fb70 1278, 0091b570 498, 009f73c0 732, 00cbf7fe 465).
0091b570: BOUNDS.tsv (ret at +0x1F1, int3 padding to the next code at 0x0091B770).

Gained copies (fx/gained.py on pk/): four holds, each a byte-identical pick-any copy of the S1A or landed definer
(work/comdat.py, sel 2 in both):
- 0072fb70 vector<CThingMarker*>::push_back = k2 0062e7e0 (50 B, aedf356b08b2)
- 0091b570 for_each<..., mem_fun_t<void,CTCPerceiveThing> > = k2 0091b890 (60 B, d8ba619c728c)
- 0091b570 ~_List_base<CTCPerceiveThing*> = k2 0091b910 (62 B, 419815d686b0)
- 0091b570 CThingSearchTools::GetAllTCsInRoughArea<CTCPerceiveThing, ...> = landed 0x0091BA40 (683 B, baad79e9c1fa)

## Gates (evidence/GATES.txt)
- 0072fb70	strict RELOCATION_MATCH PASS	nonstrict RELOCATION_MATCH PASS	purity genuine/genuine	banned -	pdb egor,fablewin	pk [13 EQ  83 NOADDR  1leaf]	link [definers=13 no_object=0 own_dups=0]	vt []	self --->agree_pdb	warns -	test includes-row
- 0091b570	strict RELOCATION_MATCH PASS	nonstrict RELOCATION_MATCH PASS	purity genuine/genuine	banned -	pdb egor,fablewin	pk [10 EQ  81 NOADDR  1leaf]	link [definers=9 no_object=0 own_dups=0]	vt [GATE2 OK]	self --->agree_pdb	warns RELOC_NAME,RELOC_NAME	test includes-row
- 009f73c0	strict RELOCATION_MATCH PASS	nonstrict RELOCATION_MATCH PASS	purity genuine/genuine	banned -	pdb egor,fablewin	pk [14 EQ  13 NOADDR  1leaf]	link [definers=14 no_object=0 own_dups=0]	vt []	self unchanged	warns RELOC_NAME	test includes-row
- 00cbf7fe	strict RELOCATION_MATCH PASS	nonstrict RELOCATION_MATCH PASS	purity genuine/genuine	banned -	pdb egor,fablewin	pk [5 EQ  17 NOADDR  1leaf]	link [definers=5 no_object=0 own_dups=0]	vt []	self unchanged	warns -	test model-only
- tracker (alone against HEAD, evidence/TRACKER_SIM_solo_vs_HEAD.tsv): 14 moves, 7 splits that k1 / k2 clear; link: 0 duplicates, every definer compiled

## Tracker (evidence/TRACKER_SIM.tsv)
TRACKER_SIM.tsv is k1n's own increment over k1 + k2 (S1A group sim minus the k1 + k2 sim): the two new rows
0072fb70 and 0091b570 go to agree_pdb, and four addresses gain k1n as a witness with no status change; no split.
EXPECTED_MOVES.tsv (`address old new run`, real moves only) holds just the two moves (- -> agree_pdb); with k1's 17 and k2's 12 it is
exactly the 31 real moves of runs/s1a/GROUP_TRACKER_SIM.tsv (work/movesplit.py). (009f73c0 and
00cbf7fe already had their self symbols, so their status does not move.) Alone against HEAD, k1n shows 7 splits (0062e7e0, 007304f0, 008fcf60, 0091b890, 0091b910, the five 013cb4xx statics, 0143e8fd / 0143e900): each
is a HEAD made-up name that k1 / k2 respell. The S1A group sim ($A/x/s1_sim.tsv, fx/groupsim.sh s1 k1 k2 k1n) has none of them.

## T3_PORT_QUEUE lines settled
None (case-insensitive grep: no line).
