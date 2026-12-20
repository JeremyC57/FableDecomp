# STATE_LF14 (link-first group 1 collisions, successor of LF13)
S=$S. Predecessor: $S/p9_lf13/STATE_LF13.md (RESUME POINT), $S/p9_lf12/STATE_LF12.md.
Env $S/p9_lf14.env (prefix LF14_, work $S/p9_lf14). Build/gate tools as LF12/LF13 (kit dirs $S/p9_lf3/kits; build_kits.sh 3, gate_kits.sh 3 from p9_lf7).
## Log
- setup done. Order: GETEVENT_2 (3 rows) -> FireCDispatcher proposal -> anon-six proposal -> rest of group 1.
- GETEVENT_2: proot ($S/p9_lf10/proot, mkproot at 2e20e26804 + LF14 patches). Patches with comments: $S/p9_lf3/hdr/LF14_{CTCEntityEvents,NEntityEvents_CEventHitBase,NEntityEvents_EventFilters}.patch
  (drafts $S/p9_lf14/hdr/{orig,new}). Homes 47a0/4840 RELOCATION_MATCH (LF13 sources + full headers, $S/p9_lf14/gev2/src).
  Caller 0fb0: attempt 1 (`if(!(name==""))` by-name arm first) DIFFER 383v381 (block order); attempt 2 (`if(name==""){Bind2} else if(Bind3)`) RELOCATION_MATCH.
  Caller keeps HEAD local views (CThingNative, PointerView, ScriptBaseNative, ActiveQuest; QuestManagerNative replaces local CQuestManager as 15b0),
  drops local CBasicString/CCharString/pair/CVectorMap/filters/Bind/CTCEntityEventsNative + stand-in bodies; same macro block as 4840.
  cmp.sh: every common COMDAT caller v homes SAME; no ??_7/??_G in the 3 objects. Kit dir $S/p9_lf3/kits/LF12_GETEVENT_2 (KIT 2 X_self, HAND_ADD 2 caller lines, HDRS 3).
  LF1.txt + "008d0fb0 LF12_GETEVENT_2" (bak p9_lf14/LF1.inflight.bak).
- 11:56 LF12_GETEVENT_2 GATES_PASS at 28dfecc1f8 (3 row objects + 3 headers; 4b 208 includers 3 differ kit rows only; 6b 2 new selves 2 identical pick-any; pk_all NEQ 0; 2 moves split_unknown->agree_pdb).
  Tools: $S/p9_lf14/tools/{gate_kits.sh,post_gate.sh,finish_lf14.py} (finish copy: META rows_count / rows_extra). Chain $S/p9_lf14/g2.sh -> g2.log. Clear LF1 lines 008d47a0/008d4840/008d0fb0 when landed.
  Follow-up found: 0x00811100 self is made-up ??RCIsHitEventHitByThingWithScriptName@@QBE_NABUCHitEvent@@@Z; 9 GetEvent rows reference PDB ??R..@NEntityEvents@@QBE_NPBVCEventHitBase@1@@Z at 00811100 (1-row respell kit candidate).
- FireCDispatcher survey: each of the 8 = slot 4 SuspendableProcess of no-RTTI vtable of CSpawnedFunc1<NScript::<S>,CScriptThing> (vt slot0 = manifest ??_G of that class; spawn site stores vt + member ptr):
  da29b0 CQ_MinionCampScript(CheckBriarHit) dca660 CQ_OpeningGraveyardSecretPassageScript(FadeObjectUp) de8300 CQ_RansomVictimScript(CheckVictimHit) e39100 CV_AssassinAttacksScript(WatchForAssassinDead)
  ea7610 CV_LostTraderScript(WatchForQuestFailureState) ec52f0 CV_RockTrollFirstEncounterScript(WatchForRockTrollKilled) ed9960 CV_TalentlessBardScript(WatchForAttack; NO header) ef8cc0 CPersonalScript_EmptyScript(ChangeAlpha).
  "event" = by-value CScriptThing Par1 copy (CBaseClass vt 01231710 -> CScriptThing vt 01238c8c). Names FableWin only. Precedent form LF2_SCRIPTTHING_1 (00d9d8f0, 00f06370). vtables fire_vt.txt.
- 12:00 main stopped GETEVENT_2 ship (new local QuestManagerNative). Fixed: 0fb0 on CQuestManager.h (ACTIVEQUEST(_SCRIPT), 3DD0 form); kept HEAD CThingNative/PointerView
  (PeekTC form emits NEQ ??$PeekTC<const CTCEntityEvents> v home 005d86e5). Re-gated PASS at bb01c4dc1e, reported.
- LF14_SCRIPTNAME_1 (0x00811100 respell, main asked first): src $S/p9_lf14/sn/src, kit $S/p9_lf3/kits/LF14_SCRIPTNAME_1, chain s1.sh -> s1.log. LF1 + 00811100.
  Row reads PHitParams->GetPThingHitting() in place (inline GetPHitBy body emits pick-any copy beside NODUP home 00810fc0).
- GETEVENT_2 LANDED ae18fb5735, LF1 lines cleared (bak2).
- 12:15 LF14_SCRIPTNAME_1 GATES_PASS at 1a0afc28ba (1 row, 1 move), reported. Clear LF1 00811100 when landed. finish_lf14 fixed ("was" = the self line).
- FIRESPAWN approved (a) all 8, one kit LF14_FIRESPAWN_1. Header draft $S/p9_lf14/hdr/CV_TalentlessBardScript.h (two-branch) sent to main; WAIT for commit before build.
  Probes $S/p9_lf14/fire/q<addr>.cpp all RELOCATION_MATCH (ed9960 with FABLE_RETAIL_CV_TALENTLESSBARDSCRIPT on proot copy of the header).
