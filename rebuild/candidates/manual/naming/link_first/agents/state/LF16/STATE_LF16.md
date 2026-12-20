# STATE_LF16 (link-first group 1 collisions, successor of LF15)
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad. Predecessor: $S/p9_lf15/STATE_LF15.md (last block).
Env $S/p9_lf16.env (prefix LF16_, INFLIGHT $S/p7_inflight/LF1.txt). Kits $S/p9_lf3/kits; build p9_lf10/tools/build_kits.sh 3 via lf5lock; gate p9_lf15/tools/gate_kits.sh 3.
## Log
- 15:16 g6.sh (RANSOMGCOPY_1 rebuild+gate unchanged, HEAD 0da6dfa284) -> p9_lf16/g6.log; c45.sh (rebuild+gate RTREEDTOR_4 then _5 at HEAD; _4 old base 71cab84a0a) -> c45.log.
- 15:2x RANSOMGCOPY build: 1 row proven (FILES 1 row; 00de8340 identity line, file unchanged), head_pairs both #self, no miss. RTREEDTOR_6 META written, LF1 +4; chain c6.sh (after c45) -> c6.log
- 15:2x RANSOMGCOPY gate 1 STOP step 5: ??_G copy NOADDR (00de8340 has no self_symbols line; SPAWNCOPY took it via callee identity). Fix: NOHOME_BOOK.tsv addr:00de8340 (POST_BUILD + NOHOME_BOOK.add), META rows_count 1 (FILES), gate 'GATE_LINE'. Gate-only rerun -> p9_lf16/g6b.log
- RTREEDTOR_7 (LF16, 006311d0/00631420, callee 00630d90, NF50 form, no HAND) kit dir ready; chain c7.sh (after c6) -> c7.log. LF1 +2.
- 15:38 killed my c45 chain (RTREEDTOR_4 gate in 6b, ~240/1600) so RANSOMGCOPY gates first; c45b.sh (after g6b: gate-only RTREEDTOR_4, build+gate _5) -> c45.log; c6/c7 wait on it.
- 15:40 RANSOMGCOPY_1 GATES_PASS at ed973e9b1e (FILES 1 row, NOHOME_BOOK added), REPORTED. c45b running (RTREEDTOR_4 gate-only).
- rc1 probes (stand-in-callee option a): 0079eec0/0079f2e0/0079f450 set<CThing*> and 00566110/00567740/00567ef0 map<EOnlineScoreboardActivity,float>: all 6 RELOCATION_MATCH, leaves verified, no HEAD self/binding of the new spellings. Ruling asked (a/b/c), rec (a) LF16_RTREECALLEE_1.
- LF16_RTREECALLEE_1 kit dir prepared (6 rows, src/KIT/HAND/DESCRIPTIVE/POST_BUILD), META not yet; NOT built: waits for main's ruling (a).
- 15:5x main: RANSOMGCOPY queued 67feaf12d8, RTREEDTOR_3 queued c89a9c1bb5. Ruling ad98352e96 (a) pilot RTREECALLEE_1; checks done (callers, ownership), META written, LF1 +6, chain c8.sh (after c7) -> c8.log. RTREEDTOR_7 META gained key-type evidence (FableWin ??0/??1?$map@KVCCharString + Ego_r CUIDef::ActionMap).
- main accepted RTREECALLEE_1 + RTREEDTOR_7 (build after 4/5/6; ask priority census passes before reporting).
- 17:0x RTREEDTOR_4 gate 6b slow: strongdef compiles ~12.9k uncached rows (census 46028/58912). Asked main: (a) census pass, (b) seed sd/ from previous gate objs, (c) wait.
- main (a): census final_refresh26 running (~2h). Killed c45b parent (gate 4 keeps running) + c6/c7/c8 waiters. New chain c9.sh: after gate 4 -> build 5,6,7,CALLEE -> wait FINAL_OK (final_refresh26.log or touch p9_lf16/GO_GATES) -> gate 5,6,7,CALLEE. log c9.log
- Pair 3 survey (callee 00527860 stand-in FreeTree, 51-byte trivial shape; for a later RTREECALLEE kit): tree map<u64, NThingManager::CEntityRuntimePersistence::CPersistedDeadEntity>.
  Witnesses: 00528ca0 follows ??0?$_Rb_tree<u64,pair<const u64,CPersistedDeadEntity>> 00528c60 (agree_std); 00529d20 follows ??0?$map<u64,CPersistedDeadEntity> 00529ce0 (agree_pdb).
  Callers of 00527860: 0052376a CEntityRuntimePersistence::Clear 005236f0 (agree_pdb) on this+0x18; 0052c4c7 ~CEntityRuntimePersistence 0052c4b0 on this+0x18 (Ego_r: the class's only map, at +32; retail CArray 12 bytes -> +0x18);
  00528352 / 00528b52 two clear() shapes (00528340, 00528b40 stand-ins); 0052a092 ??4CRetailTree_00529230 0052a070 (tree operator=); 00527876 self; 00528cb2/00529d32 pair.
  Pair 4 (0071f8f0 / 007208e0) waits for pilot landing + RTREEDTOR_5/_6 review (main).
  Pair 3 probes p9_lf16/rc2 (header engine/NThingManager_CEntityRuntimePersistence.h, PersistedDeadEntities member): 00527860/00528ca0/00529d20 all RELOCATION_MATCH, leaves verified; ~map spelling in FableWin. Ready for RTREECALLEE_2 after pilot lands (ask main).
- 17:2x main: stop RTREEDTOR_4 gate (done, gate dir removed). c10.sh: build 5,6,7,CALLEE now; after FINAL_OK (final_refresh26 or touch GO_GATES) gate 4,5,6,7,CALLEE. log c10.log
- c10 replaced by c11.sh (RTREEDTOR_5 build from c10 continues; c11 builds 6,7,CALLEE; after FINAL_OK rebuild+gate 4,5,6,7,CALLEE each). log c11.log (+c10.log for build 5)
- main: wait for main's message (not the log) -> c12.sh gates only after 'touch p9_lf16/GO_GATES'. Main will warn before B_RTREEDTOR_15 lands (fable_map.h; don't start a 6b across it).
- 17:3x builds done: RTREEDTOR_5 (3 rows, 3 moves, base ad98352e96), _6 (4/4), _7 (2/2), RTREECALLEE_1 (6 rows, 4 predicted moves: callees 0079eec0/00566110 split_unknown predicted no move -- check step 8 at gate; add MOVES_ADD if needed). c12 waits GO_GATES.
- 18:2x main GO: touched GO_GATES; c12 gating 4,5,6,7,CALLEE (rebuild each).
- RANSOMGCOPY_1 landed 681f78146c; LF1 lines cleared (bak p9_lf16/LF1.inflight.bak).
- 18:3x RTREEDTOR_4 GATES_PASS at 019632db07 (6 rows, 6 moves), REPORTED.
- RTREEDTOR_5 gate STOP 6b: 00CBFB7D (/Os TU) ~_Rb_tree<CCharString,bool> copy DIFFERENT v 007adb50 home; end-of-TU restore probe makes 4 tree copies EQ but leaf DIFFER 74588v74778. Trimmed kit 5 to 2 rows (0070af90/0070b0e0; backup p9_lf16/RTREEDTOR_5_3row_backup, 007adb50 src in hold_007adb50), LF1 007adb50 line removed. Re-gate after c12.
- main confirmed 2-row RTREEDTOR_5; 007adb50 follow-up logged by main (needs 00CBFB7D optimize-region fix). c13.sh re-gates 5 after c12.
- 18:45 RTREEDTOR_6 GATES_PASS at 130061d2f2 (4 rows, 4 moves), REPORTED.
- 18:51 RTREEDTOR_7 GATES_PASS at 4e565494a0 (2 rows, 2 moves), REPORTED.
- 19:02 RTREECALLEE_1 GATES_PASS at 45f5555801 (6 rows, 4 moves), REPORTED. c13 re-gating 2-row RTREEDTOR_5.
- RTREECALLEE_1 queued. NOTE: callees 0079eec0/00566110 tracker moves (split_unknown -> agree_descriptive) appear only after the census re-reads them; next census delta confirms. Pair 3 builds after pilot lands (main tells).
- 19:09 RTREEDTOR_5 (2 rows) GATES_PASS at 8eb6070fe8 (2 moves), REPORTED. Queue empty except pair 3 (waits pilot landing).

