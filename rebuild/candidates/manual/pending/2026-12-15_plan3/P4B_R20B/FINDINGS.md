# D5b CCountedPointer<> dtor route: scope and stop (P4B_R20A / P4B_R20B, agent B round 20)

Measured on the census at ef39827c7d (`$S/census/out/census/_obj_rec.json`), FableWin.pdb / Ego_d module streams (ghidra_out), retail Fable.exe.
Tools: `$S/p4b/r20/scope20.py` (scope20.tsv, pin20.tsv, gaps20.tsv), `r20/adj.py`, `p4b/r14/callers.py`.

1. **Caller route is empty.** A retail E8/E9 rel32 scan finds callers for only 5 of the 660 D5b `CCountedPointer<>` records (0x00A6EAA0,
   0x00A8D200, 0x00A6EA10, 0x00A8D1C0, 0x00A319A0, all called from 0x00A8B990); no landed row binds any of them; 4 have an absolute 32-bit
   occurrence anywhere in the image. The copies are unreferenced COMDATs: only round-15 ruling 2's evidence (module name set + anchors) applies.
2. **The PDB name set is short.** Retail holds 683 `~CCountedPointer<T>` copies (identical 53-byte bodies apart from the operator delete
   rel32): 96 with a real T (95 of them in FableWin's set) and 587 placeholders. FableWin.pdb lists 419 dtor Ts in all its module streams
   (each in exactly one module); Ego_d's carved streams and Ego_r add none. So at least 264 retail copies have a T that no PDB lists.
   (FableWin's streams also hold VC10 Dinkumware names, e.g. `forward`, `_Cons_val`: a later rebuild of the game.)
3. **Per-TU scope of the 587 placeholder dtors** (TU = both nearest anchors are agree_pdb rows whose PDB spelling FableWin lists in one
   module, the same module): single T and one copy 7; count-equal 37 (6 TUs); count-not-equal 297; TU undecided (anchors of two
   different modules) 231; module with no dtor list 15.
4. **Per anchor gap:** one copy and one unplaced candidate ordinal 34 (24 in P4B_R20A, 4 here plus 0x00AE4C90 counted as single; 0x009D19A0 / 0x009D1F50 both pin to
   CBankStateBlock, conflict; 0x006126A0 pins to a std::vector T; 0x004D76B8 RESERVED; 0x00834DA0 header gap;);
   k copies with exactly k candidates (k > 1): 14 (all placement guesses here); no match 308.
5. **Order control** on the 96 placed copies: FableWin module order equals retail address order in 16 of 19 modules with two or more
   placed copies; it disagrees in main_game_component, thing_creature_base, engine_landscape_map. Module order alone is no proof.
6. **Adjacency control** on the 96 placed copies: the next row is a CCountedPointer member of the same T 12 times and of another T 31
   times (prev row same T 38 times). Neighbour T is no proof.
7. **Stop (coordinator ruling, round 20):** the remaining ~520 placeholder dtors have no T that two sources tie to them; they stay
   documented stand-ins (no guessed T). Yield of the route: P4B_R20A 24 + P4B_R20B 22 = 46 moves (32 agree_pdb, 14 agree_descriptive).
8. **Negative check found by the gate:** 0x007E7130 (single-T CScriptGameResourceObjectScriptedThingBase) stopped at 6b because landed
   0x00CBFB7D calls a different (66-byte, Validate form) ~CCountedPointer of that T, so count-equal alone named the wrong T there. The
   single-T kind is therefore weaker than the pinned kind; the 4 single-T rows of P4B_R20B passed 6b (no landed definer differs).
