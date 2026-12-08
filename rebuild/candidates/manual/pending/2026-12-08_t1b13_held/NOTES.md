# Agent T1B13 notes (2026-12-08)

## Count
1 row through vland (0x00D0FE80, RELOCATION_MATCH by the do-while lever, then WITHDRAWN); 0 matched; 3 held: 0x00D0FE80 and 0x00D109F0
(compile order proven, R-T1B13-1), 0x00D767F0 (frame-slot residue). 3 of about 12 rows attempted.

## Tools (in $A)
- t2/ = T1B12's t2 retargeted (agentT1B13, prefix T1B13_). Changes: cmp.sh / rc.py honour SCR (per-job scratch dir); fas.sh prints
  raw /FAs offsets with FB=0.
- t2/cs2.py <obj> <leaf> <retail r-file>: call-sequence diff with retail call targets mapped through reloc_bindings / self_symbols
  (no name-normaliser noise; 0x00D109F0's T1B11 draft shows exactly one site: retail 006e7ab0+0099a430 v ours 006e7b80).
- t2/fv.sh <tpl> <name> <addr> <len> <func> KEY=VAL..: template variant + compare (+ TRACE="names" inline trace); t2/psweep.sh parallel.
- inl/ = hand883's c2 plain-inline decision tracer (inl.py / inl_host.py / an.py) retargeted: `inl/inl.sh <src> <tag> <func>`, then
  `inl/fq.py <json> <func> [name..]` prints per site r (+ expanded / - called), static frequency f and score sc. c2 expands iff sc < T
  (T = 74 at /O2 here). binl/ = account B's budget/heuristic path tracer (all decisions in 0x00D109F0 are heuristic-path).

## 0x00D109F0 BanditKingMissionProcess (T1B11 draft, 3860 v 3890, frame 0xAC v 0xA4)
- The only call-sequence residue: Theresa cut-scene block movie dtor (retail expanded, ours calls 0x006E7B80).
- [SUPERSEDED by R-T1B13-1: the split is c2's budget path (compile order); the frequency analysis below only describes the
  heuristic-path emulation.]
- Trace of the draft: Theresa block f = 0.0059; movie dtor c1 19 sc 479; handle (STB) ctor c1 20 sc 504; map ctor c1 48 sc 1211.
  Retail calls the STB ctor and map ctor there and expands the movie dtor: the threshold must sit between the 19 and 20 cost scores.
  sc ~ a + b/f per callee: movie dtor 16.5 + 2.70/f, STB ctor 16.5 + 2.885/f -> window f in (0.0470, 0.0501] at T=74.
  T1B11's "not frequency or budget" is wrong: it is a threshold near-miss at a far too low frequency.
- Intro block f = 0.25 (map ctor sc 68 expand, map dtor sc 85 call: window (0.22, 0.288]).
- Frequency levers measured (PR probes = diagnostic inline calls): each `if (T) return;` halves; the health while loop exit halves;
  `do { if (T) return; } while (0)` INSIDE a loop keeps the loop exit unhalved (x2) but raises the in-loop return site (timer loop:
  ~vector at its return 0.19 -> 0.84, expands); the FOR guard on the health loop x1.5; walls loop unguarded x2.5 v guarded x1.5 (but
  expands ~vector at its exits); `do { cut-scene } while (0)` round the Theresa block x10 (0.0059 -> 0.0586: STB ctors then expand);
  `for (;;) { if (!c) break; ... }` = the while loop (same IL frequencies).
  Diagnostic dg1 (no IsAlive if, no TE after the health loop): f 0.0469, movie sc 74 v STB 78 -- one unit short of T.
- No /d2inlT in 40..150 (sweep 40,50,55,59,62,65,70,80,100,150) matches on the draft.
- Sweep of 256 loop-guard / inner-TE-form combos (scratch/sw1.txt = logged failed plain shapes): none reaches 3890; best = draft (cs 3).
- Plain inline ~CCountedPointer<MovieBase> (no declaration): movie dtor c1 ~60, called at the intro too (worse).
- [SUPERSEDED by R-T1B13-1: the do-while only emulates the budget-path split; both rows HELD] Former fix for the movie-dtor split (both rows): the movie scope as `do { CScriptGameResourceObjectMovieBase movie; ... } while (0);`
  (from the movie declaration to the end of the cut-scene statements, inside the cast scope). c2 gives a do-while(0) body x10 static
  frequency: the movie dtor at the scope end is expanded (0x00D109F0 Theresa f 0.0059 -> 0.0586, sc 62) while the handle ctors and the
  cast-map ctor before it stay called (sc 504 / 1211). 0x00D109F0 (tplM.cpp, M1..M4): size 3890 EQ, call sequence EQ; frame 0xAC v 0xA4
  and 29 slot pairs left. 0x00D0FE80: the same wrapper round the hostage-kill block (block 3) expands its movie dtor (f 0.0671).

## 0x00D0FE80 ProcessHostageCutscenes -- b1 WITHDRAWN, HELD (R-T1B13-1); the do-while match below is reference only
- tplB.cpp M1/M2 (blocks 1-2: movie decl .. Gate3Open = true) + D3/D4 (block 3) as do { } while (0) + SCRIPTEDTHINGBASE_OUTOFLINE_CTOR: EQ 2921.
- Opt-in probes: dropping WIDESCREEN / MOVIEBASE FORCEINLINE_CTOR stays EQ (dropped); dropping STB FORCEINLINE_ASSIGN 2825, CCOUNTEDPOINTER_ASSIGN_DECL_ONLY 3220.
- Sibling check: the do-while round 0x00D0F640's movie scope does NOT replace its T59/forceinline/inline_depth devices (2177 / 2280 / 2126 v 2101).
- binl: ours all callees heuristic path (112 H). B12A run 16 (compile-order model) -> RULINGS_NEEDED.

## R-T1B13-1 (coordinator test): compile order proven
- binl/binlf.py: B's binl hook + force (c2 0x1078CFCA `test esi,esi ; je 0x107284A3`; esi=0 = callee not yet compiled -> budget path).
  NB decisions are logged BEFORE their function's pipe event (an.py groups pending decisions under the next pipe).
- 0x00D0FE80 plain form (src/d0fe80/plainc.cpp, T1B10 opt-ins) 2870; forced ~MovieBase -> B r=1 at all 3 sites -> EQ 2921. HELD.

## 0x00D767F0 DoConversations (T1B12 v7: size EQ 2884, frame 0x94 EQ, 8 slot pairs)
- Layout (B = esp after push ebp/edi): retail guards B+0x10, talkingPoint B+0x1c, string-temp slot B+0x28, prisoner B+0x2c;
  ours (relative to guards): T4 temp group +0xc, talkingPoint +0x10, prisoner +0x1c. Retail ranks the temp slot above talkingPoint.
- Logged, no change (8 pairs): `IsAlive() == false` (i2), `(CScriptThing)` cast on the assignment (i3), reinterpret_cast on RemoveThing (i6),
  header-style IsAlive / GetDataString bodies (j1, j3, j2). Code changes: reinterpret_cast on IsAlive (i1 2880) / GetDataString (i4 2848),
  prisoner default + assign (i5 2980).
- binl: 165 H / 2 ? (??4CScriptThing forceinline) in the leaf.
- binlf force-all / force-accepted (budget path): 4140 B, 234 B-path accepts (raw-IL nested inlines) -> retail did not compile these
  callees uncompiled; the frame residue is not the all-budget compile order. HELD (HELD.tsv).

## Not attempted (context): 0x00D27D20, 0x00E8D2D0, and the T1B3-held seven.
- Oracles (advisor follow-up): 0x00D767F0 plain-inline operator= forced to budget = 2884, same 8 slot pairs (not the cause).
  0x00D27D20 plain-T + ~CScriptThing forced to budget everywhere = 6296 B (cap exhausted): not all-budget; mixed order untested.
