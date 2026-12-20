# STATE_LF8: link-first producer, group 1 (collisions), all addresses. Successor of LF7 (handback ~04:10, 2026-12-20).
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad. Predecessors: $S/p9_lf7/STATE_LF7.md (04:25 RESUME POINT), $S/p9_lf5/STATE_LF5.md.
## Setup (04:12)
- Env: $S/p9_lf7_1.env / $S/p9_lf7_3.env plus `export FABLE_KIT_PREFIX=LF8_ HPORT_KIT_PREFIX=LF8_` for new kits. INFLIGHT=$S/p7_inflight/LF1.txt.
- Tools: $S/p9_lf7/tools (try.sh pair.sh copies.sh build_kits.sh gate_kits.sh), $S/p9_lf7/portcmp2.py. Lock: $S/p9_lf5/tools/lf5lock.sh. Work dirs p9_lf7/fam*.
## Detached chains inherited from LF7 (logs in $S/p9_lf7)
- c3 (c3.log/c3m.log): COMPARE_2 PASS (queued); rebuild + gate LF5_MAKEONE_1 (running 04:01).
- c4w->c4 (c4.log/c4b.log): build+gate LF7_COMPARE_3. c5w->c5 (c5.log/c5b.log): build+gate LF7_CTORHOME_1.
- 04:20 inflight: cleared landed LF5_CLOTHBONES_1 GATHERPT_1 PERSISTVEC_2 AISTATE_1 PMESHOBJ_1, LF7_COMPARE_1 COMPARE_2 LINKSGL_1 (backup p9_lf8/LF1.inflight.bak). Added LF8_COMPARE_B (6).
## Family B (LF8_COMPARE_B, work dir p9_lf8/famB)
- 6 rows hand-ported: definers 004affa0 004b0030, declarers 004af670 004af740 004b2490 004b3900. Recipe: drop local CCharStringData/CCharString/helper,
  FABLE_RETAIL_CCHARSTRING + FABLE_RETAIL_CBASICSTRING_COMPARE_BODY (+ _NULLSTRING for 004af670), plain `a == b`. COMPARE_BODY makes VC7.1 keep the key block in a
  register across the call (no-write analysis), which the local helpers did by hand. All 6 RELOCATION_MATCH, LEAFEQ PASS, Compare copy IDENTICAL.
