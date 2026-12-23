# B_LHNET_2 (32 rows)
**What.** The string and vector members that the LHNetworkLib rows call stand on the shared headers; the scoreboard unit 00560d00; LHHttp2::Open 0083f9b0 in one file with 00841ee0. Rows: rows.txt. Names: HAND.tsv.
**Header.** engine/LSocket.h, one add-only opt-in (claimed).
**State.** Edits proven one by one in a trial tree. Never built.
edits.patch applies to 28533024df06a3550a12d6464270ea6bd5992ef9 (`git apply --check` done; no row of the kit had changed there since the trial).
**NOT run.** The build and everything after it.
**To do.** 1. Wait for B_LHNET_1 (queued; its string opt-ins are needed to compile) and C_CAFILE_1 (queued).
2. C_CAFILE_1 takes `#define FABLE_RETAIL_CAFILE_DTOR_DECL_ONLY` out of 00560d00 and edits one line of 00560bb0's test: put this kit's texts of 00560d00 and that test on C's landed text. The two thin rows 00561980 and 005621b0 follow 00560d00.
edits.patch holds the OLD text of 00560d00, so it will conflict there after C_CAFILE_1.
3. PK_DEBT.tsv has a line for the unused ~CAFile copy in 00560d00 (emitter 009e97b0): drop it if HEAD has the copy after C_CAFILE_1.
4. Look at the used differing copies in 008f99a0 again: usedleft.py shows four (008f86a0 008f87a0 008f8bb0 008f9320); the README counts one. No cure tried.
5. Build, OPTION_S.tsv for the rows of 00560d00 and for 0083f9b0 -> 00841ee0, pre-check, gate.
**Claims.** The rows of rows.txt, 0083f9b0, engine/LSocket.h.
**Waiting for it.** None known.
**Agreements.** With A: 0083ea10 and 0083fbc0 stay strong; 0083eb1b to 0083eb31 is the destructor in line; the PDB records say user-declared, so no "compiler-generated". With C: the order after C_CAFILE_1.
**Tools.** ../tools_B6.
**Cures and failed trials.** 0083f9b0 needs the body of LAddress's constructor 00841ee0 in sight (declared only: 384 bytes, retail 360), so the two are one file. 00561dc0: `extern template` for the one member push_back keeps retail's call to 00567fc0.
