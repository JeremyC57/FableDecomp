# K5 against SR28's drafts of the same rows (O2_12, O2_13), 2026-12-23

Compared by text: src2/<addr>.cpp (SR28) against src_K5/<addr>.cpp (SR24), comments left out. Nothing was compiled for this. "Same names" means the row's own name and the
open names it calls. SR28's drafts of these rows are given up; K5's texts stand.

| row | names | difference | remark |
|---|---|---|---|
| 009b5160 00870750 009fc5c0 008ccd70 | same | none | |
| 00406cc0 | same | a comment | |
| 0098f0e0 | 0098eff0 same; 013bc870 differs | K5: the private static CThreadedFile::Manager from the shared header; SR28: a made-up global | K5 is right |
| 009b4a20 | same | K5: one opt-in, FABLE_RETAIL_CARRAY_PUSHBACK_NOINLINE; SR28: FABLE_RETAIL_CARRAY_PUSHBACK | no difference in the name |
| 009c3ae0 | same (009c3330 protected in both) | K5 also has AllocateBuffer (009c3a60) as protected | K5 is better |
| 009d5970 009d6100 | same (Align 009cbb90) | K5: shared engine/CBankFile.h; SR28: local class | K5 is better |
| 009ce5e0 | same (resize 009d4010) | K5 defines FABLE_RETAIL_CBANKFILE_CRUNTIMEDATA_CTOR and sets the four fields of `blank` again by hand | the constructor of the header sets them already (FableWin.pdb ??0CRuntimeData@CBankFile@@QAE@XZ); in SR28's draft the row matches without the four lines, so they can go |
| 009f1040 | same (operator-- 009f0b50) | K5: CSectionDesc with the fields of Ego_r.pdb; SR28: two placeholders | K5 is better |
| 009ee7b0 009eebb0 009eef20 | same | K5: shared list and engine/CConsoleCommandLine.h; SR28: local STLport model | K5 is better |
| 00880f60 00881010 008810c0 00881150 008811d0 | same (find 008839e0) | K5: shared header of the class, std::set and void* parameters as in the PDBs; SR28: local model, not graded | K5 is better |
| 009e4470 | same (insert 009e4a20) | K5: shared CJoystick and CMaintainedEvent; SR28: local model, not graded | K5 is better |
| 00a669e0 | same (insert 009e4a20) | K5: shared CKeyboard and list, but CInputEvent and CMaintainedEvent still local | 009e4470 takes both from engine/CInputEvent.h and engine/CMaintainedEvent.h: worth one trial here too |

## K5 against O2_12 (16 rows) for the joint build, 2026-12-23 (SR28)

- No row is in both kits; neither kit edits a header.
- 009d5060 (00870750 here, 0086bb60 in O2_12) and 009fc5c0 (home here, caller 009b02e0 in O2_12): the same name in both.
- 009e6270: 009e77e0 of K5 calls ??$__uninitialized_copy with const pointers (PBU), O2_12 (home 009e6270, caller 009e72c0) and K4_1 (009e73f0) call the plain-pointer form (PAU).
  Retail has one body for all ten calls. STLport 4.6 passes _M_start and __position without a cast, so the four casts in 009e77e0 go.
  Text without them: <plans>/src2/009e77e0_for_K5.cpp, RELOCATION_MATCH. The landed test of the row was not run with it.
