# STATE_LF10: link-first producer, group 1 (collisions), all addresses. Successor of LF9 (handback 07:20, 2026-12-20).
S=$S. Predecessors: $S/p9_lf9/STATE_LF9.md (07:20 RESUME POINT), STATE_LF8/LF7/LF5.
## Setup
- Env: $S/p9_lf9_1.env / _3.env then export FABLE_KIT_PREFIX=LF10_ HPORT_KIT_PREFIX=LF10_. INFLIGHT=$S/p7_inflight/LF1.txt. Tools $S/p9_lf7/tools, lock $S/p9_lf5/tools/lf5lock.sh.
- Worktree $S/wt_lf3 (= wt_p3_root) still holds LF8_EVTGDEL_1's stage (uncommitted edits + pending dir); kit is queued (de42f91b22), not landed yet.
- Queued, not landed at fff1d53b3d: LF7_CTORHOME_1 (209ac6460a), LF7_MAKEONE_2 (1853edf8ad), LF8_EVTGDEL_1 (de42f91b22). Clear their LF1.txt lines when the `land:` (non-queue) commit appears.
## Item 1: NEntityEvents event-header kit (survey done, proposal sent to main, waiting)
- Header facts at fff1d53b3d: only engine/NEntityEvents_CEventKicked.h defines an unguarded 2-slot CEventBase. _CEventFilter_None.h and _EventFilters.h only forward-declare it.
  HitBase.h's default (#else) branch defines an unguarded CEventBase too (44 includers, out of scope).
- Includers: CreatureCharging.h 5, Kicked.h 7 (6 rows + PerformedSpecialAbility.h), ApologyReceived.h 1 (007b3120), ShotStruck.h 1 (007c1000).
- PDB layouts: CEventMoralityChanged 12 (ChangedBy +8), CEventReceivedItemInInventory 12 (ItemDefIndex +8); the 4 others not in egor layouts (8 bytes, no members).
- Optimize forms: size homes 0057f36f / 005c0754 (callers 0057c2e6 size); speed homes 0085a7b0/d0 (caller 00859d80 speed), 00864e00 (caller 008643a0 speed), 0087dd70, 007b3e50, 007c28a0.
## 07:45 main approved the plan (order: 6 new headers committed alone by main, then LF10_EVTBASE_1 on that commit after EVTGDEL_1 lands)
- Conditions: 4b "kit rows only" for ApologyReceived/ShotStruck/Kicked (Kicked: 6 non-kit includers 0 differ); leafeq/OBJEQ every row; callers' ??_G/??_7 comdat_cmp IDENTICAL;
  6b no differing definer of any derived ??_G or ??_7CEventBase@NEntityEvents@@6B@ (name any left); check 0087fea0 PDB sets (done: ??_G/??_E CEventKicked present in PDB name sets);
  size-includer restated optimize pragmas = "Fidelity: row device, not retail" citing LF2_CHARGING_1; moves: self respells agree_pdb, rest 0.
- Headers written: $S/p9_lf10/hdr/engine/NEntityEvents_{CEventMoralityChanged,CEventAttackedWithMeleeWeaponWithoutHittingAnything,
  CEventAttackedWithBareHandsWithoutHittingAnything,CEventAttackedWithFlourishWithoutHittingAnything,CEventHeroHasBeenSpokenToByVillagers,CEventReceivedItemInInventory}.h
  (generator p9_lf10/gen_hdr.py). Compile-checked in p9_lf10/proot (fff1d53b3d + these): derived ??_G speed form, ??_GCEventBase size form. Sent to main.
