# STATE_LF17 (link-first group 1 collisions, successor of LF16)
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad. Predecessor: $S/p9_lf16/STATE_LF16.md (RESUME POINT).
Env $S/p9_lf17.env (prefix LF17_, INFLIGHT $S/p7_inflight/LF1.txt). Kits $S/p9_lf3/kits; build p9_lf10/tools/build_kits.sh 3 via lf5lock; gate p9_lf15/tools/gate_kits.sh 3.
Tools p9_lf17/tools (copies of LF16's, paths -> p9_lf17).
## Log
- start: LF1.txt backup p9_lf17/LF1.bak.start; cleared 16 lines of landed RTREEDTOR_1/2/3 (bfcc5fcdd9, aa9f209f91, 3388d4404a).
- RTREEDTOR_4 landed 049f0cdca4; LF1 lines cleared (6).
- GETTARGETPOS_1 approved by main; kit dir p9_lf3/kits/LF17_GETTARGETPOS_1 (hdr p9_lf3/hdr/LF17_CThingPlayerCreature.patch); LF1 +006a9520
- GETTARGETPOS_1 built BASE 23296a63dc (1 row, 432 incl/1 differ, 0 moves), META written; gate g1.sh -> p9_lf17/g1.log. RFTRAITS_1 form sent to main (3 rows: 00677810 harness home, 0067a520 ~CPersistTraits strong, 0067b820 binder), probes p9_lf17/probe, proot header edits.
- Pair 4 survey done (build after CALLEE_1 lands): callers of 0071f8f0 = 0071f906 self, 00720142 (00720130 clear() stand-in CTCCarryable_OnKill, own this), 007208f2/00720e92 pair, 007223f0 ~CTCHeroMorph 007223d0 on this+0x28 (Ego_r CTCHeroMorph::CustomToBankIndex map<CCharString,pair<long,CDateAndTime>> +60, retail +0x28 after base12+CCountedPtr8+list4+list4+vector12; class's only tree). Witnesses: 00720e80 follows ??0?$map 00720e40 (agree_pdb fablewin); twin 007208e0 member run: next 00720960 insert_unique same tree agree_std (prev 00720810 split_unknown, not a witness); callee preceded by 0071f890 _M_lower_bound agree_std. PDB sets: ??0/??1/??A map only, no multimap/set over the tree. Ownership: none in inflight/CX1_owned/B.
- Skipped (reasons): CObjectAugmentationSoundSet (FableWin one default ctor; no evidence for 2nd), CUIMiniMapMarker (no PDB proc), CFireEffectCreationSet: 004e0a05 true ctor (Ego_r tc_register run ctor/dtor/??_G), 00c5d550 is a GameCODA CSalMutex-like ctor in CX1's region (00c5d570 CX1_owned) -> CX1 finding; ??RCThingFilter_AICreatureHasProperty: 006a75d0 true (filter run), 006c4560 a 23-byte slot-1 functor after the CTCFadeOutAndIn unit, name unknown; CEnginePrimitiveHandle 0041be50/005bb9e4 unclear (Ego_r only copy ctor).
- RTREECALLEE_2 kit dir prepared (src/KIT/HAND_ADD/DESCRIPTIVE/POST_BUILD), no META yet; build after CALLEE_1 lands.
- 19:26 GETTARGETPOS_1 GATES_PASS at b5f19df312 (1 row, 0 moves, 4b 408/1 kit rows only, hpcheck OK).
- GETTARGETPOS_1 queued by main.
- RFTRAITS checks (main ruling): Ego_r C13 lines (tools/pdblines.py): proc 38 ~CPT in opinion_reaction_manager_def.hpp:81 (pick-any), proc 2 ~CRFTA in .cpp:24-30 (strong). Family: 200/200 CPersistTraits<T> dtors compgen=0 (primary template in-class empty dtor). 6 header-form attempts for caller (probe/d: a1..a6) all inline or wrong binding -> divergence. Form C sent to main: header DTOR (in-class {}) + DTOR_DECL_ONLY (caller); 00677810 unit strong ~CRFTA + harness emits ~CPT COMDAT; 0067a520 Option S include row of 00677810 unit; 0067b820 DTOR+DECL_ONLY. Probes probe/c_*.cpp all RELOCATION_MATCH. proot header = form C. Waiting approval.
- RFTRAITS_1 form C approved; kit dir written (src 3, KIT 1 X_self, HAND_ADD binder+identity, hdr LF17_CReactionFrequencyTraitsArray.patch); LF1 +3; build b2.sh -> b2.log. NO gate until main says B_RTREEDTOR_15 done.
- RTREECALLEE_1 landed 162a4a69db, LF1 cleared; RTREECALLEE_2 LF1 +3. Pair 4 allowed. Hold 6b until B_RTREEDTOR_15 done.
- main: 6b allowed now (census full at b5f19df312); gate RFTRAITS_1, RTREECALLEE_2, pair 4 when ready; hpcheck each.
- RTREECALLEE_3 (pair 4) kit dir written, probes rc4 RELOCATION_MATCH x3; LF1 +3
- c3.sh chain: build+gate RFTRAITS_1 (RB_OVERRIDE), RTREECALLEE_2, RTREECALLEE_3 -> p9_lf17/c3.log
- 19:53 RFTRAITS_1 GATES_PASS at fbb577249e (3 rows, 0 moves, hpcheck OK), REPORTED (private RB patch p9_lf17/rb_lf17.patch for main).
- GETTARGETPOS_1 landed 6fd5cdd2bb; LF1 line cleared. B_RTREEDTOR_15 back in queue after RFTRAITS_1: no new 6b after it lands until main posts delta FINAL_OK.
- killed c3 parent (CALLEE_2 gate continues); c4.sh: after it, build CALLEE_3, gate unless B_RTREEDTOR_15 landed (then wait touch p9_lf17/GO_GATES, rebuild, gate) -> c4.log
- main (a): 00527860 CODEX C10 reservation stale -> released; README updated (META notes+reserved).

## RESUME POINT (LF17, ~20:10)
Kits:
- LF17_GETTARGETPOS_1: landed 6fd5cdd2bb (1 row). LF1 cleared.
- LF17_RFTRAITS_1: GATES_PASS fbb577249e, queued 095b211f5c (3 rows). LF1 lines 00677810/0067a520/0067b820 stay until it lands. Built with private RB (RB_OVERRIDE=p9_lf17/tools/rb/respell_batch.py; patch p9_lf17/rb_lf17.patch, keep it: main's tools follow-up). POST_BUILD.sh edits TABLE_CHANGES + FINDINGS.
- LF17_RTREECALLEE_2 (pair 3): built 6fd5cdd2bb, gate running (started 19:54, before B_RTREEDTOR_15). META updated with main's reservation ruling (a) AFTER finish wrote README: patch README's reservation lines (or rerun finish_lf15.py) before reporting.
- LF17_RTREECALLEE_3 (pair 4): kit dir ready (rc4 probes RELOCATION_MATCH x3, META written). c4.sh builds it after CALLEE_2's gate and gates only if B_RTREEDTOR_15 not landed; else waits for `touch p9_lf17/GO_GATES` (after main's census delta FINAL_OK), rebuilds, gates.
Rules in force: no new 6b after B_RTREEDTOR_15 lands until main posts delta FINAL_OK. hpcheck every kit.
Skipped families (reasons in log above): CObjectAugmentationSoundSet, CUIMiniMapMarker, CFireEffectCreationSet (00c5d550 = GameCODA CSalMutex-like ctor in CX1 region; finding for CX1), CThingFilter_AICreatureHasProperty 006c4560 (unknown 23-byte slot-1 functor), CEnginePrimitiveHandle, CAIBrain::GetCurrentStateGroupDebugText 00c628a0/00c628d0 (libpk/CODA region near CPKDecompressedStream, split_unknown), CNearestBuildingWithProperty / CTavernTableDef / GetLookDirection / CopyBackBufferToTexture (one PDB proc each; twin name unknown, not surveyed further).
Findings: 0x00C2D9A0 has a made-up self ?dtor_CPersistTraits_CReactionFrequencyTraitsArray_@@YI.. with a leaf comment ??1?$CPersistTraits@ (retail comment says 0x00CB1900 body; catalog garbage) -- unrelated to 0x0067A520, needs its own name.
- 20:00 RTREECALLEE_2 GATES_PASS at 3f48d5850b (3 rows, 2 moves), README patched (reservation ruling + outside copies 0x00524290), REPORTED. CALLEE_3 gate started 20:01.
- 20:01 RTREECALLEE_3 gate STOP (step orphan): ORPHANS.tsv: ??1CRetailTree_erase0071f8f0@@QAE@XZ defined by 0x007223D0 (~CTCHeroMorph, split_fixable; row-local struct CRetailTree_erase0071f8f0 at +0x28 with an inline dtor, line 64-91 of its row). The kit removes that spelling's addresses -> orphan. RTREECALLEE_2 queued by main (outside copies accepted).
## RESUME POINT (LF17 hand-back, ~20:15) -- supersedes the earlier block
- Queued, not yet landed: LF17_RFTRAITS_1 (095b211f5c), LF17_RTREECALLEE_2. Clear their LF1 lines when main says they landed. GETTARGETPOS_1 landed (lines cleared).
- LF17_RTREECALLEE_3 (pair 4) is NOT passed. Next step: add 0x007223D0 (~CTCHeroMorph) to the kit: swap its row-local CRetailTree_erase0071f8f0 member (+0x28) for std::map<CCharString, std::pair<long, CDateAndTime> > from stlport/fable_map.h + fable_string.h + engine/CDateAndTime.h (no new class model; ideally the whole row onto shared headers), probe that its leaf stays RELOCATION_MATCH (its ~map inline -> call _M_erase 0x0071F8F0), and move its binding ?Erase@CRetailTree_erase0071f8f0 (LEFT now) to the new _M_erase spelling with a HAND line; update META (rows_count 4, binder note, LEFT list). Gate only when no B_RTREEDTOR_15 census delta is pending (main posts FINAL_OK). LF1 lines 0071f8f0/007208e0/00720e80 stay; add 007223d0 before staging.
- Private respell_batch copy p9_lf17/tools/rb/ (patch p9_lf17/rb_lf17.patch): keep (main's tools follow-up).
