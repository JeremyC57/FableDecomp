# STATE_LF12: link-first producer, group 1 (collisions), outside account B (0x009-0x00B). Successor of LF10 (handback 15:20/15:50, 2026-12-20).
S=$S. Predecessor: $S/p9_lf10/STATE_LF10.md (15:20 RESUME POINT, 15:40 rulings).
## Setup
- Env $S/p9_lf12.env (prefix LF12_, FABLE_P5_WORK=$S/p9_lf12). The build/gate tools still run from LF10's set and keep kit dirs in $S/p9_lf3/kits:
  build: cd $S/p9_lf3; bash $S/p9_lf5/tools/lf5lock.sh bash $S/p9_lf10/tools/build_kits.sh 3 <KIT>  (RB_OVERRIDE=$S/p9_lf6/lt/naming_batch/respell_batch.py for R4b)
  gate:  cd $S/p9_lf7; bash $S/p9_lf5/tools/lf5lock.sh bash tools/gate_kits.sh 3 <KIT>
  compare: $S/p9_lf10/cmp.sh, vtcmp.py; try: $S/p9_lf10/tools/try.sh. Sources/notes of mine: $S/p9_lf12/.
- Queued (not landed at b5769c4182): LF10_RHSCOPY_1, LF10_EVTFOLLOW_1, LF10_EVTBASE_1 (regated f29a73996e). Clear their LF1.txt lines when each lands.
## Log
- 09:41 Setup done. MISTAKE: checked out wt_coord by accident (moved off main's unpushed 9084891ba2); restored at once and told main. Read only via wt_lf3 from now on (or git show origin refs).
- main: keep out of wt_coord entirely (even read-only git). Read via wt_lf3 (git show origin/FullDecomp:...).
- GETEVENT_1 extension: callers 008d15b0 / 008d16d0 / 008d1890 retyped (sources $S/p9_lf12/gev1/src; PDB filter classes in NEntityEvents, shared CFilter_BindN.h,
  GETEVENT_DECL), all RELOCATION_MATCH, U symbol == KIT target. 008d0fb0 DIFFERS (frame 0x24 v 0x20: &event escapes into a bodiless call; HEAD matched via
  same-TU stand-in bodies). Probe p9_lf12/gev1/p0fb0.cpp (visible noinline body) -> RELOCATION_MATCH: cause confirmed. 4 attempts (decl only, per-block event,
  block lookup, explicit key, goto-free) all 0x24.
  Plan (advisor): split. GETEVENT_1 = 4cd0 4d90 4ed0 + callers 15b0 16d0 1890 (no MOVES_ADD). 47a0 / 4840 / 0fb0 wait for a body-visible shared-text form
  (proposal to main). Anon-six callers are 008d1130 / 008d1330 / 008d1440 / 008d17b0 (reloc_bindings), not the four in the ruling; same escape issue expected.
- inflight: added 008d15b0 008d16d0 008d1890 (tag LF10_GETEVENT_1); backup p9_lf12/LF1.inflight.bak.
- 09:51 RHSCOPY_1 landed fc9549c6c2, LF1.txt lines cleared. GETEVENT_1 split kit (3 selves + 3 caller HAND_ADD owners, no MOVES_ADD; prev kit files p9_lf12/getevent1_prev) build+gate chain p9_lf12/g1.sh -> g1.log. 47a0/4840 inflight retagged LF12_GETEVENT_2. Next: STLPUSH_3.
- 09:53 GETEVENT_1 built at 43858621a2 (6 rows, 3 moves matched). Sent main the body-visible design (CTCEntityEvents_GetEventFlat.inl + EventFilters.h opt-in FABLE_RETAIL_NENTITYEVENTS_FRAME_FILTERS_INLINE; kit LF12_GETEVENT_2 = 47a0 4840 0fb0). Probe p9_lf12/flat/47a0_stl.cpp: 47a0 with 4840's STLport walk RELOCATION_MATCH. STLPUSH_3 chain s3.sh queued after g1 (inflight 00778210 added).
- main GO for LF12_GETEVENT_2 (one-kit pilot) with conditions: (1) .inl inert without GETEVENT_DECL (#ifdef wrap, NO #error); send main the .inl text, main commits it alone;
  (2) EventFilters.h has its own unguarded 2-slot CEventBase v HitBase.h PASS26: show both compile in one unit, no new CEventBase model, any ??_7/??_GCEventBase copy vtcmp identical;
  (3) list EVERY COMDAT gained/changed in the 3 objects v HEAD (filters, CCharString, CCountedPointer, walk helpers): identical to home or no home, 6b 0 clashes;
  check CIsEventCreatedAfter::operator() strong out-of-line home (MMSCALL_1 case) before build; (4) caller + homes must share Flags/pragma state at HEAD, else stop;
  (5) README cites PDB set per new class/member; 0x00811100 landed self must equal new spelling or retype it in kit; (6) GetWorldFrame v friend from PDB evidence;
  (7) 4b 0 differ outside kit, pin __LINE__ asserts, B-band differing includer stops; (8) rows from FILES.tsv + Homes: line, first-3 review.
  Anon six: need own proposal on how retail's single-unit ?A0x form is reached.
- 09:56 GETEVENT_1 GATES_PASS at 43858621a2 (6 row objects FILES.tsv, 3 moves split_unknown->agree_pdb), reported. Clear its 6 LF1.txt lines when landed. Ctor-family survey in p9_lf12/ctor (vt evidence: 00811ec0 = slot0 KilledCreature vft 012723a8, 00811ef0 = slot0 PSA vft 012723c0; FableWin 025a9800 ??_G KC / 025a9a50 ??_E PSA + Ego_d ??_E KC / ??_G PSA; all in tc_entity_events.obj).
- main: GETEVENT_1 ship stopped (new local filter models in >1 file). Rework: filters from engine/NEntityEvents_EventFilters.h under default-off opt-in
  (mine: FABLE_RETAIL_NENTITYEVENTS_FRAME_FILTERS + nested _SCRIPTNAME_FILTER; draft p9_lf12/EventFilters.new.h, sources p9_lf12/gev1b/src); 4b 0 differ, pin asserts;
  show no CEventBase vtable/??_G change (EventFilters.h only FORWARD-declares CEventBase: main's "2-slot CEventBase" claim is wrong, say so).
  1890 ported to shared CVectorMap.h (STLport clash with local std::pair) -> RELOCATION_MATCH. 16d0 RELOCATION_MATCH. 15b0 todo.
- main: EVTCTOR_1 GO but only after main says EVTBASE_1 landed; conditions: GetType selves 00811eb0/ee0 must equal emitted spelling; ??_GCEventBase@@ 2->0 definers,
  no residual binder; anon MakeOne; README names differing PASS31 includers; new macro vs PASS31 exclusive by #if order (no #error); name ??1 KC/PSA rows;
  GetSubDef stand-in out of scope (README follow-up); vtgate2 OK 4 objs; FILES.tsv count; Homes: line.
  ORDER: GETEVENT_1 rework -> EVTCTOR_1 -> GETEVENT_2. STLPUSH_3 independent.
- 10:01 STLPUSH_3 GATES_PASS f816076e3f, reported, queued by main. EVTBASE_1 LANDED 93565a2a61: its 21 LF1.txt lines cleared (bak3). Clear STLPUSH_3 00778210 when landed.
- 10:02 GETEVENT_1 rework: EventFilters.h opt-in patch p9_lf3/hdr/LF12_NEntityEvents_EventFilters.patch (FRAME_FILTERS + nested SCRIPTNAME_FILTER), callers from p9_lf12/gev1b/src (15b0/1890 also onto shared CVectorMap.h). COMDAT diff done (p9_lf12/gev1b/*.syms), LowerBound copies SAME v home 004365b0. Chain g1.sh -> g1b.log.
- 10:10 GETEVENT_1 rework GATES_PASS at 4dfbf1738d (6 row objects + EventFilters.h; 4b 20 includers 3 differ kit rows only; ship local-model sim: none). Reported; awaiting re-ship/landing.
- EVTCTOR_1 sources probed at 4dfbf1738d ($S/p9_lf12/ctor/src: 00811ec0 00811ef0 00811190 008111f0; header patch p9_lf3/hdr/LF12_NEntityEvents_CEventKilledCreature.patch,
  new block appended after the PASS31 block (`#if CANONICAL && !PASS31`), assert pinned AT(39); line 14 assert unmoved). All 4 RELOCATION_MATCH.
  ??_G rows' scaffold = anon MakeOne copying through the IMPLICIT copy ctor (the declared ctor is out of line = its own row; an out-of-line ctor call emits no vtable).
  cmp/vtcmp SAME: ctor objs' ??_G/??_7 derived v homes; ??_GCEventBase/??_7CEventBase/??1CEventBase v landed 0087fea0 + 0057a502 objects.
  Global ??_GCEventBase@@UAEPAXI@Z: only these 2 definers (self_symbols), 0 binders in reloc_bindings. GetType selves 00811eb0/ee0 == emitted spelling.
  ~CEventKilledCreature mentioned in 008d3dd0 (MsgGetThingsKilled) - check before README. Pre-existing NEQ HEAD debt: 00811190 GetSubDef stand-in strong (00485815) + CDefPointer dtor; 008111f0 GetDef stand-in strong (005f89f2).
  Build/gate only after main says GETEVENT_1 landed.
- EVTCTOR_1 kit dir prepared (p9_lf3/kits/LF12_EVTCTOR_1: KIT, HAND_ADD identity/vtable lines, HDRS, META, src). Not built.
- 10:10 STLPUSH_3 LANDED 6d7590dd94 (LF1.txt line cleared). GETEVENT_1 queued ce33610904.
- GETEVENT_2 analysis (not started; LAST in order): body needs complete NEntityEvents::CEventBase (GetType slot 1, WorldFrame) + complete CEventHitBy/CEventHitBase
  (StatGetType; derived->base for the ScriptName filter 0x00811100). Plan: canonical CEventBase from CreatureCharging.h (public WorldFrame -> no friend/GetWorldFrame needed);
  HitBase.h needs a CANONICAL_BASE opt-in (skip own CEventBase, include CreatureCharging INLINE_DTOR) like Kicked.h; CEventHitBy.h _TYPE opt-in (StatGetType) exists;
  EventFilters.h nested _INLINE opt-in with operator() bodies (no out-of-line CIsEventCreatedAfter/BeforeOrOn op() home in the symbol map: OK; 0x00811100 ScriptName op() split_fixable).
  .inl = CTCEntityEvents_GetEventFlat.inl wrapped in #ifdef GETEVENT_DECL (no #error), walk = 4840's STLport form (47a0 probe OK).
- 10:10 GETEVENT_1 LANDED d7e8327b7f, STLPUSH_3 landed: LF1.txt cleared (bak4). EVTCTOR_1 inflight added (4), build+gate chain p9_lf12/c1.sh -> c1.log.
- 10:15 EVTCTOR_1 gate STOP at d7e8327b7f: (1) census missing for 8 EVTBASE/EVTGDEL rows (residual comment text of ??_GCEventBase@@) -> asked main for census; (2) step 3d ORPHANS: 7 made-up ??_G stand-in rows define ??_GCEventBase@@ copies: 006a07a0 ItemUsed, 00811d10 HitThing, 0083cf70 Triggered, 0084ae50 ReceivedMoney, 0084afe0 TalkedTo, 0084b0d0 OpenedChest, 0087ff30 KillLocked. Ruling asked; recommended precursor kit LF12_EVTGDEL_2 (4 new headers needed). Surveying meanwhile.
- EVTGDEL_2 survey (p9_lf12/gdel2/head): all 7 same shape: derived CEvent* with CIntelligentPointer<CThing> at +8 (KillLocked: <const CThing>), ??_G = member dtor
  (??1CBaseIntelligentPointer) + CEventBase vtable store -> implicit derived dtor. HEAD rows also define strong made-up Create_/Destroy_CEventBase_Derived_<a> functions.
  Headers: HitThing.h (24 B, 5 bools), Triggered.h (declares out-of-line ~CEventTriggered: wrong for retail; ItemUsed under PASS33 in Triggered.h), KillLocked.h exist;
  ReceivedMoney / TalkedTo / OpenedChest none. Ego_r members: UsedBy, PThingHit+HitEnemy(+16), TriggeredBy, ThingGivingItem+Amount(+16), TalkedToBy, PChest, PKiller.
  Waiting for main's ruling (a/b/c) before building.
- main RULING (a): precursor LF12_EVTGDEL_2 (7 rows), EVTCTOR_1 held then re-gates unchanged. Conditions: size via census cache + link_probe2 (all definers/binders of
  ??_GCEventBase@@UAEPAXI@Z, ??_7CEventBase@@6B@, ??1CEventBase@@) AFTER census refill (main tells); grep rebuild/include for existing ItemUsed/ReceivedMoney/TalkedTo/OpenedChest
  models; new headers -> PDB members on canonical base, send text to main (commits alone); existing headers default-off opt-in, 4b 0 differ outside, B-band stop;
  README PDB set per ??_G/??_E; no row binds CEventBase_Derived_<a> after; slot selves == header decls; anon MakeOne + fidelity comment; read each ??_G body
  (non-trivial -> own kit/hold, no fitting); vtgate2, 6b 0 clashes, FILES.tsv count.
  PDB sets: FableWin ??_G/E for all 7 (ItemUsed creature_action_use.obj, HitThing tc_entity_events, Triggered thing_switch, ReceivedMoney/TalkedTo/OpenedChest creature_action,
  KillLocked combat_action_stealth); Ego_d for 6 (not Triggered -> one PDB).

## RESUME POINT (LF12 hand-back, ~10:40)
Done / landed: LF10_GETEVENT_1 (d7e8327b7f, split form + EventFilters.h FRAME_FILTERS opt-in), LF10_STLPUSH_3 (6d7590dd94); RHSCOPY_1 / EVTBASE_1 landed (lines cleared).
Queued by main (not mine to touch): LF10_EVTFOLLOW_1 (005be028 0087cb10, LF1.txt tagged) - clear when it lands.
LF1.txt now holds (mine): 008d47a0 / 008d4840 tagged LF12_GETEVENT_2; 00811ec0 00811ef0 00811190 008111f0 tagged LF12_EVTCTOR_1; EVTFOLLOW's 2.
ORDER (main): EVTGDEL_2 precursor -> EVTCTOR_1 re-gate (unchanged) -> GETEVENT_2 pilot.
1. LF12_EVTGDEL_2 (main ruling (a), conditions in the "main RULING (a)" line above). Survey done (gdel2 lines above). Probes in $S/p9_lf12/gdel2/src:
   00811d10 HitThing and 0087ff30 KillLocked RELOCATION_MATCH, pk_all clean, with header opt-ins FABLE_RETAIL_CEVENTHITTHING_CANONICAL_BASE /
   FABLE_RETAIL_CEVENTKILLLOCKED_CANONICAL_BASE (patches p9_lf3/hdr/LF12_NEntityEvents_CEvent{HitThing,KillLocked}.patch: replace the HitBase.h include by
   #ifdef canonical (CreatureCharging INLINE_DTOR + class CThing;) #else HitBase.h #endif; HitThing's assert already pinned AT(17); KillLocked has none).
   SCAFFOLD: anon MakeOne copying via the implicit copy ctor + FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_OUTOFLINE (without it the implicit copy emits a NEQ pick-any
   ??0?$CIntelligentPointer@VCThing@@@@QAE@ABV0@@Z, homes 004a9730/006a2ba0). Explicit ~C() harness emits NO derived vtable (tried).
   TODO: Triggered.h canonical opt-in covering CEventTriggered (drop out-of-line ~, declare GetType) AND CEventItemUsed (exists only under PASS33 in Triggered.h);
   pin Triggered.h's unpinned line-40 assert if lines move. New headers (send text to main, he commits alone): NEntityEvents_CEventReceivedMoney.h
   (ThingGivingItem +8 CIntelligentPointer<CThing>, Amount +16 long), _TalkedTo.h (TalkedToBy +8), _OpenedChest.h (PChest +8); ctor signatures from PDB name sets.
   Slot selves checked: GetType rows 006a0790 00811d00 0083cf60 0084ae40 0084afd0 0084b0c0 0087ff10 + KillLocked GetLifeTime 0087ff20 all agree_pdb standard spellings.
   HEAD rows also define strong made-up Create_/Destroy_CEventBase_Derived_<a> + ??_7/??_G CEventBase_Derived_<a>: HAND_ADD old->new lines needed
   (see EVTBASE HAND_ADD form; vtables 0125c820 01272390 01273014 01274210 01274228 01274258 01277ca8).
   SIZING (wait for main's census-done message): grep census cache + $S/link_probe2 for all definers/binders of ??_GCEventBase@@UAEPAXI@Z, ??_7CEventBase@@6B@, ??1CEventBase@@.
2. LF12_EVTCTOR_1: kit dir ready (p9_lf3/kits/LF12_EVTCTOR_1), built once at d7e8327b7f; gate stopped (census + 7 orphans). Re-gate unchanged after EVTGDEL_2 lands
   (chain $S/p9_lf12/c1.sh). Conditions list in the EVTCTOR line above.
3. LF12_GETEVENT_2 pilot: design approved with main's 8 conditions (see lines above); analysis line above (needs HitBase.h canonical opt-in too).
4. Later follow-ups (from LF10, untouched): 0x006D41F0 onto CPersistTraits.h; ~22 local CEventBase emitters; Kicked.h default includers; HitBase.h default branch;
   anon-six GetEvent proposal (?A0x single-unit form); 008d3dd0 local ~CEventKilledCreature model.
- 10:50 EVTGDEL_2 probes: ALL 7 RELOCATION_MATCH, pk_all clean ($S/p9_lf12/gdel2/src; proot has the patched/new headers). CEventBase copies SAME v 0057a502 obj; no old
  spellings left. Triggered.h opt-in drafted (patch p9_lf3/hdr/LF12_NEntityEvents_CEventTriggered.patch; covers CEventItemUsed; line-40 assert pinned AT(40)).
  New headers sent to main for commit: $S/p9_lf12/gdel2/newhdr/NEntityEvents_CEvent{ReceivedMoney,TalkedTo,OpenedChest}.h.
  NEXT for successor: wait for main (census done + headers committed) -> sizing grep -> kit dir p9_lf3/kits/LF12_EVTGDEL_2 (KIT 7 X_self ??_GCEvent<X>@NEntityEvents@@UAEPAXI@Z,
  HAND_ADD: ?Create_/?Destroy_CEventBase_Derived_<a> and ??_7/??_G CEventBase_Derived_<a> -> new; ??_7CEventBase@@6B@ -> ??_7CEventBase@NEntityEvents@@6B@ 0124f2c4;
  ??_7CEventBase_Derived_<a>@@6B@ -> ??_7CEvent<X>@NEntityEvents@@6B@ <vtable>; MakeOne -> ?MakeOne@?A0x00000000@@...), HDRS (3 patches), README PDB sets
  (Triggered one PDB), then build + gate; then EVTCTOR_1 re-gate (c1.sh) unchanged; then GETEVENT_2.
LF12 handed back here (context).
