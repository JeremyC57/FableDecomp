# K_LEFT_2 leftover names of the original lists: READY, 6 rows; graded and tested 2026-12-23 (SR29)

Names of NOCLOSE_1525.tsv that need only their home row or one caller. No header edit. Lands after B_STRONG_35 (p9_b7/k35s) because of 00859a70.

- **00401400** = `??_I@YGXPAXIHP6EX0@Z@Z`, the vector destructor iterator that VC7.1 writes itself in objects without /EHsc. The row gives the compiler an array to destroy (marked harness in an anonymous namespace); the pick-any copy is the retail body. The kind goes from strong to pick-any; the landed objects that hold a copy are compared: 213 of 217 are EQUAL (26 of 28 in the first round, 187 of 189 in the second). Four unwind rows (0121a7ca, 0121f86f, 01228ed8, 0122a20a) hold a 42-byte form with a frame pointer: the compiler's own text at their size option, with the same steps (pointer to the end of the array, count down, step back by the size, call); they have lines in K_LEFT_2_DIFFCOPY_REF.tsv. In 00c698a0, 00c75a00 and 008faf70 no copy is in the object. 00cbfb7d (74,778 bytes) is not compared: its compile does not finish within my 20 seconds, so the gate's own comparison (step 6b) is the check for it.
- **004e366b** = `std::__destroy_aux<NCreatureHitNotification::CFlash*>`, an instance of the shared STLport template. self_symbols.tsv has this name already, the source did not define it. Its call of 004db5bb takes the real `~list<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry>`. The old test declared the stand-in names: new text src4t/004e366b_test.cpp.
- **00472033** = `std::vector<EOpinionAttitudeType>::~vector()` (FableWin.pdb has the function; found by B4 too): a tail jump to `~_Vector_base` 00472038, which it now binds by that function's name. Text src1/00472033.cpp. The generated name `_ForwardCall_00472033` goes, so its line leaves descriptive_names.tsv. Strong becomes pick-any. Twelve landed rows (0067c370 0067c4d0 0067c520 0067c6d0 0067c720 0067c7e0 0067c8b0 0067c9f0 0067ca70 0067cb20 0067d610 0067d6b0) hold a 14-byte copy: each of the twelve HEAD objects was read, only the copy's own .debug$F record names it, no code or data does, and the 14 bytes are exactly those of 0x00472038.
- **0047200d** COpinionDeedReactionDef's deleting destructor, the only caller of 00472033: destroys its member at +0x3C as that vector (was the private COpinionDeedReactionDef_Member_dtor); the old test defined that name, new text src4t/0047200d_test.cpp. Its own name stays in this plan; the ??_G name needs a header opt-in and vtable work (B4's draft p9_b4/k_lo/t/0047200d.cpp).
- **00615520** = `std::_List_base<const CThing*>::_List_base(const allocator&)`, shared STLport text. Strong becomes pick-any. DIFFCOPY_OK: row 0064dd9a uses its own 27-byte copy, same source text (stlport/fable_containers.h) compiled for size (`and [esi],0` for `mov [esi],0`).
- **00859a70** calls 0085b720 and 00856780 by the names of their rows. The text is B_STRONG_35's text of the row with these two calls changed (saved as src4/K_STRIKE/00859a70_k35s.cpp); if that kit is still open, B7 can take this text instead and the row leaves this plan.

Copies: one used differing copy, the one of 0064dd9a; twelve unused ones of 00472033. Gate lines for all 13: ORIG_OPEN/K_LEFT_2_DIFFCOPY_REF.tsv.
Closes by OPEN.tsv: 00401400 00472038 00615520 00856780 0085b720 (5). 004e366b had one name already and only its source changes.
Claimed by B: all rows, except that 0047200d stands in the B_LEFTOVER_1 list of B4.

Rows (6):

- 00401400 `<plans>/src4/00401400.cpp`: MATCH; test PASS; new self ??_I@YGXPAXIHP6EX0@Z@Z
- 004e366b `<plans>/src4/004e366b.cpp`: RELOCATION_MATCH; test PASS (new text src4t/); self stays
- 00472033 `<plans>/src1/00472033.cpp`: MATCH; test PASS; new self ??1?$vector@W4EOpinionAttitudeType@@V?$allocator@W4EOpinionAttitudeType@@@std@@@std@@QAE@XZ
- 00615520 `<plans>/src4/00615520.cpp`: RELOCATION_MATCH; test PASS; new self ??0?$_List_base@PBVCThing@@V?$allocator@PBVCThing@@@std@@@std@@QAE@ABV?$allocator@PBVCThing@@@1@@Z
- 00859a70 `<plans>/src4/00859a70.cpp`: RELOCATION_MATCH; test PASS; self stays
- 0047200d `<plans>/src1/0047200d.cpp`: RELOCATION_MATCH; test PASS (new text src4t/); self stays

Names that become equal to the original (9): 00401400 0047200d 00472033 00472038 004db5bb 004e366b 00615520 00856780 0085b720.

Lines table: `<plans>/K_LEFT_2_lines.tsv` (6 self, 6 source, 6 test, 5 call, 9 move). lmpre.sh: 0 new models, OK. closes.py: no name that is right today becomes split.
