# STATE_LF11 (link-first producer LF11: HOLDS.tsv, group 3, group 2), started 2026-12-20 ~09:00
Takes over from LF6 ($S/p9_lf6/STATE_LF6.md, 07:45 resume point). Inherited tools in $S/p9_lf6 (probe.sh, cmpcopy.sh, fin4.sh,
build_lf4.sh, gate_lf4.sh, copyeq.py, copydiff.py), env $S/p9_lf6/lf4.env (INFLIGHT=p7_inflight/LF2.txt). New kits: LF11_.
proot2 ($S/p9_lf6/proot2) refreshed with $S/p9_lf11/refresh_proot.sh.

## Order
1. 0x00861E60 port off local STLport model (push_back copy == home 0x005E1EB0).
2. Local CCountedPointer/CMeshMorphSet callers: 0x00704A80, 0x00CB8230, 0x007275C0, 0x0071E180.
3. Resets 0x00403E40 / 0x008AB230 after ReleaseData NEQ copies 0x00403750 / 0x007E70E0.
4. HOLDS group 3, then group 2 (wb_open.tsv, re-check at HEAD).

## Log
- 09:20 Item 1 0x00861E60 PARKED (reported to main): push_back copy differs because of TU-wide /Oa (add eax,4;mov [ecx+4],eax v add [ecx+4],4),
  not the local model. Attempts: HEAD /Oa (52 DIFF); no /Oa (copy IDENT, leaf DIFFER); pragma a around leaf (leaf DIFFER); end pragma a off
  (copy IDENT, leaf DIFFER); port onto fable_containers.h /Oa (leaf RM, copy 52 NEQ). Sources $S/p9_lf11/k861/. Tool: $S/p9_lf11/tryf.sh SRC ADDR [flags] (TAG=x keeps rc/ADDR.x.obj).
- 09:30 Kits (LF4-shaped, $S/p9_lf4/kits/<K>, my scripts $S/p9_lf11/{build_lf4,gate_lf4,fin4}.sh with pending 2026-12-20_lf11):
  LF11_GSTMGR_1 (00704a80 port, 008cff60 self -> ??0CGameScriptThing@@AAE@AAVCWorld@@@Z, 008d4740 DEFDTOR harness replacing a strong stand-in
    ctor of that spelling; binders 007044b0/007046d0). BLOCKED: 008d4740 has no census cache entry -> asked main for a priority pass; rebuild after.
  LF11_SBIND_1 (00cb8230 onto CCountedPointer.h; binder 00cb8d30). LF11_MMSCALL_1 (007275c0 + 0071e180 onto CMeshMorphSet headers,
    RESET_DECL_ONLY; binder 007222f0). chain1.sh builds + gates both.
  Inflight LF2.txt: 00704a80 008cff60 007044b0 007046d0 008d4740 00cb8230 00cb8d30 007275c0 0071e180 007222f0.
- B handoff (main): 0x00900000-0x00BFFFFF addresses are account B's (in hp_samples/active.txt). None of mine are in range.
- 09:45 LF11_CPRESET_5 prepared (00403e40 / 008ab230 Reset explicit inst. + RELEASEDATA opt-in -> ReleaseData copies EQ; R4b callers 00416832 /
  0042e98f RESET_DECL_ONLY). Chains: chain1 (SBIND_1, MMSCALL_1 build+gate) -> chain2 (GSTMGR_1 rebuild+gate; 008d4740 census now exists) -> chain3 (CPRESET_5).
  Inflight added: 00403e40 008ab230 00416832 0042e98f.
- 09:20 SBIND_1 PASS (e3b693e683) reported; inflight cleared.
- 09:35 MMSCALL_1 gate stop (0071e180: no-home ??_GCTCHeroMorph + ~CCountedPointer<CMeshMorphSet> reached, changed). 0071e180 dropped -> held
  ($S/p9_lf11/held/MMSCALL_0071e180*.cpp; dtordecl variant gives retail ??_G shape but 0x007223B0 row binds made-up ?CTCHeroMorph_dtor -> LF7 name check fails).
  MMSCALL_1 now 1 row 007275c0, no move; chain4 rebuilds+gates after chain3.
- GSTMGR_1 rebuild: respell_batch drops 008d4740 ("no kit pair is respelt"): harness edit has no pair. Asked main: (a) private DROPDEF extension,
  (b) main lands 008d4740 alone first, (c) hold. Waiting. Inflight kept.
- 09:40 CPRESET_5 PASS (d4d506aeea) reported; inflight cleared.
- NEW LF11_SHAREDATA_1 (0042943a 00578c2a 005c053d 005c058f: shared stand-in ?ShareData@CCPtr@@ -> FableWin ShareData<T> explicit inst.,
  RELEASEDATA_DECL_ONLY; HAND ReleaseCur placeholders -> ReleaseData PDB at 00429230/00578a8d/005c0511/005c0563; caller copies IDENTICAL). chain5.
