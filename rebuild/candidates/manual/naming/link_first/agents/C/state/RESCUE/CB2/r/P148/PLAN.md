# Plan: used copies under their home's own name (LEAFHOME_COPIES NODUP), accepted by main 2026-12-28
148 pairs: 69 GetSubDef/GetDef = B2's C_GETSUBDEF_1; 79 here. Trials: T1 = declaration only (try*.out), T2 = home's body in the caller's file (merge.out). PDB lines: src.txt.
Rules for one file: functions in the order of the source lines; other rows thin (Option S), each its own Leaf; a home in another row's file stays strong.
Before each GO: all rows of the file equal, used copies 0 differing, every other user of the homes unchanged. Send main the address list per kit when starting (K1 claimed).

## K1a = C_ONEFILE_1 (first): declaration only 0047a9f0 006ed8c0 00820b80 00b2a010 00f3e120; CSlider one file 0054b360(/Gr) + 0054c140 0054c150 0054c1b0; weather one file 00b52dd0(/d2inlT507) + 00b54890 00b54e30
## K1b = C_ONEFILE_2: CWideString, lib_wide_string.cpp: 0099b3c0 0099b4d0 0099b560 0099b6b0 0099b9a0 + 0099be70 0099bf30 0099bff0 0099c120
AllocStringData stands twice (584-594, 598-615): the 90-byte copy in 0099be70/bf30/bff0 may be the other overload (find its address; reloc_bindings line wrong then). One set of flags for the file. Bound names of the three rows and 0099bff0's 0099b6b0 copy belong here.
## K2: Quadric 00ac70f0 00ac7200(/Gr) 00ac7750 00ac7cb0 00ac8170 00ac82a0 00ac8540 00ac8a60 00ac8c80 00ac92c0 00ac96e0 00acd960 (+0042ab73, A ED4); submesh 00aba980 00abaa10 00abb300 00abb390 + 00abc080 00abc1b0; material 00ac0ce0 00ac0d70 + 00ac1020; anim 00a99110 + 00a99610
## K3 (one file each): 009b9d70+009ba390 009bb0d0+009bc120 009ccef0+009cd140 00ab3740+00ab37b0 00add690+00add920 00b3be10+00b3c5d0 00be2cd0(/GS)+00be3110 00f35c60+00f36a30 00c286f0+00c28870 00c1b7d0+00c1a370
## K4 (one file each): 005eeff2(/Gr) 005f4c8f+005f519f 005eed8c+005f6793(/O1) 005a30a1+005a4cdd 005ff190+0060c900 0060eeb0 0063d0a0+0063d960 0063d4a0+0063db30 0066e941+0066e985 00700ae0+00701750 0076cfe0+0076d4f0 00761280+00761560 008e8e50+008e8ff0
## K5: header template instead of a specialisation: 0044a3b0(00433530) 0057e2f1(00440990) 0075bc40 00971530(00436ac0) 0056be00(0056d050) 005c2831(005c0df0) 00775c60(00778280) 00836260(004acb50) 0075e4c0(00410620 004109a0 00410be0 004859ad); header body: 004c1060 004c10e0 (004c0560, A ED4), 00aed2f0 (00aecd70 inline particle_emitter.hpp); last: 00cbfb7d (00cbfaca)

## Addition 28 Dec (main, agreed with A)
- All double definitions: rebuild/candidates/manual/naming/link_first/coordinator/DOUBLE_DEFS_2026-12-23.tsv (2,482 names; 464 differ in bytes, 2,018 equal). Look up rows and homes of every one-file kit there, so that the kit cures all pairs of its rows at once. Changed .cpp/headers since 23 Dec: read the object again.
- Order: the 148 first, then what else differs in bytes in that list, then the 104 with a bound name and the 19. Equal ones: no kits of their own, along when the row is in a kit anyway.
- A strong copy that a draft adds is a stop, equal bytes or not. A full template<> specialisation without inline comes out strong.
- Owner rule: before a copy is called wrong: (1) the address Fable.exe calls at the row's own call, (2) overloads in the PDBs, (3) more than one home of the name; the result per copy into the README.
