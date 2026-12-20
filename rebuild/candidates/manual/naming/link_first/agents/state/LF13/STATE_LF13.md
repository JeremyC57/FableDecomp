# STATE_LF13 (link-first group 1 collisions, successor of LF12)
S=$S. Predecessor: $S/p9_lf12/STATE_LF12.md (RESUME POINT).
Env $S/p9_lf13.env (prefix LF13_, work $S/p9_lf13). Build/gate tools as LF12 (kit dirs in $S/p9_lf3/kits).
## Log
- 10:25 Setup. census final_refresh22.log running (delta 154 rows). Main committed 3 new headers 0ba33e035b.
- 10:40 EVTGDEL_2 kit dir $S/p9_lf3/kits/LF12_EVTGDEL_2 (KIT 7 X_self, HAND_ADD: Create_ -> anon MakeOne map-only, ??_7CEventBase_Derived_<a> -> derived ??_7 map-only,
  ??_7CEventBase@@6B@ -> NEntityEvents 0124f2c4; Destroy_ omitted: no table line, no counterpart). HDRS 3 patches (HitThing KillLocked Triggered). Sources have
  no literal old spellings in comments (step 3b text scan). Tests are standalone (no port). Inflight LF1.txt +7 lines tagged LF12_EVTGDEL_2 (bak p9_lf13/LF1.inflight.bak).
  SIZING (orphan scan $S/orphan_cache, all landed objs): ??_G/??1/??_7 CEventBase@@ (0124f2c4) definers = the 7 kit rows (+00811ec0/ef0 self ??_G for EVTCTOR).
  FINDING: 8 FireCDispatcher rows (00da29b0 00dca660 00de8300 00e39100 00ea7610 00ec52f0 00ed9960 00ef8cc0) define/bind ??_7CEventBase@@6B@ at 01231710 (CBaseClass) - asked main (rec. follow-up, not in kit).
  Census: final_refresh22.log is a full refill (29477 rows); gate only after FINAL_OK there (gate_kits.sh waits on refresh19 only!).
- main RULING (b): the 8 FireCDispatcher rows stay out (named follow-up). Conditions: (1) after FINAL_OK redo binder sizing on CURRENT-sha census entries only
  (any row referencing global ??1CEventBase@@UAE@XZ / ??_GCEventBase@@UAEPAXI@Z without defining joins the kit) - blocks gate; (2) report proof: no row binds
  ??_7CEventBase@@6B@ at 0124f2c4 after, bindings_multi_check shows one target (01231710); (3) if 3d/3b stops on the 8: bring stop line, no waiver/RESIDUAL_OK;
  (4) README names the 8 + post-kit definer/binder counts for the 3 spellings; (5) EXPECTED_MOVES holds none of the 8. Main messages at FINAL_OK.
- 10:55 EVTGDEL_2 built at ff2ecc2124 (7 rows proven, 21 leafeq, 4 hdr-differ = kit rows). Added RELABEL.tsv (tracker said standin->catalog_standin).
  FINAL_OK refresh22 at ffa7d5de61. Binder sizing (current-sha): ??_7CEventBase@@6B@ 0124f2c4 = 7 kit rows + 00811ec0/ef0 (EVTCTOR_1); ??_GCEventBase@@ = 00811ec0/ef0 selves;
  ??1CEventBase@@ none. 01231710: the 8 FireCDispatcher rows. So "no 0124f2c4 binder" holds only after EVTCTOR_1 (tell main).
- 11:00 EVTGDEL_2 GATES_PASS at 707691a232 (rebuilt with RELABEL; META sizing note fixed, regated). Reported to main. Clear its 7 LF1.txt lines when landed.
  NEXT: wait for main "EVTGDEL_2 landed" -> EVTCTOR_1 re-gate unchanged (chain $S/p9_lf12/c1.sh; NOTE gate_kits waits on refresh19 only) -> GETEVENT_2 (.inl text to main first).
