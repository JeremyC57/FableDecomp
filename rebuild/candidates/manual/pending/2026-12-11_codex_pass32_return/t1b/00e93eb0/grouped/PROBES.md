# Original quest-object grouping experiment

Stock VC7.1.3077 compiled 84 translation units. The matrix varied seven real method groups/orders, two vector subscript definitions, three visibility choices for the root constructor, and the default inlining threshold versus /d2inlT73. It used ordinary direct returns and subscript expressions. The primary's per-site inline-depth pragmas were removed before compilation. Each build used /O2 /Oy /W3 with the current shared include tree. GRADES.tsv records the complete matrix.

The PDB-order group uses Alloc, the quest constructor, RegisterMain, Init, OnPersist, Main, and CheckRegionLeaving. The expanded version adds CM_UndeadHere::Main. FableWin lists the parent methods at indices 4993 through 4999 and the nested method at 5009 of register_scripts.obj. The release-order group starts with the constructor, Init, RegisterMain and OnPersist. The checked-in GROUP.cpp is the PDB-order expanded group with the standard vector specialization declaration and /d2inlT73.

All 84 objects omitted both retail late calls. The bodies were 4921, 5161, 5193 or 5301 bytes. The 5301-byte shape has 202 relocations. Retail's 5321-byte body calls the subscript at 00E9520A and TRetVoid::Return at 00E9524E. This grouping experiment did not meet the original-object build-mode Gate 0. The earlier per-site diagnostic remains recorded separately.