- Survey: $S/p9_lf11/sf_cands.tsv (split_fixable from census NAMING_WORK 07:50, my range, unpaused), sf_unres.tsv (all wrong spellings unresolved), sf_class.tsv.
- 09:50 RULINGS (main): GSTMGR_1 option (a) DROPDEF one-kit pilot (private respell_batch copy $S/p9_lf11/lt/naming_batch/respell_batch.py,
  patch $S/p9_lf11/respell_batch_lf11_dropdef.patch vs LF6 v2 copy; mk_lf11.sh + mk_lf11_dropdef.patch; build_lf4.sh switches when kit has DROPDEF.tsv).
  Conditions: home in kit; 6b exactly one strong definer of the ctor; vtable not exempt (vtgate2: HEAD copy GATE2 BAD -> leaves; new obj GATE2 OK);
  leafeq + rest_equal; README five harness review items (in META). chain6 rebuilds+gates GSTMGR_1 after chain5.
  MMSCALL_1: ship 007275c0 only; hold 0071e180. Predecessor kit (not built): respell 0x007223B0 / 0x007223D0 to ??_GCTCHeroMorph@@UAEPAXI@Z /
  ??1CTCHeroMorph@@UAE@XZ under the mis-named-??_G ruling; then 0071e180 (held src $S/p9_lf11/held/MMSCALL_0071e180_dtordecl.cpp).
- 09:55 MMSCALL_1 (007275c0 only) 6b CLASH: header CCompositeBlendDesc ctor (ORIGINAL_CTOR_PASS26, in-class) emits a pick-any copy v the strong
  NODUPLICATES home 0x006CABA0. HELD whole kit (both rows). Inflight cleared. Fix needs either a pick-any home at 0x006CABA0 (rule 3) or a
  non-emitting construction; 0x007283F0 already carries the same copy at HEAD.
- 10:00 SHAREDATA_1 PASS (a3985a23ba) reported with README differing-copies paragraph; inflight cleared.
- 10:10 GSTMGR_1 (DROPDEF build OK: 3 rows proven, 0 left) gate STOP step 4 "regrade 3/4": row 0x008D4720 (??_GCGameScriptThing) has
  source `#include "..._008d4740.cpp"` and grades ??_G from that unit; the stand-in ctor was what emitted the vtable + ??_G. Without it,
  008d4720 = LEAF_MISMATCH. Attempt: harness that copy-constructs (implicit copy ctor -> vtable + ??_G, with _VIRTUALS opt-in): ??_G EQ
  0x008D4720, but gains NEQ_AMBIG ??0?$CIntelligentPointer@VCThing@@@@QAE@ABV0@@Z copies (4 homes) -> pk stop. Src held/GSTMGR_008d4740_copyharness.cpp.
  HELD; next idea: a scaffold that emits the vtable without copying members (needs a header opt-in ctor or a 008d4720-side scaffold).
- 10:15 SHAREDATA_1 README corrected (basis = CPCALL_2 same-body rule; 0x0041E6D3 / 0x0042A2B9 already had identical copies, so not EVTGDEL); fin4 rerun, fresh.
- GSTMGR copy-harness probe: vtgate2 on rc/008d4740.v.obj = GATE2 BAD (CGameScriptThing vtable 79 slots BAD even with _VIRTUALS; CBaseIntelligentPointer ??_G NEQ).

## 10:20 consolidated resume point (LF11 hand-back; context nearly full)
Passed + reported: LF11_SBIND_1 (e3b693e683), LF11_CPRESET_5 (d4d506aeea), LF11_SHAREDATA_1 (a3985a23ba; README corrected after report).
Held (sources kept, inflight LF2.txt now EMPTY; re-list addresses before restaging):
- 0x00861E60 (item 1): push_back copy differs only by TU-wide /Oa; port doesn't help (k861/).
- LF11_GSTMGR_1 (kit dir $S/p9_lf4/kits/LF11_GSTMGR_1, DROPDEF.tsv): build OK, gate stop step 4: 0x008D4720 (??_G row) source is
  `#include` of 0x008D4740's file, so dropping the stand-in ctor drops vtable + ??_G (LEAF_MISMATCH). Copy-harness probe: ??_G EQ but gains NEQ_AMBIG
  CIntelligentPointer copy ctor and vtgate2 BAD. Next routes (advisor): (a) scaffold in 0x008D4720's own text; (b) port 0x008CFF60's real body onto
  engine/CGameScriptThing.h so one unit serves ctor/??_G/??1 (grade 0x008CFF60, check ??_G EQ, ??1). Either way the vtable stays -> vtgate2 live;
  ruling assumed 3 rows/no vtable -> now 4 rows (add 0x008D4720) with vtable: tell main. Check 6b strong-definer counting for include rows.
- LF11_MMSCALL_1: 0x007275C0 6b clash v strong NODUPLICATES home 0x006CABA0 (??0CCompositeBlendDesc PDB ctor). Next: pick-any home at 0x006CABA0
  (approved rule-3 header-opt-in / address-of form; check LF1.txt first; comdat_cmp every ORIGINAL_CTOR_PASS26 emitter copy, only IDENTICAL retire),
  then home + 0x007275C0 in one kit. 0x0071E180 waits on a predecessor kit respelling 0x007223B0 -> ??_GCTCHeroMorph@@UAEPAXI@Z (callee ??1CTCHeroMorph).
Tool patches for main: $S/p9_lf11/respell_batch_lf11_dropdef.patch (stacks on $S/p9_lf6/respell_batch_lf6_v2.patch), $S/p9_lf11/mk_lf11_dropdef.patch.
Surveys: sf_cands.tsv / sf_unres.tsv / sf_class.tsv (census NAMING_WORK 07:50; my range; unpaused). Families seen: _Forward forwarder rows (group 1 _Forward +
  group 3 _ForwardTarget_*), local-model callers needing ports (CHeroLogBook 0048a1a0, CConsole 00687fd0 w/ mixed inline/outline Get, CItem 005bec40 + 005c14c4).