- FOLLOW-UP (own): engine/NEntityEvents_CEventHitBase.h default (#else) branch defines an unguarded CEventBase (44 includers; slot order wrong under VSLOTS+VSLOTS3).
- FOLLOW-UP: more local event models emit derived vtables: 005be028 (ReceivedItemInInventory, `virtual void v00()` model), 0087cb10 (Flourish, local CEventBase with Data),
  008d4d90 (GetEvent Flourish), 008d3af0 (MsgOnMoralityChanged). Candidates for the same headers (next kit).
- Tools: $S/p9_lf10/tools (LF9 copies, paths -> p9_lf10), env $S/p9_lf10_{1,3}.env.
- 07:55 main committed the 6 headers as 5fe717beb6 (unchanged). Build LF10_EVTBASE_1 on it once main says LF8_EVTGDEL_1 has landed.
  Follow-up kit after EVTBASE_1: local-model rows 005be028, 0087cb10, 008d4d90, 008d3af0 onto the new headers.
## HELD_PERSISTVEC_3 (survey at fff1d53b3d)
- Drop 006c9de0 / 007b5310 (their erase callees are ?erase@CRetailVector_pod8, which is held). Kit = 6 callers (0057f754 00580159 006d3810 006d4180 0074cda0 0074cdd0)
  + 6 callee respells (0057f78f 00580194 006d3880 006d41f0 00a3e0d0 00a3e180). Every target spelling is in Ego_r + FableWin.
- 006d41f0 = a heavy local-model row (namespace N006d41f0, local CCharString), so its respell is a hand port. 005cbe9d binds 0x006D41F0 as ?Apply@TransferHelper (check).
- 08:30 kit LF10_PERSISTVEC_3 (dir $S/p9_lf3/kits/LF10_PERSISTVEC_3, sources $S/p9_lf10/pv3): 12 X_self rows (6 callers + 6 callees) + 2 HAND_ADD owners 005cbe9d/005cbeba
  (TransferHelper::Apply stand-ins -> CPersistTraits<CDefIndex> local + the PDB callee spellings). All 14 RELOCATION_MATCH by try.sh; the selves were checked with llvm-nm.
  Inflight: the 14 PV3 + the 18 EVTBASE addresses added to LF1.txt (backup p9_lf10/LF1.inflight.bak). The build runs as chain c1 (p9_lf10/c1.log; it resets wt_lf3, dropping EVTGDEL's stale stage).
  Next: check LEFT and the moves, then gate (cd p9_lf7; lf5lock bash tools/gate_kits.sh 3 LF10_PERSISTVEC_3).
- 08:50 PV3 built (14 rows, 12 moves to agree_pdb, LEFT 0, RESERVED_OK). Gate chain c2 started 06:38 (p9_lf10/c2.log).
- LF10_EVTBASE_1 prepared (not built): kit dir $S/p9_lf3/kits/LF10_EVTBASE_1 (KIT 6 X_self, HAND_ADD identity/vtable lines, HDRS 3 patches $S/p9_lf3/hdr/LF10_*.patch),
  sources $S/p9_lf10/evb/src (12 rows). try.sh on 5fe717beb6+patches: all 12 RELOCATION_MATCH. The 3 callers also drop pre-existing NEQ ??_GCEventBase copies.
  0057c2e6: `#pragma optimize("", on)` before the canonical include (y-off frame made its ??_GCEventBase 32 B), then restates y off / s on (row devices, commented).
  008643a0: EVENT_TYPE_0x12 -> EVENT_HERO_HAS_BEEN_SPOKEN_TO_BY_VILLAGERS (engine/NEntityEvents_EEventType.h, 18).
  Build only after main says EVTGDEL_1 (+ MAKEONE_2) have landed; re-check the HAND_ADD MakeOne lines against HEAD then.
- Pre-existing NEQ found (not this kit): 008643a0 strong copy of ??$GetSubDef@VCEntitySoundDef@@ (0x0065F604); 0057c2e6 pick-any LowerBound (0x0040F020);
  00580194 strong copy of 0x00403FF0's ?TransferIn@?$CPersistTraits@_N@@ (pointer spelling).
- 09:10 PV3 gate stop 1: regrade 12/14 (tests of 0057f78f / 006d3880 call the row with the old spelling -> LINK_FAIL). Tests ported (src/*_test.cpp). Chain c3 = rebuild + regate.
- Advisor checks done: the callers' ??_G / ??_7 match the homes (cmp.sh / vtcmp.py in p9_lf10). 0057c2e6 needed `s` before the derived include and `y off` after it
  (with y off first its ??_GCEventMoralityChanged had a frame, DIFF). Kicked / BareHands / Melee ??_G: FableWin ??_E + Ego_d ??_G (2 sets).
  007c28a0's MakeOne HAND line fixed to ?MakeOne@?A0x00000000@@YAPAXAAVC3DVector@@@Z. The HEAD NEQs of PV3's 0057f78f / 00580194 are confirmed pre-existing.
- REMAINING ??_7CEventBase@NEntityEvents@@6B@ differing definers (source-derived, for main + EVTBASE README): about 125 rows define a local CEventBase. The ones that
  construct an event (so emit the vtable): 00669360 00694020 006957e0 007be0f9 007cce20 00811c30 0083c690 0083cc10 00845040 00845900 00846660 00847470 0084b150 0087cb10
  0087ecb0 008954a0 0089a390 008ab810 008ab8a0 008ab930 008bfe80 00915720, plus the default-path Kicked.h includers (0087f3a0, ...) and the HitBase / ExpressionPerformedTo variants.
- 0x0049CF80 survey (item 4): HEAD row = local model with a strong out-of-line copy ctor. Pick-any copies of ??0CRightHandedSet@@QAE@ABV0@@Z come from the header opt-in
  FABLE_RETAIL_PREDICTIVE_RHS_COPY_PASS26 (rows 007bd527 00787ae0) and from local inline models (00835fd0 00870b30 006e11f0 007f18b0 007fd430 00779000 0077bd70
  00778e70 006dffb0 0049d380 00550a70 007e8870 007dccb0 007de030), all against the strong home, so LNK2005. Plan: a rule 3 pick-any home at 0x0049CF80
  (inline + address-of scaffolding; retail calls it out of line 20x and inlines it in 0x00778210). Compare each copy (comdat_cmp) first.
- 09:50 LF7_CTORHOME_1 landed (34b72b55f3): its 4 LF1.txt lines cleared (backup LF1.inflight.bak2).
- 10:40 main: census refresh FINAL_OK db00df9013 at 07:51. Killed my slow c3 gate (6b, about 5,200 candidate compiles); regate = chain c4.
- 11:00 LF10_PERSISTVEC_3 GATES_PASS at d1aebb273d (c4, 442 s), reported to main. Keep its 14 LF1.txt lines until it lands.
- NEXT: (a) EVTBASE_1 build + gate once main says EVTGDEL_1 landed (kit dir ready; first sync the kit sources of 005c0754 / 00864e00 / 0087dd70 against landed HEAD);
  (b) 0x0049CF80 rule 3 home survey (compile the copies, comdat_cmp); (c) the follow-up event kit (005be028 0087cb10 008d4d90 008d3af0); (d) family C EQ_FLAT pilot (low).
- 11:10 PV3 queued af8d3b3067. FOLLOW-UP (main): port 0x006D41F0 onto engine/CPersistTraits.h (PAIR_CCHARSTRING_LONG) in a later kit. EVTGDEL_1 is about 10 kits behind SPLINE_1.
- 11:30 LF10_RHSCOPY_1 (0x0049CF80 rule 3 pick-any home, construction scaffold, no inline_depth; leaf MATCH; 12 copies SAME by cmp.sh) build+gate chain c5.
- 11:45 EVTFOLLOW sources ready ($S/p9_lf10/evf/src -> kits/LF10_EVTFOLLOW_1/src): 005be028 (size; the placeholder v00 / novtable model replaced by
  the ReceivedItemInInventory header) and 0087cb10 (the Flourish header). Both RELOCATION_MATCH; ??_G / ??_7 copies SAME as the EVTBASE homes. KIT / META not written yet.
  Build after EVTBASE_1 (main's order). 008d3af0 defines no event symbols (refs only), so it is not needed. 008d4d90 is its own family: the self
  ??$GetEvent@...@CTCEntityEventsMethods@@... is a made-up class scope (PDB: ...@CTCEntityEvents@@, Ego_r 0x0090BA90 / FableWin 0x02B07C50). The
  GetEvent rows 008d45a0..008d4f80 (about 15) all have local models: a later family kit on engine/CTCEntityEvents_GetEvent.inl.
- 12:10 RHSCOPY_1 6b stop: 0x007BD2D1's copy DIFFERENT (frame pointer, 46 v 43; retail calls the home). Added R4b: CRightHandedSet.h opt-in FABLE_RETAIL_CRIGHTHANDEDSET_CALLED_COPY (patch hdr/LF10_CRightHandedSet.patch) + row 007bd2d1 (R4B.tsv), built with LF6's private respell_batch (RB_OVERRIDE) via p9_lf10/tools/build_kits.sh + mk_lf10.sh. Chain c6.
- 12:20 RHSCOPY_1 regrade stop: 007bd2d1's test linked the row's own copy constructor; the test now stubs ??0CRightHandedSet (alternatename). Chain c6 rerun.
- 12:40 EVTGDEL_1 landed 42af63e641; its 3 LF1.txt lines retagged LF10_EVTBASE_1 (EVTBASE still edits them). Chain c7 = build + gate EVTBASE_1 (queued behind c6 on lf5lock).
- 12:50 RHSCOPY_1 GATES_PASS at 151bb00e6d, reported (needs main review: construction-scaffold form + R4b).
- 13:00 RHSCOPY_1 queued by main (kit 1 of 3 of the construction-scaffold form). After it lands: 0x00778210 push_back 1-row kit (LF6 saved at p9_lf6/held/STLPUSH_1_00778210). EVTBASE_1 first stop: OBJEQ_RENAME FAIL on 005c0754 / 00864e00 / 0087dd70 + 6 residual binders (??_GCEventBase@@ text in those rows' comments).
- 13:05 EVTBASE: the 3 EVTGDEL rows' objects differ only in COMDAT section order (objeq_rename is strict); they are now KIT X_self lines with their landed spelling (leafeq proof). Chain c7 rerun.
- 13:15 kit dir LF10_STLPUSH_3 prepared (0x00778210, from LF6's held save; POST_BUILD appends ORACLE_EDITS.in). Build after RHSCOPY_1 lands; add 00778210 to LF1.txt then (check LF2.txt pause first).
- 13:25 EVTBASE stop 2: no census cache at HEAD for 005c0754 / 00864e00 / 0087dd70 (just landed). Asked main for a priority census pass (plus 00859d80). Then rerun c7.sh.
- 13:40 census current for the 3 EVTGDEL rows + 00859d80 (03136995d4). c7 rerun.
- 13:50 0x00900000-0x00BFFFFF handed to account B (B_LIST, 1f8343bef7; in hp_samples/active.txt). In flight there: PV3's 00a3e0d0 / 00a3e180 (queued af8d3b3067), named in hand-back. No new work in that range.
- 14:00 EVTBASE_1 GATES_PASS, reported. Next: EVTFOLLOW_1 build + gate.
- 14:05 EVTFOLLOW_1 build + gate chain c8 (2 rows; inflight added).
- 14:10 EVTFOLLOW_1 GATES_PASS. PV3 landed (30fa5930da): its 14 LF1.txt lines cleared (backup bak4). EVTBASE_1 queued 56a5b716bf, RHSCOPY_1 queued 4544d96d51.
- FAMILY for the successor: CTCEntityEvents::GetEvent rows whose self has the made-up class scope CTCEntityEventsMethods (PDB ...@CTCEntityEvents@@QBE...): 008d47a0 008d4840 008d48f0 008d49b0 008d4a90 008d4b50 008d4c10 008d4cd0 008d4d90 008d4e30 008d4ed0 0095c680 0095c720 00970190. Port them onto engine/CTCEntityEvents.h + CTCEntityEvents_GetEvent.inl (21 sibling rows already define the PDB scope). Check B's range (0x009-0x00B) first.
- 14:40 GETEVENT family: 11 rows re-scoped to CTCEntityEvents (macro-rename form as 0x008AF020); all RELOCATION_MATCH. Only 5 then match a PDB spelling exactly (47a0 4840 4cd0 4d90 4ed0) -> kit LF10_GETEVENT_1 (chain c9). The other 6 have anonymous-namespace filter types (struct U v PDB class V, per-unit anon hash): held for a decision. Sources in p9_lf10/gev/src.
- 14:55 GETEVENT_1 stop: the macro-rename form adds a local class named CTCEntityEvents (header policy SHARED_HEADER_AVAILABLE). New form: the header's FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_DECL + the member defined on the header's class; all 11 RELOCATION_MATCH. Kit = 5 rows; c9 rerun.
- 15:05 GETEVENT_1 tracker stop: 5 moves split_unknown -> split_fixable (manifest name 'GetEvent' is bare; the siblings' manifest names vary). Added MOVES_ADD.tsv; regate c10.
- 15:15 GETEVENT_1 GATES_PASS d4d506aeea, reported (asked main about MANIFEST_RELABEL vs the split_fixable moves, and about the 6 anon-namespace rows).
## 15:20 RESUME POINT (LF10 hand-back)
Env: source $S/p9_lf10_3.env (FABLE_KIT_PREFIX=LF10_). Tools: $S/p9_lf10/tools (try.sh, clerr.sh, mkproot.sh = LF9 copies; build_kits.sh + mk_lf10.sh = LF5's with
RB_OVERRIDE and R4B.tsv support), cmp.sh (function COMDAT compare), vtcmp.py (data COMDAT compare). Gate: cd $S/p9_lf7; bash $S/p9_lf5/tools/lf5lock.sh bash tools/gate_kits.sh 3 <KIT>.
Build: cd $S/p9_lf3; bash $S/p9_lf5/tools/lf5lock.sh bash $S/p9_lf10/tools/build_kits.sh 3 <KIT> (set RB_OVERRIDE=$S/p9_lf6/lt/naming_batch/respell_batch.py for R4b kits).
Kits passed (all reported):
- LF10_PERSISTVEC_3: LANDED 30fa5930da (LF1.txt cleared).
- LF10_RHSCOPY_1: queued 4544d96d51 (0049cf80, 007bd2d1). LF1.txt lines tagged LF10_RHSCOPY_1: clear when landed.
- LF10_EVTBASE_1: queued 56a5b716bf (13 row objects: 007c1000 joined via 4b, see 15:30). Regate with the pinned assert = chain c7; send main the new pass so it can swap the queued kit (if not landed). LF1.txt: the 18 bare EVTBASE addresses (0057f36f ... 0072cf40, includers too) + 3 tagged LF10_EVTBASE_1: clear when landed.
- LF10_EVTFOLLOW_1: queued e3b693e683 (005be028, 0087cb10; tagged).
- LF10_GETEVENT_1: GATES_PASS d4d506aeea but asked main to HOLD it: the callers still bind made-up spellings (reloc_bindings: 008d0fb0 -> 008d47a0 / 008d4840
  ?GetEvent@CTCEntityEventsNative@@; 008d15b0 -> 008d4cd0 ?GetEvent_008d4cd0@EntityEventsMethods@@; 008d16d0 -> 008d4d90 ?GetFlourishEvent@EntityEventsMethods@@;
  008d1890 -> 008d4ed0 ?GetEvent@EntityEventsMethods@@). That is the real cause of split_fixable. NEXT: add those 4 callers as caller-retype owners (HAND lines old -> PDB
  spelling, row edits to call CTCEntityEvents::GetEvent through the header's GETEVENT_DECL opt-in), drop MOVES_ADD, rebuild + regate.
Next, in order:
1. LF10_STLPUSH_3 (0x00778210): kit dir ready (p9_lf3/kits/LF10_STLPUSH_3, POST_BUILD appends ORACLE_EDITS.in). Build + gate once RHSCOPY_1 has LANDED; add 00778210 to LF1.txt first.
2. GetEvent anon-namespace six (008d48f0 008d49b0 008d4a90 008d4b50 008d4c10 008d4e30): sources ready (p9_lf10/gev/src, all RELOCATION_MATCH). One attempt only, NOT held:
   next try struct -> class on the CEventFilter_* types (PDB V), and check whether the HAND maps' ?A0x00000000 normalising covers the per-unit hash. Their callers may bind made-up spellings too (check reloc_bindings).
3. Ctor rows 0x00811190 / 0x008111F0 (KilledCreature / PSA) onto the shared headers: a separate proposal to main (home question for 0x00811EC0 / 0x00811EF0, the last 2 ??_GCEventBase@@ definers).
4. Follow-ups: port 0x006D41F0 onto CPersistTraits.h (main's list); the ~22 local-model ??_7CEventBase emitters (list above, 22 rows); the Kicked.h default includers; HitBase.h default branch;
   PV3 pre-existing NEQs (00580194 strong ?TransferIn@?$CPersistTraits@_N@@; 008643a0 strong GetSubDef; LowerBound 0x0040F020 pick-any NEQ copies in 0057c2e6 / 005be028).
5. Family C EQ_FLAT one-row pilot (low; not started). Rest of group 1. Held (unchanged): Compare family A, 0x00787F29, erase@CRetailVector_pod8 (blocks 006c9de0 / 007b5310).
Do NOT start work in 0x00900000-0x00BFFFFF (account B).
- 15:30 EVTBASE_1: a 13th row (007c1000) joined through 4b because ShotStruck.h's unpinned FABLE_STATIC_ASSERT moved down a line under the opt-in. Pinned it (FABLE_STATIC_ASSERT_AT(11, ...)) in hdr/LF10_NEntityEvents_CEventShotStruck.patch; rebuild + regate c7 (main must swap the queued kit).
## 15:40 main's rulings (for the successor)
- EVTBASE_1 and GETEVENT_1 are pulled from the landing queue (neither landed). Send main the c7 EVTBASE_1 GATES_PASS (pinned ShotStruck assert); main re-ships it in place of 56a5b716bf.
- EVTFOLLOW_1 stays queued after RHSCOPY_1: confirmed independent of EVTBASE_1.
- GETEVENT_1 extension APPROVED: add callers 008d0fb0, 008d15b0, 008d16d0, 008d1890 as caller-retype owners (HAND lines: their made-up spelling -> the PDB ??$GetEvent@...@CTCEntityEvents@@
  spelling at the target; row edits to call CTCEntityEvents::GetEvent via FABLE_RETAIL_CTCENTITYEVENTS_GETEVENT_DECL), DROP MOVES_ADD.tsv, rebuild + regate. The relabel question is dropped.
- The six anon-namespace GetEvent rows (ruling now in EXTRA_RULES): ?A0x is compared hash-stripped (2026-11-20 rule); struct v class (U v V) is a real misspelling, so fix to `class`
  (CEventFilter_* declarations in 008d48f0 008d49b0 008d4a90 008d4b50 008d4c10 008d4e30). They may land as their own kit or inside the extended GETEVENT kit. Check their callers' bindings too.
- 15:50 EVTBASE_1 re-gated GATES_PASS at a3985a23ba (12 row objects; 4b 3 differ, kit rows only). README notes the pinned assert.
