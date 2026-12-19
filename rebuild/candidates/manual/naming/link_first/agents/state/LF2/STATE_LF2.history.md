# STATE_LF2 (link-first producer LF2), started 2026-12-19
Tools: $S/p9_lf2/tools (copied from p8_mc3: one.py wrapper try.sh, clerr.py, mkkit.py -> pending/2026-12-19_lf2, gate.sh, finish.sh, undefs.py).
Queue: link_first/HOLDS.tsv (42 lines at 0a34ced117) first, then group 2 (1,651), then group 3 (84).

## Kit LF2_INPUTDX_1 (in progress, files $S/p9_lf2/k1)
- 0x00A60050 CInputManagerDX ctor retyped onto shared headers (RELOCATION_MATCH, DeleteData<CJoystick> copy EQ, no NEQ copies,
  header policy clean). Opt-ins added (k1/hdr_*.h): CSystemManager.h FABLE_RETAIL_CSYSTEMMANAGER_WININSTANCEHANDLE,
  CInputManager.h FABLE_RETAIL_CINPUTMANAGER_DEVICES, CJoystickDX.h FABLE_RETAIL_CJOYSTICKDX_CTOR.
  Key finding: FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY needed, else a 254 B NEQ copy of _M_insert_overflow (retail 218).
- 0x00A5FC30 self respell to FableWin ??0?$CCountedPointer@VCJoystick@@@@QAE@PAVCJoystick@@@Z (explicit instantiation), RELOCATION_MATCH.
- 0x00A5FB70 new row (MC3 draft k3/f/00a5fb70.cpp), MATCH.
  -> GATES_PASS, handed back, committed+queued as 153fdb8358.

## Kit LF2_QUESTCOUNTER_1 ($S/p9_lf2/k3, kit $FABLE_KITS_OUT/LF2_QUESTCOUNTER_1, base 153fdb8358)
- 0x0064FA0F retyped onto NPlayerGui_CDrawQuestInfo.h (opt-in FABLE_RETAIL_CDRAWQUESTINFO_ADDCOUNTER_SPRITE); y-off scoped to AddCounter.
- New row 0x0065700A (DeleteData). GATES_PASS, handed back, committed+queued.

## Kit LF2_DSACCEL_1 ($S/p9_lf2/k4) GATES_PASS, handed back (also fixed the truncated Leaf line + the test's typedef name). 0x00C5DB40 retype (opt-in FABLE_RETAIL_CDSOUNDACCELERATIONQUERY_DEVICEINTERFACE) + new 0x00C5DAA0.

## LF2_CHARGING_1 ($S/p9_lf2/k5) 0x0097BDA0 + opt-in FABLE_RETAIL_CEVENTCREATURECHARGING_INLINE_DTOR in
  NEntityEvents_CEventCreatureCharging.h (sbx edited): ??_G copy now 31 B, matches 0x0097C740 modulo relocs; clears unresolved ??1CEventCreatureCharging.
  CHARGING_1 v3 (coordinator ruling 2026-12-19): class-scoped optimize("s") region around CEventBase under the opt-in (row device,
  marked), FABLE_STATIC_ASSERT_AT(35) pin, 0x0057A502 respelt/retyped to ??_GCEventBase@NEntityEvents (vtable stand-in line deleted),
  PK_DEBT for the 3 inherited NEQ copies of the thin row. Regating.
## LF2_CRATE_1 ($S/p9_lf2/k6) prepared: 0x00659C7E port (pass33 unit, end-state s, BITSET_TEST_DECL), 0x0065EF94 respell to AAVCThing
  (pass33), new 0x0065D2DF. PK_DEBT HasTC emitter 0065a41c; NOHOME_BOOK 3 ??_G addr shapes (all NOHOME_EQ). Not built yet.
  -> CHARGING_1 GATES_PASS, committed+queued 41795f24cd; 0x0097C740 off HOLDS.
  CRATE_1 kit built at base 1a584bb25d, gate running (log gate/LF2_CRATE_1.log).
## Next: 0x00F09640 from k7/p33.cpp (pass33 respell, RELOCATION_MATCH). Delete stand-in lines WatchForHeroAttackOnContact/WatchForContactDeath (UCScriptThingRuntime, witness 00f09640). Check reached vtable 0x012F7EBC copies.
  CRATE_1 gate 1: 3b residual (00660d49 test host model) -> RESIDUAL_OK. Gate 2: 6b clashes (PeekTC home 0x00660848, CVillageTaskBase ctor home 0x00658301
  NODUPLICATES vs identical caller copies; retail has no refs to either) -> homes added to kit: 00660848 `template<> inline` + 0x008C3510 helper,
  00658301 thin row on 0065ef94 (OPTION_S). Gate 3: only tracker (0065ef94 agree_unverified->agree_pdb) -> added. Gate 4 running.
  Hand-made kit files kept in k6 (self_base/head_leaf/pk_debt/nohome_book/residual_ok.tsv) and re-applied by k6/post.sh after mkkit.
