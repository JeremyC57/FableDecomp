# STATE_MCH (2026-12-19)
Env: source $S/p8_mch.env. Tools: tools/ (MC4's mkkit.py / gate.sh / finish.sh / try.sh retargeted to wt_p2_root; q2.py from MC2).
## Hold 1 0x00CDD050: SOLVED at leaf level (h1/a1.cpp RELOCATION_MATCH 22): lever = the inline body of CPersistTraits<bool>::TransferIn (text of row 0x00403FF0)
visible in the TU; then VC7.1 homes the traits object in the dead index slot and tail-calls. TODO: pk copy check, kit MCH_PERSIST_2, gate.
## Hold 2 0x007A4660: not started. ## Hold 3 0x00D95910: not started. ## Hold 4 CARDDEF: plan to main pending.
- PERSIST_2 GATES_PASS 4a7bf91e06, handed back. CARDDEF: main approved option A (decl edit in 0x004FA1A8, no slot); kit MCH_CARDDEF_2 built from k4/ (spec.py + post.py), gating.
- MCH_CARDDEF_2 GATES_PASS de4207c075 (owner 0x004FA1A8 ported to shared headers + erase decl opt-in), handed back.
- Hold 2 0x007A4660: h2/ (try.sh, gen*.py). FINDING: an unreferenced label before the setter in the object loop (h2/b6.cpp) = RELOCATION_MATCH -> retail has a basic-block boundary there. Looking for a natural source that leaves one (n8 if(object) also orders lea first but adds a test).
- Hold 2 attempts so far (h2/, all 2284 B, same lea residue unless noted): n1 pointer for all three uses; n2 reference before setter; n6/n7 receiver through *oit (2300);
  n8 if(object) block (lea first, +test, 2300); b1 if(false){}else block; b2 do/while(false); b3 if(true); b4 switch(0); b5 for(;;)break; b6 UNREFERENCED LABEL = RELOCATION_MATCH;
  b7 block; b8 double static_cast; b9 ?: copy; b10 &*object; b11 extra vector local; b12/b13 if(false){}else on single statements; c1 empty if IS_THING_ALIVE(PTarget) (2332);
  c2 empty if(IsZTargetting); c3 two-return selector (2300); c4/c10 debug-cast second local before setter; c5/c6 empty inline calls; c7-c9 while/if/do false;
  d1-d5 optimizer-folded conditionals; d6 one-pass for (2336); d7 object==parent (2300); f1-f5 FABLE_RETAIL_ASSERT dead arm / cast assert; g1-g7,g9 inline early-return wrappers,
  empty switch(SpellLevel); g8 try/catch (2412). /Od layout probe: local names change VC7.1 /Od slot order (name-hash), so donor frame order is no evidence.
  Ruling asked from main: land with label (scaffolding) or final hold.
- Hold 2: main ruled B (label not landable). FINAL: HOLD_007a4660.md written, FABLE_HOLDS line updated. Now hold 3 (h3/, try.sh, bis.py unit bisect).

## MCHb (Opus successor, 2026-12-19 09:47)
- Took over from MCH. Hold 2 0x007A4660 already FINAL (HOLD_007a4660.md complete, FABLE_HOLDS line `FINAL (MCH)`); re-checking only for a retail-evidenced shape.
- Hold 3 0x00D95910: read MCH's h3 variants (no notes left). Findings from the outputs: base = MC2 near-miss (ndiff 30). The heroBehind
  statement is sensitive: w7/x16/y1/y2/w4 (named float my_distance) 6238 B ndiff 10; t8 (game local + my_distance + junk if) ndiff 6 with
  retail's ebp=3 allocation; t2 (semantics changed) ndiff 7. Base already loads Game into ebp before the first GetDistance (as retail).
  Next: new attempts in h3b/ (one heavy job at a time).
- 10:05 HOLD 3 SOLVED: h3b/e0.cpp (base + donor's duplicated SetEntityAsRegionFollowing(GetHero, Me, true) in both arms of the
  boy.IsAlive() if/else in the MsgOnRegionLoaded block, FableWin 0x037D25C7 / 0x037D26B6; retail tail-merges them) = RELOCATION_MATCH.
  e1.cpp = same + donor block order (a1), move-to-position macro (b1, siblings 0x00E07640), WAIT_UNTIL-style `while (!(c))` waits (c1): also RELOCATION_MATCH.
  Attempts before it (h3b): a1/a2 donor arm order, j1-j9 junk-position discrimination, k1-k9 code-free boundaries, b1/b2 move macro, c1 wait spelling: no change.
  Next: kit MCH_JAMES_1 (model: MC2 mkkit_ny1.py, Nymph same header).
- 10:20 MCHb: KIT MCH_JAMES_1 built at $MC/kits/MCH_JAMES_1, KIT_MCH_JAMES_1_GATES_PASS at base 5e4add26dc (gate run 4).
  - Run 1 fixes: FABLE_RETAIL_CSPAWNEDFUNCBASE_DTOR_DECL_ONLY.
  - Run 2 fixes: FABLE_RETAIL_CSPAWNEDFUNC1_CALL_PROCESS_PASS33, plus a NAME_FIX for 0x00D97360 (the SuspendableProcess spelling).
  - Run 3: VT_ACCEPT, since the NScript tables have no RTTI (vtnortti plus a hand check of 0x012D613C).
  - Handed to main. FABLE_HOLDS 00d95910 is marked SOLVED. INFLIGHT cleared.
  - Hold 2 0x007A4660 stays FINAL (MCH). MCHb checks were appended to HOLD_007a4660.md: the donor loop is straight-line with no tail-merge candidate, and 0 goto/labels appear in the 152 CTC*_FrameUpdate rows.
- MCHb DONE: both holds are resolved (hold 2 FINAL, hold 3 as a kit).
