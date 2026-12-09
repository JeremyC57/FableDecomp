# 0x00671600 CThingCreatureDef::Transfer -- B13B run 1 notes (2026-12-09)

## Lessons that apply (read first)
1. FableWin (0x01FB3ED0, mod 29 thing_creature_def.obj) agrees with the draft statement for statement: 11 S_BLOCK32 scopes each with a
   `bool temp` (type 0x30), sort / unique / erase call order end-begin, IsBinary inline. No source-shape lever left there.
2. Codex p24 measured 16 spellings of the bit-7 store itself (negated guard, conditional, keep-old, byte reads, union, unit mask, ...):
   do not repeat them.
3. MATCHING_PLAYBOOK "Scheduling regions": c2 cuts a basic block every 81 IL tuples; no-code tuples (0x269 float parens / x87 locals)
   move the cut. GOTCHAS w24C: an instruction order flip ~81 tuples from a block start is a region cut, not a priority tie.
4. Toy compiles (no grade) are the accepted cheap sweep for a scheduling residue (GOTCHAS Q23).

## Residue (unchanged by everything graded): DIFFER(1449v1450) 2 hunks at 0x00671B06
Retail `mov al,[esp+18h] ; mov cl,[esi+148h] ; ... and cl,7Fh ; shl al,7 ; or al,cl`; ours loads the byte first (old in al, temp in cl),
so `and al,7Fh` (2 bytes) replaces `and cl,7Fh` (3 bytes). Only the bit-7 store (IsIndestructible) of the eleven flag stores differs.

## Grades this run (3; cumulative 3)
- b0 baseline (codex p24 draft unchanged): DIFFER(1449v1450) 2 hunks.
- v1 STLport-faithful `_STLP_VALUE_TYPE` cast in adjacent_find / unique_copy; v2 + `_STLP_ITERATOR_CATEGORY` via iterator_traits: both
  identical to b0.

## Diagnostics (toy compiles of our own text and a c2 region hook; never compared with retail, not grades)
- r13/toy/tc.py + chk.sh: compile, read the bit-7 load order (R = retail order, O = ours). r13/sched/reg.py: agent2031's on_dag hook,
  regions of the leaf (b0: block from the join 0x00671798 = regions of 81 / 81 / 81 / 65 tuples; the bit-7 store sits ~18 tuples after
  the third cut, inside the last region; 308 tuples for ~310 instructions, so retail cannot have FEWER tuples there).
- A 10-flag toy (flags only) gives R; statement bisect of the real body: dropping the if-block (or TransferVector + if) gives R, dropping
  the TransferVector alone O; from-statement-N bodies flip non-monotonically (25 O, 30 R, 35 R, 40 O, 42 R, 45 R).
- Neutral (still O, listing identical): STLport equal_to (binary_function base, no ctor), VALUE_TYPE cast, ITERATOR_CATEGORY, `IsBinary()
  == false`, extra parens, flag blocks as `bool temp(x)` / `bool temp; temp = x;` / `do { } while (0)` / the TRANSFER_FLAG macro, an
  extra function before or after Transfer in the TU (so not TU context).
- Named iterator for unique's result (`iterator new_end = unique(...)`) gives R but rewrites the whole navigator block (diff 372 lines):
  not a candidate.
- Shift sweep (k fillers = FOV transfers + stores at statement 25, k = 0..84): R for most k but every filler also re-colours the tail
  (cl/dl, frame offsets), so it does not isolate the cut. Not conclusive. A clean filler would be a no-code tuple; this function has no
  float expression to carry one, and no evidenced statement in 25..57 that could add one was found.
- c2prio on b0 and on the flags toy: the eleven `temp`s merge into two frame symbols (8 + 2 blocks, split after IsIndestructible) in
  BOTH; candidate ids do not explain the R / O difference (this 19 v 17, temp group 13 v 3). Dropped as a lead.

## Status
working, 3 grades. Mechanism: a c2 scheduling / local-allocation tie inside the last region of the join block, sensitive to the tuple
count of the whole block; the source fact that gives retail its count is not found. Next experiment: a hook on the bit-7 OR's operand
choice (which pass orders it) on b0 v the flags toy, then look for a no-code tuple source in statements 25..57 (each Transfer callee's
FableWin overload in r13/fwn.txt v the 1-argument retail callees).

## Late probe (B13B run 1, toy only, no grade)
- Callee visibility. With adjacent_find's STLport body visible but noinline (r13/toy/vis3.cpp, or with __unique_copy too in vis1), the bit-7 store takes
  retail's order (`mov al,[esp+..]` first). But c2 then frees ebp: the prologue loses retail's `push ebp`, and the listing has 13 fewer lines.
  __unique_copy's body alone (vis2) changes nothing. So adjacent_find visibility touches this residue, but not the way retail does. Next: a visible body that still
  lets the vector escape (the retail TU sees STLport's _algo.c), e.g. adjacent_find visible with the iterator pair taken by reference.

## B13B run 2 (2026-12-09): inline-state probes (diagnostic oracles, no grade; 0 new grades this run)
- Tracer copied to r13/binl (host.py / binl.py from pending/2026-12-08_b_authoring/00ee91e0/binl). binl_force.py skips the heuristic call
  (cruder, may leave c2 state inconsistent); binl_bud.py zeroes esi at 0x1078CFCA (site goes down c2's own budget path) and, for REJ names,
  lifts the global cap over 0x88B8 for that one site so c2's own budget check rejects it.
- b0 (declared-only STL callees): every Transfer site heuristic; inline set = retail's (2-arg adjacent_find, unique, unique_copy inline;
  3-arg adjacent_find, __unique_copy, sort, erase called).
- vis6 (STLport bodies visible, stock): c2 compiles callees first and the heuristic INLINES the 3-arg adjacent_find and rejects unique_copy:
  not retail. Retail's TU must have seen STLport's bodies, yet calls adjacent_find: consistent with a mixed heuristic / budget split
  (GOTCHAS B12A run 13), not proven.
- b1 (vis6, 3-arg adjacent_find + __unique_copy sent down the budget path): budget ACCEPTS adjacent_find (size 69, share 1094, cap 1347).
- b2 (vis6, budget path + cap-lifted rejects for adjacent_find / __unique_copy, unique_copy via budget accept): retail's inline set, but
  the prologue loses `push ebp`, as do stock vis3 / vis7 (noinline-visible): the ebp loss tracks "callee bodies compiled before Transfer".
- Narrow finding: with callee-first order (the only order a one-row TU gives, B24A4) the retail inline set does not reproduce retail's
  frame. The caller-first case (retail's emission order Transfer 0x00671600 < 0x00671BB0 / 0x00671BE0 / 0x00672070 / 0x006720B0; address
  order is not proven compile order) is UNTESTED. So compile order is neither shown nor excluded; no BLOCKED.md written.
- CAUTION on run-1 R/O verdicts: chk.sh prints only the 3 lines before `shl ..,7`; when `and ..,0x7f` is scheduled before the shl, the
  first load is cut off (vis7 printed as R but is O: `mov dl,[esi+0x148]` first). Every R/O verdict above that came from chk.sh (bisect
  table, shift sweep, named iterator, vis1-3) is UNVERIFIED; reclassify on which register takes `and ..,0x7f` before relying on it.
  r13/binl/cmp.py diffline counts are noise (immediate spelling, relocated pushes); do not cite them.
