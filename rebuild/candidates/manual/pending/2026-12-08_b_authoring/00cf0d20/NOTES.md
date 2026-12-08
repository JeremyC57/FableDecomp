# 0x00CF0D20 NScript::CQ_ArenaHoldingScriptScript::CEntranceGuard2::Main (B12A run 15) -- working, best DIFFER(2821v2755) 10 hunks, 2 grades
## Lessons that apply
1. The register_scripts in-class route (0x00D07E50's form) fits this row: overlay hdr/engine/CQ_ArenaHoldingScriptScript.h opt-in
   FABLE_RETAIL_CQ_ARENAHOLDINGSCRIPTSCRIPT_ENTRANCEGUARD2_INLINE (nested class defined out of the quest class like CEntranceGuard;
   ctor + Alloc + Main in class; add-only, no assert moved) + the bandit/hostage TU skeleton (v/c1.cpp): DIFFER(2796v2755) 20 hunks.
2. + FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY (retail expands the by-value CScriptThing copy at 0x00CF0DF8; the old draft had it):
   v/c2.cpp = differ/00cf0d20.cpp, DIFFER(2821v2755) 10 hunks. The whole body (all 8 MovieBase dtor sites, movie vtable in ebp) now
   matches; the old 503-line residue is gone. b0 (old draft) no longer compiles against the current header (CEntranceGuard2 is
   only forward-declared there; the old overlay is prior/2026-11-07_linux_hand836__hdr__...).
## Residue (exact)
- Exit pads: retail has 2 `ret`s; every movie-scope return pad ends `lea ecx,[movie]; jmp 0x00CF17CA` into ONE shared tail
  (call ~CBaseObject 0x0099A430; lea ecx,[esp+18h]; call ~CScriptGameResourceObjectScriptedThingBase 0x007E74D0; pops; ret).
  Ours duplicates that tail into each of the 4 pads (5 rets): +66 bytes. Plus one store order at the normal exit (0x00CF16DD:
  retail stores [esp+20h],[esp+24h] then the GROBase vtable; ours vtable first).
- The hostage row 0x00D07E50 (matched) has 5 rets in retail, i.e. retail duplicated there; here it did not. So c2's
  epilogue/tail duplication decision differs per function; the 2026-11 notes saw the same residue under /d2inlS20.
## Next
- Find what bounds c2's tail duplication (pad count, function size, a /d2 switch) -- compare a landed register_scripts Main whose retail
  shares one tail among >=4 movie pads; then the normal-exit store order.
- Landing needs the landed Alloc row 0x00CF0C40 ported onto the opt-in (as 0x00D07D20 for the hostage).
