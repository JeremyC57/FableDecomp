# Run 18 (B12A) -- R1 port: v/r2.cpp + /d2inlT64 DIFFER(2126v2078) 6 hunks (= the record best, now in the R1 form); 5 grades total
- Body in class: hdr/engine/CQ_WhiteBalverineWWScript.h add-only FABLE_RETAIL_CQ_WHITEBALVERINEWWSCRIPT_SPAWNBALVERINES_INLINE (FableWin
  register_scripts.obj S_FRAMEPROC `has eh | marked inline`). Devices dropped: row-local template<> ctor/dtor specialisations, bare
  __forceinline GetPos, row-local ~CScriptThing; replaced by shared opt-ins FABLE_RETAIL_NOSTRO_CREATURE_GENERATION_PASS30 (inline GetPos),
  FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31 (inline ~CScriptThing), FABLE_RETAIL_GRAVEYARD_SKELETON_MOVIE_CLEANUP_PASS31 (CCountedPointer<Movie>
  dtor declared: retail calls 0x006E7AB0; without it ~MovieBase grows, is called, and the frame slots move: r1 T64 DIFFER(2082v2078) 77 hunks;
  probes o1/o2 isolate it). Map ctor/dtor are called by c2 itself at T64 (no declaration needed).
- Trace: in-class form all H (50/50 stock, 49/49 T58) -- not compile order. T sweep on r2 (T58..T70): T64 is the smallest with ~map called.
- COORDINATOR DECISION NEEDED: the one-row TU emits the in-class SpawnBalverines only through a helper that takes its own address
  (`GetSpawnBalverines`, marked scaffolding; materialises no callee). R2's sanctioned helper is Alloc's address only; SpawnBalverines is
  non-virtual, so the vtable chain would need the quest's Main in class too (another row). Is the self-address helper allowed?
- T63 traced: ~map still expanded (H1H1), so T64 is the smallest traced T (T58-T64 range) that calls it.
- COORDINATOR DECISION 2: the CCountedPointer<Movie> dtor specialisation is not gone, it moved to HEAD's shared
  FABLE_RETAIL_GRAVEYARD_SKELETON_MOVIE_CLEANUP_PASS31 declaration (retail calls 0x006E7AB0); without it r1 = 77 hunks. R1 says drop the
  specialisations: is the shared-header declaration acceptable?
- pin_asserts.py pinned 2 asserts in hdr/engine/CQ_WhiteBalverineWWScript.h AFTER the r2 grade (line-number pins only); regrade before landing.
- Residue unchanged in kind from run 17's T58: three zero stores, the ~CScriptThing pad / slot-0x5EC block out of line, epilogue duplicated.

# 0x00E19560 CQ_WhiteBalverineWWScript::SpawnBalverines (B12A run 16) -- 0 grades, classification only
- R1 evidence: FableWin.pdb register_scripts.obj line table puts SpawnBalverines (0002:0216C2F0) in q_whitebalverineww.hpp
  (00d07e50/fw/mod11_lines.txt line 11911): an in-class body, compiled lazily in retail's register_scripts.obj.
- Trace of the record draft (00ddd430/binl/wb_a0.txt, out of class): all 50 decisions on the heuristic path (H). The recorded residue
  (seh_soldier STB ctor expanded where retail calls 0x007E72A0; ~CScriptThing expanded at the in-while exit where retail calls 0x004AA840)
  is (hypothesis: any out-of-class row traces all-H) the same family as 0x00DDD430: which callees retail had compiled before this function decides H vs B per callee
  (00ddd430/BLOCKED.md). Expect object mode or a scaffolding ruling; check with the in-class/out-of-class trace pair first.
- Draft devices to drop before any landing: `template <>` dtor/ctor specialisations of CCountedPointer<Movie> and the cast map,
  bare `__forceinline` GetPos.

## B12A run 17 (2 grades): NOT compile order -- a /d2inlT58 budget residue on the H path; author normally
- Trace pair (binl/tr2.sh, HDR=hdrempty): out-of-class record draft (a0) and the same body as an `inline` definition whose address is
  taken by a non-inline function (v/t_inline.cpp, diagnostic only: retail's Main takes &SpawnBalverines for its CSpawnedFunc): BOTH all-H,
  identical decisions. So the R1 in-class form should also decide on H here (unlike 0x00D886B0, whose in-class Main is emitted via the vtable).
- T sweep (traces a0_T30..T70): STB ctor H1H0 at T30..T55; ~CScriptThing expansions drop to 3 at T58..T65.
- Grades: /d2inlT30 DIFFER(1951v2078) 84 hunks; **/d2inlT58 DIFFER(2126v2078) 6 hunks** (record default 2159v2078).
- T58 residue: (1) ours stores three zeroes at [esp+9Ch]/[A4h]/[A8h] (0x00E199C8) retail does not; (2) retail stores vtable 0x01238C8C at
  [esp+14h] in a dtor pad where ours stores 0, and keeps that pad / the slot-0x5EC call block out of line (jmp back), ours inline;
  (3) ours duplicates the epilogue (two calls + ret) where retail jumps to the shared tail.
- Next: R1 port (body in class in engine/CQ_WhiteBalverineWWScript.h behind an add-only opt-in; touches an A-area script header), drop the
  draft's `template <>` CCountedPointer<Movie>/map ctor-dtor specialisations and the bare `__forceinline GetPos`, re-trace at T58, then
  identify the 0x01238C8C object (which dtor sets that vtable) and the three-zero object.
