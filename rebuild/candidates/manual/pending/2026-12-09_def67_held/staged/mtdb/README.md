# staged mtdb (agent DEF67): NOT GRADED as a run. Needs run mtd in the worktree first.
rows/009d8630.cpp: ?vfunc_0@CClass_009d8630@@UAEXXZ -> ?MarkAsDead@MicroThreadInfo@MicroThread@@UAEXXZ (Ego_r 0x00B2B960 + FableWin 0x02F6C990).
rows/009d85f0.cpp: ??_GMicroThreadInfo@@UAEPAXI@Z -> ??_GMicroThreadInfo@MicroThread@@MAEPAXI@Z (Ego_r S_GPROC32 0x00B2B930 + FableWin 0x02F6D5B0 + Ego_d).
Verified once (cc.sh + ldiff.sh on a copy of the new 0x009D8710 source): the unit emits both COMDATs with retail's bytes (5 and 31 bytes, relocation-only diffs).
Not done: grade as rows, behaviour tests (the two HEAD tests model stand-in classes and need a look), table lines (binding ??_7MicroThreadInfo@@6B@ 0129b928
witness 009d85f0 must go; the derive's slot add lines), relabel lines, vtgate2 re-check (expected OK after this).
Caution: 0x009D85F0's HEAD comment says 72 byte-identical copies exist; this address is the lib_microthread one by its vftable 0x0129B928.
Also not done: T3_PORT_QUEUE check came back with no line for 009d8630 / 009d85f0 in /home/user/FableDecomp/rebuild/candidates/manual/naming/T3_PORT_QUEUE.tsv (one grep; land_check not run). Not in UNMATCHED_ROWS.tsv, not in an acctB batch (grep).
