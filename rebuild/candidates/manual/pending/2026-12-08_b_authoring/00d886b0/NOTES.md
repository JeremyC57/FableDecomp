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
