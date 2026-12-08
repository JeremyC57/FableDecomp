# 0x00DB1F00 NScript::CQ_NewOakValeIntroScript::CNOVI_AffairWoman::Main -- B12A run 13: started, 2 grades, run ended (context)

- The record draft (differ/00db1f00.cpp, hand833) no longer compiles on HEAD headers: it defines
  FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_AFFAIRWOMAN (hand833's overlay); the repo header now carries the class under
  FABLE_RETAIL_CQ_NEWOAKVALEINTROSCRIPT_ENTITIES3 (agentNF163, ParentClass& +0x14, PMasterData +0x18). With that one define swapped
  (v/a0.cpp) it grades DIFFER(2858v2714) 37 hunks -- the same as its own header line. The 2752v2714 record is hand833 a2 ("without the inline dtor: every ~CScriptThing called, pads merged, much worse"): fewer bytes, not closer.
- v/a1.cpp = a0 + the generated-script for-scope form on the main `for (;;)` (GOTCHA 725): DIFFER(2858v2714), no change.
- Not yet done: the run-12 FableWin re-author (FableWin.pdb S_GPROC32/S_BLOCK32 locals for this Main, shared headers, real
  bases). The draft's own residue note: retail expands only the in-loop GetScriptThing temporary of the walk-home loop and calls
  ~CScriptThing 0x004AA840 at every return pad; first hunk = retail keeps 0x012C2FE8 in edi and homes a slot at [esp+0x68] (ours
  +0x74, frame 12 bytes larger).
