# runs/sg (DEF53): 0x0047E196 CTCInGameMenu::SaveGame -- the frame-pointer ??_G copies fixed (Q52-3 needs no exempt shape)
- Q52-3 asked whether another copy in the object is EQ only under /O1 /Oy-. It is not (evidence/Q52_3_MATRIX.txt): compiled /O1 /Oy-, /O1,
  /O2 and /O2 /Oy-, every copy EQ under /O1 /Oy- is also EQ under /O1, and /O1 makes ??0_List_iterator_base, placement new and the base
  ??_G EQ as well. The shared-header probe TU at /O1 /Oy- does reproduce d7f26ae05d81 / 6e2bea93edfa, but the flags were the model's,
  not retail's: retail's TU omits frame pointers outside SaveGame.
- Fix: `// Flags: /O1` (was /O1 /Oy-); the row already puts optimize("y", off) before SaveGame, and now optimize("y", on) follows it; plus
  the SLONG inline-dtor opt-in (the SLONG copy was also out of line). Leaf unchanged: RELOCATION_MATCH PASS ns + strict.
- pk: HEAD 7 EQ / 2 NEQ -> new 9 EQ / 0 NEQ (main-repo bindings identical); simulated binding 4 NEQ -> EQ (base + SLONG ??_G, now /Os
  b74d9e1c349c; ??0_List_iterator_base; ??2 placement new), 0 EQ -> NEQ. NOADDR pick-any copies change shape (frame pointer dropped);
  none has a bound address. relsym 0; ppcheck same; vtgate2 / vtmi BAD -> OK. The catalog CompilerFlags change to /O1 (payload flags).
