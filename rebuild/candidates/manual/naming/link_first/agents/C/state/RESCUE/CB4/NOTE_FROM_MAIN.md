- engine/CConsoleCommandLine.h: CB4's C_R3HDR_0 adds a switch (FABLE_RETAIL_CCONSOLECOMMANDLINE_GETSTRING); your later C_CONSOLE_1 edits the same header: whoever comes second starts from the landed text (main, 24 Dec 12:14)
- Before a build run python3 $S/research/overlap.py: rows that stand in open kits of two builders. As of 24 Dec 12:25 yours go first in all of them; CB1 and CB3 have the list (main)

main, 09:08 UTC 25 Dec: 0x009236C0 goes with CB2's C_ACTION_1; leave it out of C_SIG_3. Nothing of C_SIG_3 or C_SIG_4 is built before CB2 says which rows are left.

main, 09:14 UTC 25 Dec: CB2 takes 0097fa00 00843c10 (C_SIG_3), 008ccd70 008df510 008e06e0 (C_SIG_4) and 00915890 (C_SIG_5) into C_ACTION_9 and _10. Leave them out of the SIG kits.

main, 09:18 UTC 25 Dec, C_SHADERTAB_1: 0x00BDF720 is NOT ??_GCMovableResource (its landed name). Its only reference is slot 0 of 0x012A7DB0, CLocalDetailPrimitiveBase (RTTI; FableWin.pdb ??_GCLocalDetailPrimitiveBase in the same object). Give it that name and bind ??_GCMovableResource to 0x009D5110 alone (A, 25 Dec).

main, 09:42 UTC 25 Dec: CB1 takes the tables 0x0129D264 (LHA::CAllocator: 00a3e290 00a3f9c0 00a3f9e0) and 0x0129D2C4 / 0x0129D2B4 (CSoundManagerLH, CLHFileManager: 00a3ede0 00a3ef00 00a41a50). They leave your OTHER group.

main, 10:07 UTC 25 Dec: table 0x012804FC (008c38b0, 00974110) goes to CB2, C_ACTION_6. Leave it out.

main, 10:16 UTC 25 Dec: C_DEFTAB_6 (CB1 builds it, 73 rows) has taken 004e1195 out of C_DEFTAB_10 and 004e1722 004dfac5 004dfae3 004dd583 004dd5c4 004dbcb0 004dbcfd out of C_MAPCTOR_2.
- main 25.12.: (A) ??1CShaderBase and ??_GCShaderBase are protected (M) in the PDBs; 28 landed shader objects write them public (U), e.g. 00b33ae0 00b898d0 00bc34d0 00bca770. Cure in C_SHADERTAB_1 or a kit of its own; list with research/access.py KIT OBJDIR.
- main 25.12.: 009e94a0 leaves C_R2PLAIN_2 and goes with CB1's C_DISKFILE_2 (corrects table 0122d06c).
- main 25.12.: the 53 rows of the NCameraModes tables (GROUPS2.tsv, group OTHER) go to CB2 as C_CAMTAB_1.

Wrong-table rows of your groups with no draft and no landing yet (main, 2026-12-25): rebuild/candidates/manual/naming/link_first/agents/C/state/TABLES_NO_DRAFT.tsv, builder CB4 or CB3. Put each in a table kit before any name kit; check at HEAD first.

00867990 008c2530 006f83c0 00867950 008678b0: CB2 has them in C_IPTR_3 (main, 2026-12-25).

Scripted controls are one group (main, 2026-12-25): tables 012659c8 0128d760 0128d788 0128d7bc 0128d7f0 0128d86c, see the end of TABLES_NO_DRAFT.tsv.

- main 2026-12-25 17:45: C_SIG_4 counts as a table kit: its rows 00857e40 00857f30 00858030 still write a wrong table (CB2, checked at head b98ac63f9f), and 00857f30 is the home that the ACTION kits already call by its PDB name. Build it with the table kits, not with the name kits.

main, 23:58 UTC 25 Dec: CB2 takes over your table kits (C_SIG_4, C_PRIMTAB_2/3/4, C_DEFTAB_3F/3G/10, C_SHADERTAB_1, C_OTHTAB_1/2/3, C_OPINIONVEC_1, C_CPERSIST_1) from copies of your drafts; your in/ folder stays as it is. Before you build anything again, ask main which are left.
main, 00:04 UTC: correction: CB1 has the C_DEFTAB kits and C_CPERSIST_1; CB2 has the rest of the list above.
main, 2026-12-26 00:33 UTC: C_ALLOC_2 must be cut again: A's editor ED4 may change 0046c294 004e9caa 004e9cba 004eb02f.
engine/CEngineInternalPrimitiveBase.h changes with E4_CALLS_2 (A's gate, 26 Dec): take the head's text before in/O_PT3 is used (C_OTHTAB_3).
O_ANIMCOMP drafts (12 rows) and the drafts of table 0x012944D4 (4 rows) are used by CB2's C_ANIMTAB_1; do not build them again
2026-12-26 10:10 from the main session: rows 00666090 and 00835c20 leave your name kits; they go to CB2's table kit C_THINGTAB_1. Take them out of your row lists before you build again.
- 2026-12-26: C_MAPCTOR_2 loses 00458b9d (now in C_TABREST_1, CB1).
- 2026-12-26: C_R3HDR_1 loses 00994c80 (now in C_STREAMTAB_1, CB2).
