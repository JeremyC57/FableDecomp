# 0x00C72D00 (vtable 0x012BEE40 slot 3; SDK name CSalOpenALVoice::SetBuffer per CSalBaseVoice.h order / Codex rank 19) -- B12B run 17

Retail invariants (dis_all.txt):
- (a) item path returns the SetSourceProperty value straight from edi (`mov eax,edi`), own epilogue;
- (b) GetProcAddress import hoisted into ebp, SourceId cached in edi (reloaded before SourceStop);
- (c) `xor ebx,ebx` at the top, returned only on the clear-buffer path (`mov eax,ebx`); a second zero in edx
  (`xor edx,edx; cmp eax,edx`, the three queue stores, `push edx`); streamed path returns `xor eax,eax`.

Family table (22 grades this run):
- a0 hand634 draft (merged `result`, one register): 256v256, 17 hunks. h1/h2 (result int / unsigned long), d4 (copy before test): same.
- b1/b3/b4/c3/f1/e3 (three separate returns, the item path returns its own value): 263-265. The /FAs listing of b1 (not a grade) has
  (a) and (b) exactly; the zero is folded: no ebx, no edx zero, 7-byte immediate stores. So retail = b1 layout + a zero c2 did not fold.
- c1/c2/d2/d3/e1/j1 (`long hr` local, `result = hr` at the end of the item block, merged return): 258v256, 13 hunks. Has (c) and
  the edx zero; misses (a) (`mov ebx,edi` ... `mov eax,ebx`) and (b) (import edi, SourceId ebp).
- c4/d1/e2 (inverted `if (!item)`, item block last): 258v256, 10 hunks; wrong block order, same copy and swap.
- f3 (second `result = 0` in the stop block): 275. b2 (context reference): 256, no change; e1/e2 (SDK-style nested GetALProcAddress): no change.
Open question: what keeps the top-of-function zero alive while the item path returns its own value (b1 layout).
No SDK statement form is on the lane: Codex's SetBuffer source (745-file OpenAL integration) is not in the repo, and the GameCODA 2.10
SDK tree ($S/sdk/gamecoda, FINDINGS_LOG 2026-11-19) is not on this lane. GOTCHAS 452 says to use it first for CSal* rows.
