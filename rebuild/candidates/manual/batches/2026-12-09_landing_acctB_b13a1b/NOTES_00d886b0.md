# 0x00D886B0 NScript::CQ_HeroSoulsNostroScript::CGuardNearGraveyardPath::Main -- MATCHED (B13A run 1, 2026-12-09): RELOCATION_MATCH /d2inlT23, strict vland PASS (15 grades cumulative)
## What made it match (symptom -> source form)
- Symptom: default flags expand the on-hit movie's MovieBase ctor and more ~MovieBase exits (DIFFER(2128v2064)); retail expands the talk
  block's ctor + normal-exit dtor only and calls 0x006E7B60 / 0x006E7B80 elsewhere. Form: the out-of-class Main (advisor 2026-12-08
  correction: R1 grants an in-class Main, does not require one) + per-row flag /d2inlT23 (preference 2, source untouched).
  Smallest T measured: T20 DIFFER(2016v2064), T22 DIFFER(2032v2064) (twice: h1 and h2), T23 / T24 / T25 / T30 RELOCATION_MATCH.
- Landing prep done this run: b0's row-local class re-declaration replaced by the shared header engine/CQ_HeroSoulsNostroScript.h through an
  add-only, declaration-only opt-in FABLE_RETAIL_CQ_HEROSOULSNOSTROSCRIPT_GUARDNEARGRAVEYARDPATH (lane overlay hdr/, README there; A's
  CQ_* add-only claim: coordinator clears at landing); local EHeroAbility enum -> engine/EHeroAbility.h, (ETextGroupSelectionMethod)0 ->
  GROUP_SELECT_NONE from engine/ETextGroupSelectionMethod.h; EScriptAIPriority stays row-local (engine/EScriptAIPriority.h defines it only
  under three other opt-ins; 397 landed rows declare it locally, as CBriarRose::Main 0x00D82640).
- The declaration-only `template<> CCountedPointer<CScriptGameResourceObjectMovieBase>::~CCountedPointer();` of b0 is NOT needed (h2 probe:
  same RELOCATION_MATCH; the CCountedPointer dtor copy it then emits is EQ to retail 0x006E7AB0). Dropped.
- Hand-back: 00d886b0.cpp (= v/s2.cpp), 00d886b0_test.cpp (vt.py PASS), payload.json + oracle.tsv (addmatch, --flags /d2inlT23),
  vland.log strict: RELOCATION_MATCH PASS, no WARN / RELOC_ lines. Pick-any (pk/pickany1.txt, pk/pickany2.txt; pk/pk_row.py = the b24c pk.py
  with a reloc_bindings table, from 00500540; vtable ??_7 lines of pk_row are noise and filtered): all EQ except
  ~MovieBase 0x006E7B80 (leaf-referenced, 25-byte call form, object-identical to landed 0x00D62480's copy: pk/cmpcomdat.py; 2026-11-24
  debt clause as 0x00ED8680; retail expands it once and calls it five times, so it cannot be declaration-only nor forced inline) and
  ~CIsThingAlive 0x00E241B0 (not leaf-bound, bound at HEAD; object-identical to landed 0x00E10E60 / 0x00D0A830 / 0x00D067A0 copies:
  2026-11-21 rule, debt). Both carry the row's `// Pick-any:` note.
- Copy-EQ probes for ~MovieBase (2026-11-24 condition 2, measured this run): OUTOFLINE_DTOR at T23 DIFFER(2048v2064); h2 at T30 leaf
  RELOCATION_MATCH but copy still 25 (call form); h2 at T40 leaf DIFFER(2080v2064), copy still 25. No fix in the leaf-matching window.
  Condition 4 (the copy's T3 line nf340 0x006E7B80 listing this row as an emitter) is the coordinator's to book.
- ParentClass is a reference: FableWin LF_MEMBER Type 0x12005 = LF_POINTER mode=ref (fw_types.txt), header written that way.
- Doubt: FableWin.pdb marks this Main `inline` (S_FRAMEPROC); the out-of-class form is the coordinator/advisor 2026-12-08 decision. The
  object-mode in-class form (R1) remains the evidenced long-term placement.

# 0x00D886B0 NScript::CQ_HeroSoulsNostroScript::CGuardNearGraveyardPath::Main (B12A run 15) -- working, best DIFFER(2128v2064) (b0 = differ draft), 2 grades this run
## Lessons that apply
1. Same family as 0x00D07E50 (matched run 15 by the in-class route in the register_scripts skeleton) -- but here that route is WORSE:
   v/c1.cpp (overlay opt-in FABLE_RETAIL_CQ_HEROSOULSNOSTROSCRIPT_GUARDNEARGRAVEYARDPATH: nested class, ctor + Alloc + Main in class,
   in the bandit/hostage TU skeleton) graded DIFFER(2176v2064) 64 hunks vs b0 DIFFER(2128v2064) 49 hunks.
2. The b0 draft re-declares CQ_HeroSoulsNostroScript and the nested class locally (local model): not landable; the overlay header
   (hdr/engine/CQ_HeroSoulsNostroScript.h, add-only, sizeof 0x1c assert) is the shared-header form any landing needs.
3. Retail per-site decisions (dis_all.txt): ~CScriptThing called out of line at all 3 sites (0x4AA840: filter, both GetScriptThing
   temps); MovieBase ctor expanded in the talk block (vtable 0x01260EF4 store) but CALLED in the on-hit block (0x006E7B60);
   ~MovieBase expanded once (talk block normal exit: 0x006E7AB0 call + GROBase vtable 0x0126008C + ~CBaseObject 0x0099A430) and
   called (0x006E7B80) at the other 5 exits.
4. Inline traces (binl/: tr.sh + host.py + an.py copied from 00eeaef0, sig.sh prints the ST/MB/STB decisions): in the in-class route
   every ~MovieBase site and both ctors are inlined at default and /d2inlT20..80 (with or without
   FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR, v/c2.cpp); the first GetScriptThing ~CScriptThing flips with T
   (T60 gives all three ScriptThing sites out of line). No T value in 20..80 on the in-class route gives retail's movie pattern. Untraced: /d2inlS, T<20, and the b0 (out-of-line) route under any flag, so a budget that runs out part-way is not ruled out.
   b0's decisions are heuristic (H), not budget (B): its out-of-line ~CCountedPointer<MovieBase> specialization declaration and
   older header forms change the decision kind.
## Next
- Find why retail calls ~MovieBase / MovieBase() at most sites: compare with a landed register_scripts Main that has two movie blocks
  and out-of-line movie calls (grep rebuild/src/compiled for 0x006E7B80 callers), and with FableWin's marks for MovieBase ctor/dtor.
run17: b0 + /d2inlT30 RELOCATION_MATCH (H path); in-class c1 S-sweep negative; FableWin S_FRAMEPROC marked inline -> HELD.md