- 11:05 EVTGDEL_2 LANDED 17458c1aa1, LF1 lines cleared (bak2). EVTCTOR_1 re-gate chain c1.sh -> p9_lf13/c1.log
- 11:15 EVTCTOR_1 GATES_PASS at 74ca15ec99 (re-gate unchanged), reported. Clear its 4 LF1 lines when landed. NEXT: GETEVENT_2 .inl design.
- 11:25 EVTCTOR_1 LANDED ba8624c70a; LF1 lines cleared (bak3). GETEVENT_2: found existing CTCEntityEvents.h GETEVENT_BODY opt-in (landed body-visible noinline, 6 rows use it). Probing 47a0 with nested _TYPED opt-in (static_cast<E*>, PDB ??$?R..PAVCEventHitBy) + HitBase.h CANONICAL_BASE + EventFilters FRAME_FILTERS_INLINE; drafts in p9_lf13/gev2 (proot p9_lf10/proot edited).

## RESUME POINT (LF13 hand-back, ~11:40)
Landed: LF12_EVTGDEL_2 (17458c1aa1), LF12_EVTCTOR_1 (ba8624c70a); their LF1.txt lines cleared (backups p9_lf13/LF1.inflight.bak*).
LF1.txt (mine) still holds 008d47a0 / 008d4840 tagged LF12_GETEVENT_2 (add 008d0fb0 before staging it).
Follow-up named to main: 8 FireCDispatcher rows (00da29b0 00dca660 00de8300 00e39100 00ea7610 00ec52f0 00ed9960 00ef8cc0) bind ??_7CEventBase@@6B@ at 01231710
  (RTTI CBaseClass) through row-local struct CEventBase: a separate collision kit (different class).
1. LF12_GETEVENT_2: proposal sent to main (NO new .inl: reuse CTCEntityEvents.h's landed FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_BODY, plus 3 default-off opt-ins:
   GETEVENT_BODY_TYPED (filter(static_cast<E*>(event.Get())), PDB ??$?RPAVCEventHitBy@..CFilter_Bind2/3 instantiations), HitBase.h CEVENTHITBASE_CANONICAL_BASE,
   EventFilters.h NENTITYEVENTS_FRAME_FILTERS_INLINE). Patches $S/p9_lf3/hdr/LF13_{CTCEntityEvents,NEntityEvents_CEventHitBase,NEntityEvents_EventFilters}.patch
   (need explanatory comments added; assert pins not affected: no lines moved before asserts? CHECK 4b).
   Probes $S/p9_lf13/gev2/src/008d47a0.cpp and 008d4840.cpp: both RELOCATION_MATCH (proot $S/p9_lf10/proot has the edits; mkproot.sh resets it).
   Defines needed: CTCBASE DEF_CLASS_BASE CCLASS BASE_OBJECT CINTELLIGENTPOINTER C3DVECTOR STLP_LIST STLP_LIST_REVERSE CTCENTITYEVENTS GETEVENT_BODY(_TYPED)
   CEVENTHITBASE_CANONICAL_BASE CEVENTHITBY_TYPE FRAME_FILTERS(_INLINE) CTHING (+SCRIPTNAME_FILTER CCHARSTRING fable_string.h for 4840); includes ETCInterfaceType.h, CThing.h.
   TODO: wait main's ruling; port caller 008d0fb0 (MsgIsHitBy, flattened local models; LF12 sources p9_lf12/gev1/src/008d0fb0.cpp) onto retail CTCEntityEvents +
   GETEVENT_BODY so its leaf matches (frame 0x20); row sources need full comment headers (Leaf/Retail/Name PDB set); KIT 47a0/4840 X_self to
   ??$GetEvent@..@CTCEntityEvents@@ spellings, 0fb0 caller retype; COMDAT list v HEAD; 8 pilot conditions (STATE_LF12 'main GO for LF12_GETEVENT_2').
   GOTCHA: #error in a header makes Wine cl.exe spin forever (try.sh/clerr.sh time out) - define FABLE_RETAIL_DEF_CLASS_BASE etc.
2. Anonymous-namespace six: proposal only (not started).
3. Rest of group 1 family by family (held list in the prompt).
