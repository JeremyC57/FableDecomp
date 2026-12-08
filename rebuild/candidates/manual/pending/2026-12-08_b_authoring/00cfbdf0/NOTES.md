# Run 6 (B12A, 2026-12-08) -- best v/t7.cpp DIFFER(2306v2317) 7 hunks (16 grades total)
- Overlay checked against today's repo headers: both overlay files are the current repo header + this row's add-only section
  (diff shows additions only) -> no rebuild needed. Baseline regrade t7: unchanged.
- Residue re-read (retail 0xCFBF90..0xCFC280): the ConvDelay test block (0xCFC07A) is a JOIN of the DiggingFlash arm fallthrough and
  the `DiggingFlash != 0` jne at 0xCFBFB8. Retail: DiggingFlash ebx piece = loop head .. its test (push ebx 0xCFBFAF); the arm's
  SetTimer(8) reads eax from memory; the join block starts a NEW ebx piece for ConvDelay (0xCFC080, refs: GetTimer push + exit copy
  0xCFC613 `push ebx; Deregister; jmp 0xCFC637`); DiggingFlash reloaded into ebx in the loop-test block (0xCFC280). Ours: the arm's
  SetTimer reloads DiggingFlash into ebx and that piece runs on through the join (ConvDelay read via edx), reload at the end of the
  ConvDelay arm (before `xor ebp,ebp`). Pure split-piece choice; no source/FableWin difference left to test (run 5 matched FableWin's
  statement, exit and local order). Recommend routing to B12F.
# Run 5 (B12A, 2026-12-08) -- best v/t7.cpp DIFFER(2306v2317) 7 hunks (same residue); 14 grades total
- Overlay rebuilt on the current repo CIsThingAlive.h (CALLED_THING_COPY present) + this row's NECROPOLIS section (plain inline ctor,
  forceinline depth-0 dtor). t6 = repo CALLED_THING_COPY + a depth-0 forceinline dtor: DIFFER(2322v2317) 16 hunks (worse): kept NECROPOLIS.
  CQ_AwakeningTheOracleScript.h overlay: the rest of the header is still identical to the repo (only the CNECROPOLISGHOST section added).
- NEW evidence: FableWin.pdb module 11 (section contributions: Main at 0002:32425232; `llvm-pdbutil dump -symbols -modi 11`, fw_mod11.txt):
  function scope this, DiggingPoint, _Fail_Val (TRetVoid); block {GhostStandsHere}; loop block {ConvDelay, DiggingFlash,
  {HLStyleConversationIndex (long)}, {GhostStandsHere, {i (long)}}}. No local for the predicate: SetPredicate(CIsThingAlive(Me)) is a
  temporary. t7 (temporary predicate + `long i` + HLStyleConversationIndex) and t8 (names + long i): same bytes as t1 -> t7 is the best source.
- Residue read (retail v ours, register only): retail's DiggingFlash arm uses ebx for CreateEffect's vtable (both), then retail reloads
  DiggingFlash into eax for `DiggingFlash = 8` (0xCFC06B) and gives ebx to ConvDelay (GetTimer push 0xCFC086 .. exit copy 0xCFC613, which then
  jumps into the shared tail 0xCFC637); DiggingFlash is reloaded into ebx at the END of the loop-test block (0xCFC280, back edge). Ours loads
  DiggingFlash into ebx at the SetTimer and keeps it across the ConvDelay test to the join at the loop test (0x47C, before `xor ebp,ebp`),
  so ConvDelay stays in memory and its exit copy merges fully into 0xCFC624's (the 0x11-byte gap). FableWin's statement / exit order
  matches t7 everywhere (0x0367B768.. CTimer ctors, while head 0x0367B77D, ??4CTimer then ??8CTimer at 0x0367B8F9/0x0367B903).

# 00cfbdf0 CNecropolisGhost::Main -- B12A run 4 notes

Best: v/t1.cpp (= t4/t5 same bytes class) DIFFER(2306v2317), 7 hunks. Copy: differ/00cfbdf0.cpp. 10 grades this run (count_grades.py).

## What moved it
- Header overlay hdr/ (see hdr/README.md): CNecropolisGhost class in the CQ header; CIsThingAlive opt-in with an inline ctor and a
  FABLE_FORCEINLINE dtor under `#pragma inline_depth(0)`: outer predicate dtor expands, nested ~CScriptThing stays a call
  (0x004AA840). This was the "one cause" of the old 303 masked difflines (2278v2317 -> 2306v2317).
- FableWin.pdb statement order (fw_named.txt, Main at 0x0367B510): outer `for (;; Game->NewScriptFrame())` with the
  IsActiveThreadTerminating() return first, the two CTimers (DiggingFlash, ConvDelay) declared inside the loop, `== 0` via
  CTimer::operator==.

## Measured, no change (do not repeat)
- t2/t3: CTimer inline-set variants (operator= / GetTime / operator== inline vs FABLE_FORCEINLINE mixes): same 2306v2317.
- t4: TRetVoid `_Fail_Val.Return()` returns (FableWin shape): same.
- t5: SetGraveNumber() private inline helper (FableWin 0x0367C770) at both sites: same.

## Residue (register choice only)
Retail: ConvDelay.TimerIndex lives in ebx (2 refs: GetTimer push 0xCFC086, Deregister in the return-path epilogue copy
0xCFC613); DiggingFlash index reloads into eax. Ours: every ConvDelay piece has 1 ref and is left in memory; DiggingFlash piece
#108 takes ebx (c2prio prio 70); ebx reload 0xcfc26c v retail 0xcfc280. The extra retail epilogue copy suggests a different
exit-path shape (a duplicated return path that touches ConvDelay's dtor) -- next lever to look for in FableWin's exits.

## Still row-local (candidates for shared opt-ins later)
CScriptThing ctor/dtor, SetDataString, the CCountedPointer operator= specialisation, `extern pDSTGame`, IsDistanceBetweenThingsUnder /
GFIntToCharString / operator+ declarations, CTimer inline member definitions (00ebfd10 style).

## Next experiment (not run; free checks first, grade only on a mismatch)
- Exits: count and place every IsActiveThreadTerminating() / TRetVoid Return() exit in fw_named.txt against t1. Retail's extra epilogue
  copy at 0x00CFC613 (Deregister with ConvDelay.TimerIndex live, ~11 bytes) points to an exit path the source does not have.
- Accessors: FableWin calls (GetParentScript / GetMasterData-style) that t1 spells as member reads. Same two levers closed 00ee3140.
- Local order: FableWin's init order of the CTimers and other locals against t1's declaration order.