## RESUME POINT (LF16 hand-back, 19:1x)
Kits passed and reported (all queued by main):
- LF15_RANSOMGCOPY_1: landed at 681f78146c; its LF1 lines are cleared.
- LF15_RTREEDTOR_4: 6 rows, gated at 019632db07, queued f4f2453d19.
- LF15_RTREEDTOR_6: 4 rows, gated at 130061d2f2.
- LF16_RTREEDTOR_7: 2 rows, gated at 4e565494a0.
- LF16_RTREECALLEE_1: 6 rows, gated at 45f5555801. Pilot of ad98352e96.
- LF15_RTREEDTOR_5: trimmed to 2 rows, gated at 8eb6070fe8.
- RTREEDTOR_1/2/3 were queued by main earlier.
LF1.txt still holds the lines of the queued kits (RTREEDTOR_1-7, RTREECALLEE_1). Clear them as each kit lands.
Waiting to build:
- Pair 3: callee 0x00527860, pair 0x00528CA0 / 0x00529D20, map<u64, CEntityRuntimePersistence::CPersistedDeadEntity>.
  - Probes are in p9_lf16/rc2; all 3 grade RELOCATION_MATCH.
  - Main accepted the evidence (survey above). It builds as RTREECALLEE_2 after RTREECALLEE_1 lands; main says when.
  - Kit form: copy LF16_RTREECALLEE_1's (src comments, KIT, HAND, DESCRIPTIVE, POST_BUILD, META).
