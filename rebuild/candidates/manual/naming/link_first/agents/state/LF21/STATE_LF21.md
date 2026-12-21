# STATE_LF21 (link-first group 1 collisions, successor of LF20)
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad. Predecessor: $S/p9_lf20/STATE_LF20.md (FINAL block).
Env $S/p9_lf21.env (prefix LF21_, INFLIGHT $S/p7_inflight/LF1.txt). Kits $S/p9_lf3/kits; chain p9_lf21/kchain.sh KIT ROWS TAG (build_kits 3 + hpcheck + gate_kits 3).
Tools p9_lf21/tools (LF20's, paths fixed) + ev.py (EVIDENCE row), row.sh (HEAD row + disasm), owned.py (pause/inflight/B check). Candidates p9_lf21/cands_head.tsv
(LF20 cands.tsv re-checked at HEAD 49e834d4e0: SAME self + still colliding = open). Map flattened: p9_lf21/map.tsv (out_d1bddab846). LF1 backup p9_lf21/LF1.bak.start.
## Log
- start 2026-12-21: STLACC_1 (0040f110 0040f220) queued, not landed; LF1 lines kept.
- LF21_VECDTOR_1 (4 rows 0045359e 004533e3 004dfa35 004dfa12: STLport ~vector explicit instantiations, 0x004DF9CC form; FableWin one-PDB; placed by caller member; twins = _M_clear). Probes p9_lf21/vd RELOCATION_MATCH x4. LF1 +4. Chain -> b_vd1.log / c_vd1.log.
- main: VECDTOR_1 approved (landed form; caller-bound placement over twins; _Tidy ignored). Keep rows in LF1 (GEN2 excludes LF1 rows).
- FINDING (for GEN2): many ?CActiveFile_OnReadFinished@@YIXPAUCActiveFile@@@Z / ?OnReadFinished@@YIXPAUAutoTinyActiveFile@@@Z stand-ins are STLport ~vector<T> (or their _M_clear byte twins): 35-byte `push ecx; push esi; ...; call __destroy_aux; free` bodies -- name them from the caller's member type (callers bind ~vector / _M_clear), never generate.
- LF21_VECDTOR_2 (4 rows 00cd319b 00cd2725 00453406 00450ace: ~vector x2 PDB + their __destroy_aux x2 descriptive one-source:caller-binding; HAND 2 callee lines; POST_BUILD adds DESCRIPTIVE). Probes p9_lf21/sg. LF1 +4. Chain b_vd3/c_vd3. VECDTOR_1 build #1 LEFT 4 (needed HAND callee lines) -> #2 OK.
- Gate #1 both kits CHAIN_STOP 6b: callers emit referenced differing pick-any ~vector copies (HEAD 30/38 bytes, loop expanded). Fix: 0045619e + 00455c64 identical-copy opt-ins (DESTROY_DISPATCH_FORCEINLINE + DESTROY_AUX_FASTCALL_DECL; comdat_cmp IDENTICAL, NEQ only drop); 00cbfb7d R4b decl `template<> std::vector<CSGROSTB>::~vector();` (class-wide opt-in there turned vector<C3DVector> NEQ). 00453406/00450ace moved into VECDTOR_1 (shared caller 0045619e). VECDTOR_1 = 6 rows + 2 caller edits; VECDTOR_2 = 2 rows + 00cbfb7d R4b. Chain p9_lf21/bc12.sh -> b_vd4/c_vd4, b_vd5/c_vd5.
- VECDTOR_1 build #3 LEFT 2 (caller edits need a pair) -> identity HAND lines for 0045619e/00455c64; chain bc6 -> vd6. VECDTOR_2 build failed: stock respell_batch has no --r4b -> RB_OVERRIDE=p9_lf6/lt/naming_batch/respell_batch.py (LF6 private R4b copy, as LF11_CPRESET_5); chain bc7 -> vd7.
- LF21_DELDATA_1 (5 rows 0067f650 00694ef0 006ee3d0 007180c0 00763a20 CCountedPointer<T>::DeleteData FableWin, placed by own binders; + 006ef6f0 identical-copy edit (include CCombatSequenceBase.h); clears ?DeleteData@@YIXPAUAutoTinyVirtualObject@@@Z collision, 0098ba10 (B) left alone). Probes p9_lf21/dd. LF1 +6. Chain bc8 -> dd1.
- VECDTOR_1 GATES_PASS 58dc0b565c (8 files, 5 moves). LF21_IPEQ_1 (6 rows 0065d655 0065d673 0065d691 0065d6b6 0065d6db 0065d700 operator== CIP<T>, caller-placed by list::remove; probes p9_lf21/eq). LF1 +6. Chain bc9 -> eq1.
- main: VECDTOR_1 shipped f9e202ce28 (SHIP_DIFFCOPY_OK). DELDATA_1 / IPEQ_1 OK. CDefPointer family: hold ~vector homes (TU-flag copies fail 6b, EXTRA_RULES 35870614a5); try partial: __destroy_aux 005b26e9 / 005f939f + 007223d0 edit (clears _Destroy_range_CFlash collision) -> LF21_DAUXDEF_1.
- CDefPointer family HELD (main): partial kit (__destroy_aux 005b26e9/005f939f + 007223d0) would NOT pass 6b: three more binders emit referenced NEQ YIX __destroy_aux<CDefPointer<const CThingBaseDef>*> copies (00721240 explicit inst 50 B, 007676a0 inline 50 B, 00768210 noinline 51 B; local models with inline ~CDefPointer instead of the ??_G call). FINDING (coord_followups): TU-flag / local-model COMDAT case -- the ~vector homes fail on /Oy- callers 005f64dd / 005ad305 (37 v 35), the __destroy_aux homes on three local-model binders; fix kit = port those binders onto the shared CDefPointer/fable_containers (decl-only __destroy_aux), then the family. Probes p9_lf21/dp (005b26e9.cpp, 005f939f.cpp, v_005b31ac/v_005f9f14, m_007223d0.cpp ready).
- LF21_TPLINST_1 (2 rows 004110b0 Transfer<long> named, 00742210 ~vector<CIP<CThingAICreature>>). LF1 +2. Chain bc10 -> tp1.
- LF21_LISTBASE_1 (2 rows 0059326d 00593288 _List_base ctors, caller 0058af10 EQ copies; clears ?ListHead_InitLarge collision). LF1 +2. Chain bc11 -> lb1.
- VECDTOR_1 landed b01869109a; LF1 cleared (incl. caller-edit lines). VECDTOR_2 gate vd7 is at base 7e87ed8e13 (pre-landing): main wants gate at >= b01869109a -> rebuild+regate after vd7 (chain bc12b).
- VECDTOR_2 GATES_PASS at 7e87ed8e13 (vd7); regate at HEAD >= b01869109a: bc13 -> vd8, then LF21_NSCRIPT_1 (00d27c00 CheckGuildEntering, 00de1770 WatchForNewRegion; both PDBs + Main spawn binders; no header change) -> ns1. GEN2 Q: the 4 ip_equal rows 006a28a0/00737310/0074cb00/007c2880 have NO callers/binders (unreferenced) -> no placement from IPEQ.
- LF21_POPHEAP_1 (2 rows 005f8d4d 005f8d82 __pop_heap pair<long,EHeroAbility>/<long,long>; HAND 2 callee lines; clears ?__pop_heap@@YIXPAUSKeyedLong collision). LF1 +2. Chain bc14 -> ph1.
- DELDATA_1 build: tracker mismatch 0067f650 -> catalog_standin (manifest DeleteViaVtable0_0067f650) -> RELABEL.tsv + kchain_rl.sh (no tracker stop) -> dd2. VECDTOR_2 rebuild at 51180ab2df: LEFT 1 'residual text hit with no census proof' in landed 0045359e (its comment cites the old stand-in; census not yet refreshed for VECDTOR_1) -> needs census refresh; asked main.
- main: option (a): census refresh 31 (f524455ae5) running; regate VECDTOR_2 after FINAL_OK (/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/census/final_refresh31.log). DELDATA relabel OK; POPHEAP OK.
- IPEQ_1 GATES_PASS 51180ab2df (6 rows, 6 moves) REPORTED. NSCRIPT_1 GATES_PASS f524455ae5 (2 rows, 2 moves) REPORTED.
- main: IPEQ_1 shipped fdf56d30a7, NSCRIPT_1 shipped bb7d19e6d7 (queued; LF1 until landed).
- DELDATA_1 GATES_PASS bb7d19e6d7 (6 files, 4 moves, relabel 0067f650) REPORTED.
- main: DELDATA_1 shipped 0adc30174d. Follow-up: 006ec4f0 binder respell (?DestroyCombatSequence -> DeleteData<CCombatSequenceBase>).
- LF21_DELDATA_2 (1 caller edit 006ec4f0: DeleteData specialization decl, C4506 warning noted). Chain bc17 -> dd3.
- TPLINST_1 GATES_PASS d6fdd603dc (2 rows, 2 moves; 7 OUTSIDE Transfer<long> copies) REPORTED.
- DELDATA_1 landed 04b531ae63 (LF1 cleared). TPLINST_1 shipped. DELDATA_2 C4506 accepted (META note).
- VECDTOR_2 GATES_PASS 29e8ea39dc (census 31; 3 rows, 1 move, 4 OUTSIDE) REPORTED.
## RESUME POINT (LF21, ~03:20)
Kits: VECDTOR_1 landed b01869109a; DELDATA_1 landed 04b531ae63; IPEQ_1 shipped fdf56d30a7; NSCRIPT_1 shipped bb7d19e6d7; TPLINST_1 shipped;
  VECDTOR_2 GATES_PASS 29e8ea39dc (reported, ship pending); LISTBASE_1 gating (lb1); POPHEAP_1 queued (bc14 -> ph1); DELDATA_2 queued (bc17 -> dd3).
  LF1 lines stay until main says landed (VECDTOR_2 x3, IPEQ_1 x6, NSCRIPT_1 x2, TPLINST_1 x2, LISTBASE_1 x2, POPHEAP_1 x2, DELDATA_2 x1).
Held / follow-ups:
- CDefPointer vector family (~vector 005b31ac/005f9f14, __destroy_aux 005b26e9/005f939f, caller edit 007223d0 m_ form ready in p9_lf21/dp): HELD (main) -- /Oy- callers 005f64dd/005ad305 and local-model binders 00721240/007676a0/00768210 emit referenced NEQ copies.
- _M_clear twins (00473023, 00478469, 004786ac, 00cd325f, 005f9f37...): STLport _M_clear is protected (IAE) but landed binders bind QAE; needs a ruling before naming.
- 00cd3c8b ~vector<CScreenFilterSThingByPass>: callee 00cd3625 is CX1-owned.
- 004e6dd2 ~vector<pair<CHitLocation,long>> + 004e1c5c (callee 004da6c8 CHitLocation dtor named by address): not started.
- 005bc080/005bbdcc vector<vector<pair<long,long>>>: blocked on ??_G callee 005bba28 (??_G rows held).
- 004cbed0/004d04f0 __adjust_heap pair: callee __push_heap 004cb640 is a made-up stand-in (chain grows) -- not started.
- list dtor family (SortTreeRecursively 50-def stand-in): ~list vs ~_List_base per address (NF239) -- not started.
- two.tsv: mostly R9 (GEN lane) / tree-erase pairs; 007fdb10/008e60d0 need anonymous-namespace filter types (held family).
Tools: p9_lf21/tools (+ ev.py, row.sh, owned.py, cvar.sh caller variants), kchain.sh, kchain_rl.sh (no tracker stop, for MANIFEST_RELABEL kits). RB_OVERRIDE=$S/p9_lf6/lt/naming_batch/respell_batch.py for R4B.tsv kits.
- Census 32 FINAL_OK 01082ec962. IPEQ_1 landed da49161916, NSCRIPT_1 landed 9473e42f5c: LF1 cleared.
- VECDTOR_2 shipped f3380ba9db. Census refresh 32 running.

## RESUME POINT (~04:30, 2026-12-21)
- GATES_PASS reported: LISTBASE_1 (01082ec962), POPHEAP_1 (e026d13e70), DELDATA_2 (c43422e879; RELABEL 006ee3d0 + META evidence key 006ee3d0), RTCLEAR_1 (cb83d77876; 4 lone _Rb_tree::clear).
- Chaining: RTCLEAR_2 (bc21 -> rc2; 8 R-B1-4 pairs, 16 rows; probes rc2/, all RELOCATION_MATCH).
- GEN3 AGENT_ROWS ($S/gen3/AGENT_ROWS.tsv, 36 rows) assigned by main. Done: rtree clears. Left out: 006f4cc0 (held callee 006F4C20),
  00450ff9/00453630 (stand-in callees), 0082f310/00824e40 (callee 00824830 made-up FreeTree, unproven).
- Next: list rows 004b9da0, 007a3910 (_List_base::clear<CCountedPointer<..>>), 00450dab (_List_base dtor), 0053c9a1 (ctor), ~vector 00473023,
  then CThingComponentSet dtor x3, Set@T x3 (PDB names), CDefPointer Release x4 (CDefPointer family held? check), misc.
- Tools: tools/clearxref.py / clearxref2.py (exe call xrefs + 51-byte clear shape), tools/objsyms.py (obj external code symbols).

## RESUME POINT (~05:00)
- Chains queued: bc24 RTCLEAR_3 (rc4, 22 lone), bc25 RTCLEAR_4 (rc5, 6 pairs), bc26 RTCLEAR_5 (rc6, 7 pairs), bc27 LISTCLR_1 (lc2, R4b 007a0d90,
  RB_OVERRIDE), bc28 RTCLEAR_2 (rc7, 18 rows: R4b 005954ad / 005ad305, 004ab570 DESCRIPTIVE replace).
- Probes: rc3/ (gen.py generator, genpairkit.py, lone.txt, pairs2.txt), lc/ (list), rc2/cv, lc/cv (R4b variants).
- NAME_FIXES.tsv: 004ad690 _M_erase QAE -> AAE (holds pair 004adc70/006c3560).
- Asked main: list dtor naming rule (19 rows, ld_rows.txt), _M_clear IAE vs QAE (00473023/004773ce/004eb80e), CDefPointer::Release hold?
- If 6b CLASH in RTCLEAR_3/4/5: add R4b decl in the clashing caller (template<> void std::_Rb_tree<...>::clear();), rows+1, R4B.tsv, RB_OVERRIDE.

## RESUME POINT (~05:40)
- Shipped: RTCLEAR_4 (5102cf5cf8). Census 33 FINAL_OK at 255f0aac7e (queued kits rebuild at HEAD automatically).
- Chain order: bc26 RTCLEAR_5 (rc6) -> bc27 LISTCLR_1 (lc2, R4b 007a0d90) -> bc28 RTCLEAR_2 (rc7, R4b 005954ad/005ad305) -> bc29 RTCLEAR_3
  (rc8; 6 rows now map::clear because _Rb_tree::clear bound elsewhere) -> bc30 LISTDTOR_1 (ld1, 25 rows; order lower=~_List_base, higher=~list,
  caller 006c2e90) -> bc31 MCLEAR_1 (mc1) -> bc32 RTCLEAR_6 (rc9; NAME_FIXES 004ad690 QAE->AAE + binder 006c35e0 + pair 004adc70/006c3560).
- Held: 00473023 (made-up binders), CDefPointer::Release x4 (no binder; same bytes for all T and for Release/dtor; 007ca070's sandwich T
  already has Release 0074c8e0 and dtor 0074cc20 landed), list dtor pairs 004405d0/00440cb0, 00440d40/00440650 (one-arg _List_base callee
  selves 0043fdf0/0043fe40), 00450dab, 0047c880/0047cae0, 0082f310/00824e40, 00450ff9/00453630, 006f4cc0, 004c3620/004c4cd0, 00513420.
## UPDATE (~06:10)
- Ruling: R4b needs census binding from the leaf; for held clashes find the holder COMDAT via relocation dump and declare the holder if the leaf
  calls it (EXTRA_RULES). Held rows marked "LF21 held" in LF1: 007a3910, 007ace20/007adaf0, 0052de50/0052dfd0, 004ab570/00638e50,
  00674790, 0067b160, 0067b2e0, 006daec0, 00801570, 008015b0 (map::clear units emit NEQ tree-clear copies vs size-TU homes).
- CDefPointer::Release x4 released to GEN3 (never in LF1).
- Queue now: bc30 LISTDTOR_1 (ld1) -> bc31 MCLEAR_1 -> bc32 RTCLEAR_6 -> bc33 LISTCLR_1 (2 rows, lc3) + RTCLEAR_5 (12 rows, rc10) -> bc34 RTCLEAR_2 (12, rc11) + RTCLEAR_3 (16, rc12).
- Shipped: MCLEAR_1. Follow-up list: 007a3910 waits for homes of ~list / ~_List_base<CCountedPointer<CTCWillLightning::CLightningBeam>>
  (holders in 007a0d90); 004ad690 made-up binders 004adff0 / 004ae200 (held).
- DESCRIPTIVE.add stale lines fixed for RTCLEAR_2/3 (trimmed rows); rc14 (RTCLEAR_2) and rc15 (RTCLEAR_3) requeued; ignore rc11/rc12 results.
## UPDATE (~07:00)
- Shipped: RTCLEAR_5 (9c44e2126c), MCLEAR_1. Census 34 FINAL_OK ab00281bb8.
- 3 CDefPointer::Release rows (006adef0, 006aded0, 007ca070) taken by GEN3 (GEN_B03). 00415830 stays: kit LF21_DPREL_1 (bc40 -> dp1).
- LISTCLR_1 extended to 4 rows (dtor twins 004ba720 / 004bae00 clear made-up binders): bc37 -> lc4.
- Queue: rc12 (stale, ignore) -> ld2 (LISTDTOR_1, kchain_rl) -> rc13 (RTCLEAR_6) -> lc4 -> rc14 (RTCLEAR_2) -> rc15 (RTCLEAR_3) -> dp1.
## UPDATE (~07:50)
- Shipped: RTCLEAR_6 (81025db34b), RTCLEAR_2 (8564f5d8b5). RTCLEAR_3 GATES_PASS (reported).
- Queue: ld3 (LISTDTOR_1) -> lc5 (LISTCLR_1, RELABEL 004bae00) -> cm1 (CMESH_1, 5 rows) -> dp2 (DPREL_1, RELABEL).
- Pending main: 0055a370 CDraggable::IsClickable needs header opt-in; 00550b80 after GEN_B02.
- UnloadBoneConfigs: 006c35e0 keeps name; 00B93DF0 is B's (request posted by main).
## UPDATE (~08:10)
- LF21_ISCLICK_1 written (0055a370 CDraggable::IsClickable, HDRS NUISystem_CScrollBar=LF21_ISCLICK, RELABEL vfunc_132, MATCH in proot with patch). Queued bc45 -> ic1 after dp2. LF1 line added.
- ld3 gate CHAIN_STOP regrade 14/25: 11 HDR_AS_HEAD rows LINK_FAIL behav (old landed CActiveFile tests declare the stand-in free functions). Added src/<addr>_test.cpp self-contained list-dtor models for those 11; requeued bc46 -> ld4 after ic1.
- lc5 LISTCLR_1 GATES_PASS reported (FILES 4).
## UPDATE (~08:40)
- CMESH_1 5-row GATES_PASS (f2e16c5292); added 00550b80 GetMeshIndex (DESCRIPTIVE delete of GEN_B02 line; POST_BUILD skips delete rows); requeued bc47 -> cm2 (6 rows).
- 004b9da0 split cause: stale reloc_bindings witness lines from 004b4770 (CSTLList, 6 lines). Tree-wide 176 stale lines in p9_lf21/rb_stale_strict.tsv. Asked main: kit vs landing-time delete.
- Queue: dp2 (running/queued) -> ic1 -> ld4 -> cm2.
- rb_stale_safe.tsv (155 safe / 21 kept, rb_stale_kept.tsv) sent to main; main applies centrally.
- ic1 ISCLICK_1 GATES_PASS reported (FILES 2; 4b: 17 includers differ only by __LINE__ static-assert typedef names, OBJEQ identical; offered net-zero reflow).
- Shipped: ISCLICK_1 (as is), DPREL_1.
- GOTCHA: an opt-in in a header with FABLE_STATIC_ASSERT below it shifts __LINE__ typedef names, so every includer reads as differing in 4b; check OBJEQ, not cpp text.
- ld4 regrade 22/25: 3 tests (00835120/00835390/008832a0) needed landed pass pattern ONREADFINISHED_OK; fixed; requeued bc48 -> ld5 after cm2.
- SCOPE UPDATE (main): B band open while B paused (except B unlanded kits / in-flight); CX1 released. Lane = STLport helper ports by container family, groups 1+2, 8-15 rows/kit. First: 93 group-2 split_unknown rows with one clean STLport spelling from a shared-header binder; then GEN3 AGENT_ROWS. Look at 0x006A75D0, 0x00C89BE0 (tracker-fixed, share spelling). PB1 claims in p7_inflight/PB1.txt. Feasibility: $S/fz1/FEASIBILITY.md.
- cm2 CMESH_1 6 rows GATES_PASS reported (dddbfe3b8b).
- VECOVF_1 written (6 _M_insert_overflow rows), queued bc49 -> vo1 after ld5. 00569450 held (DIFFER).
- VECOVF_1 notes updated per main (row-local binder support from Ego_r; basis "one-source:caller-binding (row-local model)").
- Reported 006a75d0/006c4560 (006c4560 wrongly holds HasProperty; slot1 functor needs own name) and 00c89be0/00ca3b10 (lsp.c copy should be static). Offered 006c4560 kit.
- Next families from 93: _Rb_tree (~15), __push_heap (3 free), list insert/push_back, __copy/__uninitialized_copy.
- ISEVTYPE_1 (006c4560 NEntityEvents::CIsEventOfType::operator(), MATCH) queued bc50 -> ie1.
- VFTOI_1 (00ca4570 static vorbis_ftoi) queued bc51 -> vf1.
## UPDATE (~09:40)
- Queue: ld5 (LISTDTOR_1) -> vo1 (VECOVF_1, 6) -> ie1 (ISEVTYPE_1, 006c4560 + MOVES_ADD 006a75d0) -> vf1 (VFTOI_1, 00ca4570 static).
- naming_status_static.patch + static_definers_scan.py + static_definers_sample.tsv sent to main (clears @todB@4 group, 3 rows today).
- Next STLport families from the 93 (list p9_lf21/stl93.tsv): _Rb_tree (004302cd 004511a6 00451add 004dd159 004dd3ad 004e6df5 005bb090 0056d930 0056d9f0 00619d50 006f2a40 006f5400 006da040 006da0b0 007c2b30 007e99f0), __push_heap (005e0940 006b9000 0088c7c0), list insert/push_back, __copy family. Rule: element type must not contradict caller's PDB member type; row-local binder => basis "one-source:caller-binding (row-local model)" with support.
## HANDBACK (~10:00) -- context nearly full
- ld5 LISTDTOR_1 GATES_PASS (4964242abe, FILES 36) reported.
- Still running/queued (bc49->bc51): vo1 VECOVF_1 (kchain, 6 rows), ie1 ISEVTYPE_1 (kchain_rl), vf1 VFTOI_1 (kchain_rl). Logs p9_lf21/b_/c_<tag>.log. Report each on pass (FILES count, moves, 6b).
- static_definers patch deferred by main (stays in scratch).
- Next work: STLport families from p9_lf21/stl93.tsv (see 09:40 block). Probe dir pattern p9_lf21/vo (generator: `$T const&` for pointer T; check binder includes shared header vs row-local; cite Ego_r member/param type support).
- Held: 00569450 (VECOVF DIFFER 254v249), plus earlier follow-ups (007a3910, 004adff0/004ae200, 0043fdf0/0043fe40 callee respell, 00473023, RTCLEAR holds).
- vo1 TRACKER_MISMATCH: 5 rows tracker agree_std (not descriptive); MOVES_ADD + POST_BUILD skip; requeued bc52 -> vo2 after vf1.