- FIRESPAWN kit dir ready (src/KIT/HAND_ADD/META) $S/p9_lf3/kits/LF14_FIRESPAWN_1; waiting header commit. Verified latest census: only the 8 Fire rows bind ??_7CEventBase@@6B@.
- anon-six proposal (A: one unit + 9 include rows, Option S terms) sent. Flags check: all 10 default flags; pragmas only pack (local models) and auto_inline around stand-in bodies (1130).
- SCRIPTNAME_1 LANDED ca1b76f326 (LF1 cleared). Header committed 9567e817bf; FIRESPAWN build started (chain f1.sh). LF1 +8 FIRESPAWN.
- FIRESPAWN gate 1: CHAIN_STOP tracker (standin->catalog_standin); added RELABEL.tsv (8 lines), rebuild f1b.log. Anon-six sizing: 6 homes group 2/3 (48f0/49b0 2_wrong_binding; 4a90/4b50/4c10/4e30 3_unresolved), callers 6_cosmetic. Object mode hold (EXTRA_RULES ~505-540, Gate 0 unproven) likely covers (A).
- 12:36 LF14_FIRESPAWN_1 GATES_PASS at 1427e82796 (8 rows, 8 moves standin->agree_pdb; RELABEL needed). 11 differing pre-existing outside copies (spawn-site Main + ??_G rows,
  29 v 50 bytes, out-of-line CScriptThing copy) -> asked main SHIP_DIFFCOPY_OK + follow-up kit (11 rows onto inline CScriptThing copy). Clear LF1 8 FIRESPAWN lines when landed.
- Anon-six sizing sent: value yes (6 homes group 2/3), object-mode hold likely applies, strong include-row tool path untested -> recommend park.
NEXT: rest of group 1 family by family (held: family C EQ_FLAT, Compare A, 0x00787F29, erase@CRetailVector_pod8). Survey source: $LF/BY_ADDRESS2 group 1 outside 0x009-0x00B.

## RESUME POINT (LF14 hand-back, ~12:58)
Landed: LF12_GETEVENT_2 (ae18fb5735), LF14_SCRIPTNAME_1 (ca1b76f326); their LF1.txt lines cleared (baks p9_lf14/LF1.inflight.bak*).
LF14_FIRESPAWN_1: final GATES_PASS at 57f108ff1a (8 rows, 8 moves), main approved shipping (differing-definer extension). LF1.txt holds its 8 lines
  (tag LF14_FIRESPAWN_1): clear when main says landed.
FIRST NEXT: kit LF14_SPAWNCOPY_1 (owed by main's order before the rest of group 1): makes the 11 differing SuspendableProcess copies identical.
  - 8 ??_G rows 00da29f0 00dca6a0 00de8340 00e39510 00ea7650 00ec5330 00ed99a0 00ef8d00: add FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY + FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR
    (probe sources $S/p9_lf14/cp11/j<addr>.cpp: RELOCATION_MATCH, only NEQ the pre-existing ??1CSpawnedFuncBase). Comment line per row needed.
  - 3 Main rows 00da0ef0 00de6c20 00ea59e0: R4b decl form via FABLE_RETAIL_CSPAWNEDFUNC1_CALL_PROCESS_PASS33 (k<addr>.cpp: RELOCATION_MATCH, copy leaves,
    NEQ subset of HEAD). README per R4b conditions 1-5 (vtable slot reference -> home), object diff HEAD v new.
  - Check after FIRESPAWN lands: 6b reads 15/15 identical; also check LF2_SCRIPTTHING_1 precedent scripts' Main/??_G rows (HobbeToothContest 0x00D9D8F0,
    AmbushTraders 0x00F06370, HobbeCave 0x00D97360) for the same differing copies.
Anon-six: PARKED by main behind object-mode Gate 0 (hold line filed). Class keys: U/V from the PDB mangled letter.
Other follow-ups: 0x008D0FB0 CThingNative view removal waits for the PeekTC<const CTCEntityEvents> debt (NEQ copy v home 0x005D86E5, also in 0x008D3DD0).
Tools (mine): $S/p9_lf14/tools/{gate_kits.sh (waits refresh23), post_gate.sh, finish_lf14.py (META rows_count/rows_extra; "was" = self line), try.sh, odiff.py, xdis.py};
  chains p9_lf14/{g2,s1,f1}.sh (copy and sed the kit name). Build = $S/p9_lf10/tools/build_kits.sh 3 <KIT> from p9_lf3 via p9_lf5/tools/lf5lock.sh.
  proot $S/p9_lf10/proot (mkproot.sh resets it). GOTCHAS: never write in wt_lf3 while a chain runs (build resets it); tracker stop standin->catalog_standin
  => RELABEL.tsv; gen_class_headers.py writes into its own ROOT: run it in a scratch copy with tools/decomp_pipeline copied (not symlinked).
Group 1 remainder (snapshot BY_ADDRESS2, outside B band): ~3047 items; biggest stand-in families: CLandscapeBackgroundPatch_vector_deleting_destructor (203),
  ??1T@@ (173), ?VecDel@T@@ (160), ?Reset@AutoTinyCountedHandle@@ (146), ?Get@T@@ (133), ?Release@CIVCP@@ (115), CTCCarryable_OnKill (104), _Compare@8 (85, family A held),
  ?Run@T@@ (74/61), ?Clear@List@@ (55), CActiveFile_OnReadFinished (55), CThingSwitch_CompositeScalarDeletingDestructor (52). Re-check at HEAD; held list unchanged.
