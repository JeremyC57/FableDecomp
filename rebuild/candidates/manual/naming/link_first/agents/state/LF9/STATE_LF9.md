# STATE_LF9: link-first producer, group 1 (collisions), all addresses. Successor of LF8 (handback 05:10, 2026-12-20).
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad. Predecessors: $S/p9_lf8/STATE_LF8.md (05:10 RESUME POINT + 05:15), $S/p9_lf7/STATE_LF7.md, $S/p9_lf5/STATE_LF5.md.
## Setup (05:15)
- Env: $S/p9_lf9_1.env / $S/p9_lf9_3.env (= LF7 envs with FABLE_KIT_PREFIX=LF9_ HPORT_KIT_PREFIX=LF9_). INFLIGHT=$S/p7_inflight/LF1.txt.
- Tools: $S/p9_lf7/tools (try.sh ignores // Flags: -> pass flags to one.py), lock $S/p9_lf5/tools/lf5lock.sh. LF8 work dir evt = $S/p9_lf8/evt.
- Inherited detached chain: c9 = regate LF7_CTORHOME_1 (log $S/p9_lf8/c9.log), started 05:10 by LF8.
## Queue additions from main
- (05:25, low priority, after CTORHOME_1 / EVTGDEL_1 / MAKEONE_2) 0x0049CF80 ??0CRightHandedSet@@QAE@ABV0@@Z strong out-of-line user copy ctor; retail
  0x00778210 (vector<CTCShop::GoodsPlace>::push_back) copies inline member by member (0x0077821C..0x00778252) -> retail copy ctor implicit/inline. Candidate home
  (implicit-copy-ctor or pick-any form, owner 2026-12-19 implicit-form ruling). First check 0x0049CF80 is not referenced out of line (calls/data). Home change:
  main reviews before shipping. LF6's saved row: $S/p9_lf6/held/STLPUSH_1_00778210.
## 05:35
- Cleared LF5_MAKEONE_1 lines from LF1.txt (landed 6e64a8d31c; backup p9_lf9/LF1.inflight.bak).
- c9 (LF8) stopped step 6: vtgate2 owner 00ce1200 differs (same 4-table verdict as 00ce1110). Added vt_00ce1200.expected + VT_ACCEPT line (POST_BUILD.sh updated).
  RETAIL_LONGER reading: retail CSpawnedFuncBase table 0x012C2F9C has 7 slots; next dword 0x012C2FB8 = slot 0 (0x00CDDBA0) of the adjacent no-RTTI
  ??_7CGlobal_TeleportToHeroGuildScript@NScript@@6B@ (reloc_bindings) -> benign. Regate = chain c1 (p9_lf9/c1.log).
- c2 (p9_lf9/c2.log, waits for c1): build + gate LF7_MAKEONE_2 (sources checked against 3e06f98004: only the anon-namespace edits / test edits).
- EVTGDEL 007b3e50: cl hang is in engine/NEntityEvents_CEventApologyReceived.h alone (b/a1.cpp, rc 124 at 90 s); bisecting (p9_lf9/evt/b/bis.log).
## 06:00
- LF7_CTORHOME_1 GATES_PASS at e35e15aea0 (c1), reported to main (VT_ACCEPT RETAIL_LONGER benign reading). Keep its LF1.txt lines until landed.
- CTORHOME_1 queued by main 209ac6460a (RETAIL_LONGER reading accepted; inline_depth(0) scaffold: around the scaffold only, row comment, ask main before reuse). Do NOT run $S/kitcheck.sh (fetches in /home/user/FableDecomp).
- c2 = build+gate LF7_MAKEONE_2 (fixed stale "8 after LF5_MAKEONE_1" -> 19, META link: ?MakeOne@@YAPAXXZ definers reduced, not cleared).
- LF8_EVTGDEL_1 (kit dir p9_lf3/kits/LF8_EVTGDEL_1, renamed from my LF9_ draft; inflight lines added) = 8 rows: 0057f36f 005c0754 007b3e50 0085a7b0
  0085a7d0 00864e00 0087dd70 (+canonical CreatureCharging base) and 007c28a0 ShotStruck (HitBase COLLISION branch + row-text optimize("s") region around the
  HitBase include: without it ??_GCEventBase copy NEQ 31v29, measured s4). All RELOCATION_MATCH, no WARN. c3 = BUILD ONLY (c3.sh exits before gate):
  inspect LEFT lines, EXPECTED_MOVES (7+1 -> agree_pdb expected), then gate by hand (gate_kits.sh 3 LF8_EVTGDEL_1 under lf5lock).
  007b3e50 hang cause: engine/CDefPointer.h #error without FABLE_RETAIL_DEF_CLASS_BASE -> VC7.1 under Wine hangs instead of exiting (bisect evt/b).
  Names: all 11 derived ??_G/??_E are in 2 PDB sets (incl. MoralityChanged Ego_r 0x00572708 / FableWin 0x01E63F85, ShotStruck Ego_r 0x00518C40 / FableWin
  0x027020E0) -> agree_pdb, no descriptive lines (deviation from main's spec: tell main).
  Out of kit: 0087fea0 Kicked, 00811ef0 PSA (Kicked.h 2-slot CEventBase; main's header follow-up). FINDING: LF8's 00811ef0 RELOCATION_MATCH was false
  (WARN leaf matches no symbol; graded the largest function). 00811ec0 KilledCreature: no TU-local construct emits ??_7CEventKilledCreature (ctor out of line
  at 0x00811190, implicit dtor never stores its own vptr): attempts k1 in-place dtor, k2 helper at optimize off, k3 virtual call after dtor -> all leaf absent.
  Retail's copy comes from the ctor's unit -> proper fix is the 0x00811190 ctor row on the shared header (same for PSA / 0x008111F0). Proposed to main.
- 06:10 main rulings on EVTGDEL_1: 007c28a0 row device accepted (README cites LF2_CHARGING_1, lists changed COMDATs: ??_GCEventBase + ??0CEventBase, pk_all 0 NEQ; in META);
  all 8 agree_pdb, no descriptive. FOLLOW-UP (send main a proposal later): ctor rows 0x00811190 (KilledCreature) / 0x008111F0 (PSA) onto the shared headers so their
  objects emit ??_GCEventKilledCreature / ??_GCEventPerformedSpecialAbility (home question for 0x00811EC0 / 0x00811EF0). A leaf-fallback WARN is never a pass.
- 0x0049CF80 lead (survey only): retail calls 0x0049CF80 out of line 20x (0x005D8F0A..0x005D8FBA x12 = 0x005D8EF0's row, 0x007BD3EC/59E/626/6C9, 0x00832A57,
  0x008715CF/168D, 0x00871C3A); no absolute (data) refs. So it is the out-of-line pick-any COMDAT of an inline (implicit) copy ctor that 0x00778210 inlined:
  home form must stay callable (pick-any home that callers bind), not a thin/removed one. Not started.
- 06:20 LF7_MAKEONE_2 GATES_PASS f0d734b444 (reported; owner link HEAD 47 LNK2005 lines -> 0). EVTGDEL_1: added HAND map ??_7CEventBase@@6B@ ->
  ??_7CEventBase@NEntityEvents@@6B@ (0124f2c4) per row; rebuild proves 8 rows + 8 agree_pdb moves but 8 LEFT = residual text hit in the 0057a502 row comment
  (no census pair: stale since MAKEONE_1). Asked main for a census refresh of 0057a502; then rerun c3.sh (build only), check LEFT 0, gate
  (cd p9_lf7; lf5lock bash tools/gate_kits.sh 3 LF8_EVTGDEL_1).
## HELD_PERSISTVEC_3 survey (06:30, not started; plan for the successor)
- Kit sources (p9_lf3/kits/HELD_PERSISTVEC_3/src, 8 caller rows) were made at c94bf3563e-era HEAD; diff vs HEAD is 73-83 lines each (the port), re-check before use.
- KIT.tsv lists 13 rows (0049b860 005c0e41 005c20d8 00614000 006d4aa0 landed in PV2) -> trim KIT.tsv to the 8 + the callees.
- HAND_ADD "old" spellings = what the callers reference at HEAD (reloc_bindings binds them AT the callee addresses -> wrong bindings, i.e. the callee self
  differs: link breakers). Callee rows, HEAD self (census) -> PDB target (HAND new; Ego_r+FableWin have the CPersistTraits ones; STLport ones have bindings):
  0057f78f QBEXAAV..AAV..PBVCHeroMarriageInfo -> QAEXAAV..AAV..ABV ; 00580194 QAEXPAV..PAV..PAV -> QAEXAAV..AAV..AAV ;
  006c8610, 007b4e00 _M_fill_insert already PDB/std (no callee edit) ; 006c7fe0, 007b48e0 ?erase@CRetailVector_pod8@@QAEPAUSElement8@@PAU2@0@Z (the 20-definer
  strong collision) -> erase@vector<pair<long,COpinionDeed*>> / vector<CCrimeWaitingForBribe> (already bound by 006c9d50 / 007b5210: those resolve too);
  006d3880 QBE..PBU pair -> QAE..AAU pair ; 006d41f0 local N006d41f0 namespace -> TransferIn@CPersistTraits<pair<CCharString,long>> (also bound by
  005cbe9d as ?Apply@TransferHelper@@ stand-in: check) ; 00a3e0d0 PAV x3 -> AAV x3 ; 00a3e180 PAV,PAV,PBV -> AAV x3 (005cbeba binds ?Apply_00a3e180@TransferHelper@@).
- Each callee edit = signature only (pointer -> reference params, const-ness of this as the PDB spelling says); bytes should not change (same ABI). Rows use local
  models (HEAD form); shared engine/CPersistTraits.h exists -> keep HEAD models unless the header policy gate objects.
- 06:45 gate stop vtgate2 00864e00: slot 3 is its own GetLifeTime 0x00810EA0 (PDB x2) -> local class declares the override; vtgate2 OK on 00864e00 + 0087dd70 by hand. Re-run c3 (log c3d.log).
- 07:00 gate stop 6b: 3 clashes (007b3e50 / 007c28a0 header-inline GetType pick-any vs strong homes 0x007B2910 / 0x007BEB10; 0057f36f differing copy in caller 0x0057C2E6 local model). Trimmed kit to 5 (sources of the 3 in p9_lf9/evt/held2). Regate c3e.log.
- 07:10 2nd 6b stop: 0x00859D80 differing copies of 0085a7b0/0085a7d0 selves (no T3 debt line) -> cut those 2 (held2). Kit = 3 rows (005c0754 00864e00 0087dd70). Regate c3f.log.
## 07:20 RESUME POINT (LF9 handback, context nearly full)
Passed (all reported to main): LF7_CTORHOME_1 (e35e15aea0, queued 209ac6460a), LF7_MAKEONE_2 (f0d734b444), LF8_EVTGDEL_1 3 rows (5b0405ee41; 005c0754 00864e00
0087dd70; 1 OUTSIDE copy in 0x008643A0 for main to read). LF1.txt: clear CTORHOME_1 / MAKEONE_2 / EVTGDEL_1 lines once each lands (also LF7_COMPARE_3,
LF8_COMPARE_B/D/E if landed: check git log).
Open, in order:
1. EVTGDEL follow-up (sources in p9_lf9/evt/held2: 0057f36f 007b3e50 007c28a0 0085a7b0 0085a7d0; generator p9_lf9/evt/gen.py, ShotStruck = held2/007c28a0.cpp):
   - 007b3e50 / 007c28a0: guarded declaration-only GetType opt-in on NEntityEvents_CEventApologyReceived.h / _CEventShotStruck.h (homes 0x007B2910 /
     0x007BEB10 strong NODUPLICATES); then they grade (both RELOCATION_MATCH already).
   - 0057f36f / 0085a7b0 / 0085a7d0 (and 00864e00's outside copy): callers 0x0057C2E6, 0x00859D80, 0x008643A0 have local derived-event models with out-of-line
     virtual dtors -> differing ??_G copies. Proposed to main: one shared NEntityEvents derived-event header + move those callers in one kit.
   - 0087fea0 / 00811ef0: Kicked.h 2-slot CEventBase (main's header follow-up). 00811ec0 / 00811ef0: ctor rows 0x00811190 / 0x008111F0 onto shared headers
     (home question; no TU-local construct emits the derived vtable).
2. HELD_PERSISTVEC_3: survey above (06:30); not started.
3. Compare family C EQ_FLAT one-row pilot (low).
4. 0x0049CF80 RightHandedSet lead (survey above; called out of line 20x -> callable pick-any home form).
5. Rest of group 1, family by family.
