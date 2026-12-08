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