- Pair 4: callee 0x0071F8F0, pair 0x007208E0 / 0x00720E80, map<CCharString, pair<long,CDateAndTime>>.
  - Its witness is a member-run one on a stand-in callee.
  - It waits until main has reviewed RTREEDTOR_5/_6 and RTREECALLEE_1 has landed.
Holds:
- 0x007ADB50, ~_Rb_tree<CCharString, pair<const CCharString,bool>>.
  - RunCutsceneMacro 0x00CBFB7D is an /Os TU, so its pick-any copy differs from the /O2 home.
  - The end-of-TU restore makes the tree copies EQ but moves the leaf to DIFFER (74588 v 74778). 1 attempt.
  - Main logged it as a follow-up: it needs a 0x00CBFB7D optimize-region fix that keeps the leaf RELOCATION_MATCH.
  - 0x007ADD50 (CX1 line) waits on the same fix. The 3-row backup is in p9_lf16/RTREEDTOR_5_3row_backup; the 007adb50 source is in hold_007adb50.
- 0x006F4DF0 / 0x006F5040 (callee 0x006F4C20, map<u64,CCombatantInfo>): two ??0?$_Rb_tree at 0x006F1AE0 / 0x006F5000, so which one is map::map is ambiguous. Not raised as a ruling.
- From LF15, still held: the 004ad690 pair, 004c2950/004c4490 (need 004c5da0), 00553c00 and 00630d00 (cl.exe spin), 00792880 and 00797c20 (only split_unknown neighbours, so no witness per ruling), 00696d60, 00529fb0, 005689c0 and 0056dd20 (fail check 1).
- Fail check 1 or need a ruling: 00739910 and 00869e70 (multimap twins with no tree-member witness), 005e2980, 00619d00 (stand-in neighbour), 0048d6e0 (stand-in neighbours), 004aa650 (3-way).
- Unproven-type callees: 00510da0, 00824830 and 00824870 (CUnprovenContainer neighbours), 007e8fe0, 00817280, 008b1d40/80/c0, 00527950 (Unproven ctor neighbours).
Follow-ups:
- 0x0070A570 CTCTextureDecal::PeekEngineDecals emits a pre-existing pick-any ~map<long,CEngineTextureDecal> copy that comdat_cmp reads DIFFERENT from the new home 0x0070B0E0. It is unreferenced, outside the closure, and accepted under CPCALL_2. Whoever ports PeekEngineDecals should make it identical.
- RTREECALLEE_1's callees 0079eec0 / 00566110: their tracker moves (split_unknown to agree_descriptive) show only after the census re-reads them.
Group-1 candidates already spotted (not worked; p9_lf16/two.tsv lists two-address strong families with both rows landed):
- ??0CObjectAugmentationSoundSet 00765cc0/00768fa0 (+ one-arg twin 007688e0): byte-identical, no callers.
- ??1CReactionFrequencyTraitsArray 00677810/0067a520: 0067a520 is called from Transfer<> 0x0067B820; 00677810 sits in the member run, matching the FableWin order.
- ?GetTargetPosition@CThingAICreature 006a9520/0082fe60; ??0CEnginePrimitiveHandle 0041be50/005bb9e4; ??0CFireEffectCreationSet 004e0a05/00c5d550; ??RCThingFilter_AICreatureHasProperty 006a75d0/006c4560; ??0CUIMiniMapMarker 005fa530/00613510.
- In the symbol map: 0087e840 is CCreatureAction_StabbedToDeath::FinishAction by RTTI, but it is not a landed row, so it is no link item. 006aeb10 may be GetStringAsCharArray@CDefStringTable (one source).
Tools in p9_lf16/tools: gen_rtree3.py (LF16 copy, optional nohand/was), callers.py (E8/E9 + abs xrefs), hpcheck.py (head_pairs check per kit), mkproot.sh, try.sh (p9_lf16/proot).
No chain or gate of mine is running.
