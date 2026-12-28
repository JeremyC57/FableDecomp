# C_NSOUND_2 (lane 4, folder lanes/CD2/n2): state
Not built. Everything is ready but the 6b trial (needs wt_cd2 and the ticket of lane 4). The kit waits for C_NSOUND_1 (5 shared rows) and for a base that holds it and C_WHDR_ENG: main moves lane 4 (HEAD4 was afc43a4078 all the time).
58 rows (order: 55 + 00c48960 before; 00c168b0 and 00c44a90 new, callers of renamed homes that no kit had), 58 tests, 7 headers.
## Changed against the former builder (backup of the folder as found: lanes/CD2/n2_bak_2230)
- Headers: not one byte changed, the text main accepted; diffs against 5b37244441 in swarm/hdr/C_NSOUND_2.
- n2/edit2.py: 13 rows use shared classes in place of their own (CFader.h, engine/CString.h, CASyncDecoder.h, CCodaFrameStreamer.h); 00c2d5e0 calls 00c2d260 UseInstance; comments that named removed classes; the two new rows.
- 13 tests printed a pass word the catalog does not wait for: the runner said FAIL, and their error controls counted every error as caught. gent.py takes the word from build_candidates.ps1 now; controls run again.
- 00c48770 turns from strong to pick-any without a line: line in n2/keep/HOME_CHANGE.lines (fill.sh adds it). home_change.py's MAY list has no entry: QUESTION to main / A. Without it the last gate step stops.
## Results (n2/)
run1.log 58 EQUAL, 58 PASS; noobj.log and k2.log: no test links without the row's object; k1.log 209 errors, 184 caught, 25 named in the README; chkall.log 0 gained copies, 0 wrong access letters, only unused differing copies as at HEAD (00c48e00, 00c48f80); vt6.log PASS, 4 rows (vt6b.sh: with the new table's binding); readers.log 1,573 readers, 89 rows outside read another text (r89.txt), rdcmp.log: names only; headtry.log 58 of 58 the same on FullDecomp-B; pin_asserts 0; lists.log; hc/go.log = one try of each local class with its header.
README: readme_nsound2.md (draft with tokens) -> rdm.py -> readme_nsound2_v.md; left for the build: BASESHA GATEDSHA PREBASE STEPS STEP6 TESTLINE NONAMELINE NEQOLD.
## Next, after C_NSOUND_1 has landed and main has moved lane 4
1. `flock -s lanes/head4.lock bash n2/remake.sh` (asserts stop when a text of the base has changed under edit1.py / edit2.py), then `bash n2/runall.sh`, `bash n2/post.sh`, `bash n2/fill.sh`.
2. Ticket lane4, then `bash n2/run.sh trial` (6b and tables), `bash n2/run.sh` (the same and the build; stops by itself if the base lacks C_NSOUND_1 or C_WHDR_ENG). keep/build1.sh is the build line at HEAD4.
3. HOWTO step 14: n2/expect.py, n2/pre2.sh, n2/fin.sh. Then look: did the 31 unwind rows and the 89 readers join (README says so)?
C_NSOUND_3: its edits must start from these texts of 00c2d5e0; its edit of the UseInstance call is done here.
