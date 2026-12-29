# C_NSOUND_2: PART A of swarm/orders/C_NSOUND_2_build.md runs (29 December, from 21:45), NOT BUILT, no ticket
- Own tree: $S/lanes/NS2T (tree/BASE 81a00c8487; a copy of the lane's scripts with lanes/CD2 -> lanes/NS2T; delete by its literal path at the end). lanes/CD2 is not written until the texts are right; then n2 there gets edit8.py, the new remake.sh, fill.sh, vt6b.sh, joined.txt and README.
- edit8.py: the 4 landed lines of PKCBufferedReader.h (C_NTEXT_10), `// Flags: /EHsc` in eleven sources, 00c259c0 joins, and the old texts of 01211d52 01215910 01215918 01215920 0121592b (st.orig) go: C_NHEAD_3 changed these rows, HEAD's text stays.
- 00c3a9e0 is NO row of the kit: newcommits.sh finds it through its file name (CReaderBase00c4b300_..). It only reads the header.
- fill.sh: `-` in the handler lines, five descriptive lines (keep/desc5.tsv). All checks: n2/r12.sh, log r12.log, end word R12DONE.
# C_NSOUND_2 (lane 4, folder lanes/CD2/n2): FINAL AGAIN 29 December 15:25, PREPARED, NOT BUILT. Lands directly after C_NHEAD_3; C_NTEXT_10 has to be on the head too
Base 4c8d6bf941 plus the two headers of kits that land first. 76 rows, 12 headers (new: PKCStaticQueue.h of C_NTEXT_10 with two switches, PKCThreadManager.h, PKCTimerManager.h), 94 rows run along, 170 in all.
15:41, decision of the coordinator (replaces 15:42): 00c16900 stays a row with its accepted text; its BASE is the text that C_NHEAD_3 lands (own name changed there, calls as at HEAD). On that head fill.sh drops what has landed: the lines of its own name (HAND own name and __ehhandler, DESCRIPTIVE, LABELS, MANIFEST_RELABEL, CATALOG_EDITS, ORACLE_EDITS, EXPECTED_ADD); the HAND lines of its calls 00c16820 and 00c16800 stay. 01211d52 is a row of C_NHEAD_3 and not in this kit; it includes 00c16900, so its object gets the two call names, as 01211d40 does. n2/b1545/in is the present input.
## Changed since 12:40 (the texts before: n2/b1240)
- edit6.py: the three answers of the decoder thread once in libpk/CASyncDecoder.h behind FABLE_RETAIL_CASYNCDECODER_REPLIES: src 00c47f10 00c38a40 00c38ac0.
- edit7.py: PKCThreadManager. 00c355e0 and 00c35510 (with 012143d5 012143e7 012143f2) from C_NSOUND_3, 00c25b10 and 00c11d00 (with 01213262 0121326d and 0121162e 01211639 01211647 01211652 0121165d 01211668) join; src 00c48640 00c48290 00c25c20 00c354a0 on the new headers. Texts keep/ptm/src, tests keep/ptm/tests, made by keep/ptm/gentp.py.
- tests: 00c355e0 00c35510 00c25b10 00c11d00 new, 00c48640 and 00c47f10 changed. README: the novtable measurement, the thread, the answers, figures. hdr diffs: CASyncDecoder.h changed, PKCThreadManager.h and PKCTimerManager.h new.
## Results on the final texts (n2/r9.log, r10.log, r11.log, k1.log, k7.log)
76 of 76 and 94 of 94 EQUAL (copiesonly.py --retail); 76 tests PASS, none links without its object; 56 landed tests of unwind rows PASS; 6b PASS, 0 clashes; class tables PASS, 10 rows; 0 gained copies, 0 wrong access; FullDecomp-B with the two foreign headers: 76 of 76 the same; controls 282 of 293, and 135 of 139 over every place of the eleven changed rows (00c11d00: r11.log, last text of its test). volat 0 and 0, twicebody 0, namepairs only 00c628a0 (C_NHEAD_3). k1.log has the line of 00c11d00 corrected after r11.log, noted in the file.
# Older text, 12:40
# C_NSOUND_2 (lane 4, folder lanes/CD2/n2): PREPARED, NOT BUILT. Lands directly after C_NHEAD_3; C_NTEXT_10 has to be on the head too
Base 4c8d6bf941 (commit.txt) plus two headers of kits that land first, laid into t/ and x/ by remake.sh: libpk/PKCStaticQueue.h (C_NTEXT_10) and libpk/CPKDecompressedStream.h (C_NHEAD_3). 72 rows, 10 headers (the tenth is C_NTEXT_10's PKCStaticQueue.h with two more switches), 83 rows run along (joined.txt), 155 in all. No ticket, no process, no built kit.
## Changed since 57bc23204b
- edit4.py (06:00): 00c48de0 00c48df0 00c48e00 00c48f20 instantiate the bodies of PKCStaticQueue.h; 00c4b270 and 00c4b300 have PKCStaticQueue<unsigned long>, 00c4b300 the shared PKCMailbox, PKCStaticQueue and CString.
- edit5.py (08:56): 00c4bb00 and 00c4be80 join, PKCStaticQueue<unsigned long> on the shared header, class table 012b8364 ??_7?$PKCStaticQueue@K@@6B@; new tests. Their callers in Fable.exe: 00c4b270 (00c4b2e3), 00c4b300 (00c4b36f), 01215db0, 01215dd8. The nine unwind rows 01215db0 01215dbb 01215dc6 01215dd8 01215de3 01215dee 01215df6 01215dfe 01215e06 run along.
- 11:50: constructor and destructor of the queue once in libpk/PKCStaticQueue.h (FABLE_RETAIL_PKCSTATICQUEUE_CTOR_DTOR); 00c48db0 00c48f80 00c4bb00 00c4be80 instantiate them. FABLE_RETAIL_PKCQUEUE_NOVTABLE (00c4be80 alone): no class table of the interface, which Fable.exe does not have either; without it the class-table check stops at a new unread table.
- 00c47f10: CPKDecompressedStream and C16BitSamplePtr from C_NHEAD_3's header, GetLength for GetUnitSize; its test too. For it hdr/libpk/PKCBufferedReader.h has PKCMailbox<unsigned long> beside the class template.
## For C_NSOUND_3 (laid on this kit)
Against the texts of 06:01: src 00c4bb00 00c4be80 (new rows) 00c47f10 00c48db0 00c48f80; tests 00c4bb00 00c4be80 (new) 00c47f10; hdr PKCStaticQueue.h (new), PKCBufferedReader.h, PKCBufferedReaderParams.h (one comment). 00c4b270 and 00c4b300 are as at 06:00.
## Open
1. On the head with C_NHEAD_3: the pair 00c47f10 / 00c628a0 GetLength fits there; until then namepairs.py shows it as other_at_HEAD. The HAND.tsv line GetUnitSize -> GetLength of 00c47f10 goes when fill.sh runs on that head.
2. The builder's proof of the unwind rows reads home_change.py from wt_cd2: ehtry2.py did it on trial objects.
3. README says "on the built objects" and names logs/exe.txt: true only after the build; 76 + 94 = 170 against the built rows.txt.
4. Unwind rows 012143c0 012157f0 01215850 of renamed parents are not in the kit, as in the build stopped at 02:56.
## Build steps
Lane on the head with both kits; remake.sh; r9.sh (everything without a build tree but the controls, end word R9DONE); fill.sh; expect_adv.py; fill.sh; rdm.py. Then ticket lane4, run.sh, expect.py, pre2.sh, fin.sh, copiesonly --retail over the 155 rows into logs/retail.tsv, swarm/tool/exekit.sh into logs/exe.txt, readaid, BUILT.tsv, README tokens.
## Results on 4c8d6bf941
- r16.log, r9_part2.log: 72 of 72 rows and 83 of 83 joined rows EQUAL to Fable.exe, every call target (copiesonly.py --retail); 72 tests PASS; none links without its object; 45 landed tests of unwind rows PASS; the builder's proof of 61 unwind rows: 26 equal as whole objects, the others PASS with the kit's HOME_CHANGE.tsv (ehtry.log, trial objects).
- 6b PASS, 0 clashes (kitchk.log); class tables PASS, 9 rows (vt6b.sh: with the four slot names that C_NTEXT_10 gives 012b8364); 0 gained copies, 0 wrong access (chkall.log).
- Controls: 259 of 270 (k1.log), 00c4be80 stores 4 of 4 (k3.log), 00c47f10 again 10 of 12 (k5.log); reasons in the README.
- Readers 1,652: 58 read another text, all are rows of the kit or join; in 19 names change, no code (readers.log, rdcmp.log).
- Against FullDecomp-B cbead5f477 plus the two headers of the other kits: 72 of 72 the same objects (headtry.log).
- namepairs.py: 00c47f10 / 00c628a0 alone (open point 1). twicebody.py: 0.
- 12:42 main read the final texts of the queue rows, 00c47f10, the three new header diffs and the README; pushed for the coordinator.