- Note: I ran `git fetch` once in wt_coord (refs only, no tree change). Don't repeat; use wt_p3_root / own fetch.
## 04:45 status
- LF7_COMPARE_3 GATES_PASS 22cfb494ee (HAND_ADD for 004b0f10/004b2fe0 added; reported).
- LF5_MAKEONE_1: gate stop step 4 (11 CEventBase rows RELOC_SECOND_TARGET, pre-existing) -> trimmed to 185 rows (cut list + sources in p9_lf8/makeone1_trim; META note). In c6.
- LF7_CTORHOME_1: gate stop step 5 (2 reached unbooked ??_G copies) -> POST_BUILD.sh writes NOHOME_BOOK.tsv (addr:00ce1200, addr:00cdd4a0; both NOHOME_EQ). Regate in c8 (after c7).
- Chains (p9_lf8): c6 = COMPARE_3, MAKEONE_1, LF8_COMPARE_B, LF8_COMPARE_E (build+gate each; logs c6.log, c6_<KIT>.build.log); c7 = LF8_COMPARE_D; c8 = regate CTORHOME_1.
- Family E: 4 declarers in LF8_COMPARE_E (009c7ef0 plain for loop; 00aee1x0 rows graded with /Oa from their // Flags: line -> use one.py extra arg, try.sh ignores flags).
  00787f29 not ported (strong ??8 0x004A93C0 stand-in, size TU, "" vs NullChar in GetPString).
- Family D: LF8_COMPARE_D 6 rows (TEXT_EQ_COMPARE_ZERO + BEARDY_PASS27 + COMPARE_BODY). 00cbf9de: size TU; end-of-TU `#pragma optimize("", on)` makes copies IDENTICAL (p9_lf8/famD/v4) -> ruling asked of main (also would unblock family A).
- Home objects for comdat_cmp: p9_lf7/objs/00411570.home.obj, p9_lf8/homes/004115a0.home.obj.
## 04:50 main rulings
- COMPARE_3 queued d427c01225. CTORHOME_1 booking allowed (PPBASE_1 precedent): checked both booked ??_G copies comdat_cmp IDENTICAL (relocs) to 00ce1200 row / landed 00cdd4a0 -> not gthin. Regate c8.
- MAKEONE_1 trim accepted (185 rows; gate rows.txt had 196). FOLLOW-UP KIT: the 11 CEventBase rows (p9_lf8/makeone1_trim/drop.txt): respell ??_7CEventBase@@6B@ -> ??_7CEventBase@NEntityEvents@@6B@ (0x0124F2C4)
  (+ the MakeOne anon-namespace edit). Their HEAD strict-leaf failure dates from LF2_CHARGING_1 (fb903b57fa bound ??_7CEventBase@@6B@ at 0x01231710).
- Size-TU ruling (a): one-row pilot on 0x00CBF9DE only (end-of-TU `#pragma optimize("", on)` = scaffolding, row comment says so). Conditions: leafeq PASS +
  leaf section alignment unchanged; every retail-homed copy comdat_cmp IDENTICAL; pk_all 0 NEQ gained; README lists every COMDAT whose optimize state changed.
  Family A: test one row first, report its leaf grade (leaves may be template instances -> restore moves leaf off /Os). Hold stands.
- 05:00 0x00CBF9DE pilot done (p9_lf8/famD/v4, conditions met) and accepted by main as the 7th row of LF8_COMPARE_D (family D complete).
  End-of-TU restore: ONE use only; any other row -> send main the row count + reason first.
## Holds
- Compare family A (0047547d 004754c6 00475861 004758e3 004759ad 00475d07 00475d50): HELD. Attempts: (1) LESS_VIA_COMPARE opt-in (LF7, famA/famA2): leaves
  RELOCATION_MATCH but /Os pick-any copies differ from homes (Compare 37v40, ??M?$CBasicString 25v88, ??MCCharString 109 NEQ, less<CCharString> NEQ, _M_create_node) = R4b
  differing-copy case; (2) include above the optimize pragma: no change; (3) end-of-TU `#pragma optimize("", on)` (LF8, p9_lf8/famA): the _Rb_tree leaves are template
  instances, so the restore moves them off /Os (0047547d DIFFER 115v73, 004758e3 333v202) and ??MCCharString / less stay NEQ. LESS_BODY unification follow-up open (low).
## 05:10 RESUME POINT (LF8 handback, context nearly full)
Passed + queued by main: LF7_COMPARE_3 (d427c01225), LF5_MAKEONE_1 185 rows (625f9d08f5), LF8_COMPARE_B (6 rows, GATES_PASS 6ccde3c04c), LF8_COMPARE_E
(cf94596221), LF8_COMPARE_D (7 rows incl. 0x00CBF9DE pilot; 6ae38f3ffd). Clear their inflight lines (LF1.txt) once landed (B, E, D, COMPARE_3, MAKEONE_1).
Running: c8 = regate LF7_CTORHOME_1 with NOHOME_BOOK (log p9_lf8/c8.log). On PASS send main the 6b new-self line (all identical), 4b "kit rows only", owner link
(0 LNK2005 gained, 0x00CDD450 one gone), Homes lines, and the booking check (both booked ??_G comdat_cmp IDENTICAL incl. relocs to 00ce1200 / landed 00cdd4a0).
Next:
1. LF8_EVTGDEL_1 (main's spec, 04:55 message; work dir p9_lf8/evt, generator evt/gen.py, HEAD copies evt/head, ports evt/new):
   12 addresses self ??_GCEventBase@@ (11) / @NEntityEvents@@ (1 = 0x0057A502, the real CEventBase ??_G, unchanged). Each of the 11 is slot 0 of its own
   derived vftable (rtti-vtables-full.tsv): 0057f36f MoralityChanged 0124f2dc, 005c0754 ReceivedItemInInventory 01253c8c, 007b3e50 ApologyReceived 0126d7d4,
   007c28a0 ShotStruck 0126e188, 00811ec0 KilledCreature 012723a8, 00811ef0 PerformedSpecialAbility 012723c0, 0085a7b0 AttackedWithMeleeWeaponWithoutHittingAnything
   01276484, 0085a7d0 AttackedWithBareHandsWithoutHittingAnything 0127649c, 00864e00 HeroHasBeenSpokenToByVillagers 01276e00, 0087dd70
   AttackedWithFlourishWithoutHittingAnything 01277874, 0087fea0 Kicked 01277b5c. New self ??_G<D>@NEntityEvents@@UAEPAXI@Z.
   Graded RELOCATION_MATCH (try.sh): 0057f36f 005c0754 0085a7b0 0085a7d0 00864e00 0087dd70 (canonical CEventBase from NEntityEvents_CEventCreatureCharging.h
   + FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR, as 0x0057A502; local derived class: no header exists), 00811ef0 (PerformedSpecialAbility.h, dtor harness
   `p->D::~D()` since its ctor is out of line), 0087fea0 (Kicked.h). NOT yet: 007b3e50 (Apology header after CreatureCharging: cl.exe hangs >10 min under wine;
   clerr pending), 007c28a0 ShotStruck / 00811ec0 KilledCreature (HitBase.h opt-in maze; gen.py has no branch for 'shot'/'killed' yet).
   ISSUE for main (header consolidation follow-up, do not fix in kit): NEntityEvents_CEventKicked.h (and _CEventFilter_None.h, _EventFilters.h) define an
   UNGUARDED CEventBase with only slots 0-1, while the canonical one (CreatureCharging.h / ExpressionPerformedTo.h, guard FABLE_ENGINE_NENTITYEVENTS_CEVENTBASE_DEFINED)
   has slots 0-4 (retail 0x0124F2C4 has 5). 0087fea0 / 00811ef0 therefore can't take the canonical base with their headers; their vtable copies may differ -> ask main.
   Tracker: Ego_d (egod_carved_names) has ??_G for PerformedSpecialAbility, AttackedWith*x3, HeroHasBeenSpokenTo, Kicked; ??_E (alias of the ??_G body) for
   ReceivedItemInInventory, ApologyReceived, KilledCreature; none for MoralityChanged, ShotStruck -> those 2 agree_descriptive (descriptive_names line, RTTI basis).
   Each row also keeps MakeOne in an anonymous namespace (?MakeOne collision -11). Needs: KIT.tsv X_self lines, META (full 12-address list, CEventBase choice),
   MOVES_ADD (agree_std -> agree_pdb / agree_descriptive), gate step 6b/vtgate2 review.
2. LF7_MAKEONE_2 (49 rows, ready in p9_lf3/kits) after MAKEONE_1 lands.
3. HELD_PERSISTVEC_3: callees need self respells (see HAND_ADD targets); erase@CRetailVector_pod8 is itself a 20-address strong collision (no RTTI/PDB evidence
   for element types yet; 00abea40 is CX1-owned) -> surveyed, deferred.
4. Compare family C EQ_FLAT one-row pilot (low priority); 00787f29 (strong ??8 0x004A93C0 stand-in + size TU + "" literal).
Process notes: I ran `git fetch` in wt_coord once and in wt_p3_root once during a c6 build (refs only); avoid both. try.sh ignores // Flags: lines (use one.py extra arg).
- 05:15 c8 regate of CTORHOME_1: step 5 now clean (2 booked EQ), stopped step 6: "vtgate2 owner 00ce1110 differs from its HEAD verdict" (HEAD and new both
  "retail vftable not found" for ??_7CActiveEntityScriptBase / ??_7CSpawnedFuncBase; new CBaseClass/CScriptThing tables OK). vtnortti: CActiveEntityScriptBase 7 slots OK;
  CSpawnedFuncBase slot 0 EQ but RETAIL_LONGER (next dword 0x00CDDBA0 a code address). Added VT_ACCEPT.tsv + logs/vt_00ce1110.expected (POST_BUILD.sh) and
  re-gate c9 (p9_lf8/c9.log, running detached under the lock). Main must review the VT_ACCEPT line (RETAIL_LONGER) before shipping.
