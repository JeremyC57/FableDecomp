# 0x00DA8BF0 CQ_MinionClifftopChaseScript::CMinionSpawnAdv::Main -- B12A run 17 (5 grades): NOT classified (no trace); working
- Port: HEAD CQ_MinionClifftopChaseScript.h lacks the class definition; hdr/ overlay re-adds hand841's add-only
  FABLE_RETAIL_CQ_MINIONCLIFFTOPCHASESCRIPT_MINIONSPAWNADV block (touches A-area script header). Record draft then DIFFER(1546v1447) 20 hunks.
- FableWin.pdb (register_scripts.obj): this Main's S_FRAMEPROC is `marked inline` -> R1: the landable form is in class. The draft is out of class.
- Out-of-class (heuristic path) + /d2inlT60 or /d2inlT66: DIFFER(1479v1447) 32 hunks -- the ~vector<CScriptThing> split is retail's,
  the rest is a zero-register colouring residue (edi v ebp across the frame; retail zero in edi, ebx for the loop-2 end).
- Same family as 0x00D886B0 (run 17): retail's per-site pattern is an H-path budget split; the R1 in-class form compiles on the B path in a
  one-row TU (0x00D886B0 traces c1 / c3oo: all B, no flag moves it). -> object mode. In-class trace for THIS row not built (needs the R2
  ctor/Alloc in class so the inline Main is emitted).

## Run 17 classification (trace)
- binl/a0_T60.txt (v/a0.cpp out of class, /d2inlT60; diagnostic): 63/63 decisions on the H path. Not compile order. The residue at
  /d2inlT60 (1479v1447, 32 hunks) is register colouring (zero register edi vs ebp), so the row stays `working`, not held.
- FableWin marks this Main inline (R1): a landable form must still be in class in the shared header.
