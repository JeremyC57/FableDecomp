# ESCALATE 0x00671600 CThingCreatureDef::Transfer (B13B run 2, 2026-12-09)

## Grades used
count_grades.py: 3 fg grades (run 1: b0, v1, v2). Plus 13 run-2 off-book compiles counted by the coordinator ruling (5 r13/toy
sources, 8 c2 inline-tracer compiles in r13/binl) = 16. Run 1 also made ~39 r13/toy diagnostic compiles (not counted by the ruling's
run-2 wording; listed in NOTES.md). No new fg grade in run 2: no reasoned variant was left that the notes had not already measured.

## Best source and grade
differ/00671600.cpp (codex p24 draft, /Gr): DIFFER(1449v1450), 2 hunks.

## Remaining diff (0x00671B06, the IsIndestructible bit-7 store; the other ten flag stores match)
  R mov al,[esp+18h] ; mov cl,[esi+148h] ; mov dl,[esi+149h] ; and cl,7Fh ; shl al,7 ; or al,cl ; mov [esi+148h],al
  O mov al,[esi+148h] ; mov cl,[esp+18h] ; ...        ; and al,7Fh ; shl cl,7 ; or ...          (old byte loaded first)
`and al,7Fh` (2 bytes) v `and cl,7Fh` (3 bytes): the 1-byte length delta.

## What was tried (grouped)
- Codex p24: 16 spellings of the bit-7 store (negated guard, conditional, keep-old, byte reads, union, unit mask, ...).
- Run 1 graded: STLport-faithful VALUE_TYPE cast, + ITERATOR_CATEGORY: identical to b0.
- Run 1 toys: flag-block spellings (bool temp(x), assignment, do/while, macro, parens), STLport equal_to forms, IsBinary()==false, extra
  TU functions, statement bisects, filler shifts. CAUTION: chk.sh printed only 3 lines before the shl, so those R/O verdicts are UNVERIFIED.
- Run 2 inline-state probes (diagnostic oracles): retail's inline set (2-arg adjacent_find, unique, unique_copy inline; 3-arg
  adjacent_find, __unique_copy, sort, erase called) is b0's already. With the STLport bodies visible, stock c2 compiles the callees first
  and inlines the 3-arg adjacent_find (not retail); forcing retail's set through c2's own budget path still loses `push ebp` (the
  callee-first order gives c2 the callees' register use). The caller-first order (retail's emission order Transfer < callees) is untested.

## Hypotheses
1. Compile order: retail's TU (thing_creature_def.obj) saw STLport's _algo.c bodies and compiled Transfer before them; the 3-arg
   adjacent_find being called although its stock heuristic inlines it fits a budget-path decision (GOTCHAS B12A run 13, mixed
   heuristic / budget). A rejected inline site may leave different IL (tuple count) than a declaration-only call, which would move the
   c2 region cut that orders the bit-7 loads (MATCHING_PLAYBOOK scheduling regions: the block from the join 0x00671798 is cut at 81 / 81 /
   81 / 65 tuples; the store sits in the last region). If shown, this is BLOCKED class compile_order.
2. A source fact in statements 25..57 that adds or drops a no-code tuple (FableWin mod 29 shows a later, name-carrying TRANSFER macro
   with float default temps; retail's callees take one argument, so the retail-era macro differs and is not recoverable from FableWin).

## Next experiment
With the r13/binl tracer, keep the STLport bodies visible, mark the four STL callees' sites as budget-rejected AND hide their compiled
register use (or delay their compile) so Transfer is compiled caller-first; check push ebp, the 0x00671754..0x00671793 block and the
0x00671B06 load order together. All three reproducing -> BLOCKED compile_order; otherwise look for the tuple source in hypothesis 2.