## LF2_BANDIT_1 ($S/p9_lf2/k7) ready to build: f09640.cpp (Revisit line kept), spec.py (2 deletes + NOHOME_BOOK 00f09c70/00f06370), post.sh (self + RESIDUAL_OK).
  -> CRATE_1 GATES_PASS (base 8ec0f19c4e), handed back. k1/k3/k4/k5 + their gate trees deleted (disk).
## LF2_SCRIPTTHING_1 ($S/p9_lf2/k7, kit built) 4 Init rows 00f09640/00d9d4f0/00d169e0/00e1f3e0 (pass33 units), 7 deletes + 1 add (012d6bf0 CSpawnedFunc1 table),
  8 NOHOME addr bookings (slots 0/4), RESIDUAL_OK 6 lines; post.sh re-applies SELF/RESIDUAL. Gate running.
Scope change (coord): LF4 owns group 2 < 0x00900000. I keep HOLDS, group 3, group 2 >= 0x00900000.
  CRATE_1 committed+queued. Coord: homes 0x00660848 / 0x00658301 = pilot homes 3/4 (EXTRA_RULES rule 3). ANY further home -> pick-any or thin row needs a pilot slot from coordinator FIRST (ask in hand-back).
  SCRIPTTHING_1: +respell 00f06370/00d9d8f0 (pilot homes 5-6 granted), VT_ACCEPT x4 + vt expected; vtnortti logs to be generated from gate tree after apply (k7/vt). Regating.

## 2026-12-19 (post-compaction)
- SCRIPTTHING gate running (task bduwk69d8). After pass: vtnortti logs for 00f09640 00d9d4f0 00d169e0 00e1f3e0 into kit logs/, finish.sh, hand back.
- k10 LF2_SYSMGR_1 ready (009a5a30, 009f4e20, 00a5fa70).
- k11 LF2_WLCTOR_1 ready (008bcb80 respell AAV + caller 007a2640 + header VM_CTOR decl); both RELOCATION_MATCH in sbx. sbx header replaced (backup k11/hdr.sbx.bak).
- SCRIPTTHING committed+queued. SYSMGR gating (bwhe1chu8). WLCTOR kit built, gate next.
- k12: CCountedPointer ctor probes, 5 RELOCATION_MATCH (s_0065e1db/25a/29d with pragma s, p_007374f0/p_00b2e340). 00ba7cf0 CODEX-reserved: dropped. Asked main for 5 pilot slots.
- k13 LF2_WEATHERMASK_1 built files (00b50c80 respell K + binder 00bb6b50 temp, both match). Gate after CPTRCTOR.
- k12 CPTRCTOR_1 now 6 rows incl 00ba7cf0 (coordinator: no pilot slots needed).
- HOLD 009107b0 (binder 00942d40 GetPBestThing stand-in body): 6 attempts: decl-only template (frame 1c v 18); A temp CCharString; B filter/compare temps (frame OK, residue 0x011A C3DVector copy loads interleave vs retail load-all, &marker push between); C all temps; B+LIBPK_IMPLICIT_COPY; B+ORIGINAL_COPY_FORMAL. Closest B: 7 non-call lines.
- Survey (07:50): group2>=0x900000: 659 wrong-binding lines: 508 pickany (pilot-bound), 142 strong, of which ~130 same-TU TU-mate stand-ins (need Option S / same-TU), 12 cross-TU: 00b50c80 fixed (k13); 009107b0 held (6 attempts); 00ac85d0->009d2a40 decl-only DIFFER(183v165) (IPA-like); 0091a670/0090e090/00a5e900 targets are folded/stand-in selves; 00a5d4d0/00cde280 stand-in targets; 004fe630 LoadFromFile + 00a90fc0/00a91390 need full ports of legacy rows.
- group3 (84): mostly anon-namespace / C static targets called from other row objects -> unlinkable without same-TU (Option S). Pilot-bound.
- 08:05 strict regrade needs owners free of local models with shared headers: ported f4e20b (SYSMGR, MATCH), bcb80b (WLCTOR, RELOC), b50c80b/bb6b50b + 2 header opt-ins (WEATHERMASK; sbx headers updated). SYSMGR regating (b1tg2ge4m).
- k16 LF2_GAMEMAP_1 ready (00a3f900 -> GetAtmosphereIndexAt, descriptive replace).
- Gate order: SYSMGR, WLCTOR, CPTRCTOR, WEATHERMASK, GAMEMAP (rebuild each kit with mkkit at fresh head before gate).
