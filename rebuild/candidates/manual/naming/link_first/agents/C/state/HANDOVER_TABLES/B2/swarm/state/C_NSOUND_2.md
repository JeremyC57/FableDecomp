# C_NSOUND_2 (lane 4, folder lanes/CD2/n2): state 29 December, 02:40
Cured after the check, NOT built. Waits for the word of the coordinator on the header diffs in swarm/hdr/C_NSOUND_2 (before/ = the texts accepted before). Base of the last full round 2e271a9715; 6b, class tables, readers, unwind tests and the object comparison on 53040946ed (HEAD4). No ticket held.
65 rows (58 + 00c354a0 00c25c20 00c2d490 00c2d2f0 00c16050 00c4b300 00c4b270), 65 own-object tests, 9 headers (new against before: CInstanceManager.h, CSoundAtmos.h). No MODEL_TESTS.
## Hand work
edit1.py, edit2.py (former), edit3.py (cures), hdr/ (headers, edited directly), gent.py (tests; gent_edit.py and newtests.py are its history), names6.py. remake.sh makes everything again from st.orig and patches run7.sh (pass word of 00c38a20).
## Results (n2/)
run1.log 65 EQUAL, 65 PASS; out/retail.tsv 65 EQUAL against Fable.exe; noobj.log no test links without its object; k1.log 236 of 247 errors caught, the 11 others with reason in the README (rdm.py stops when one has none); chkall.log 0 gained, 0 access faults; vt6.log PASS 7 rows; lists.log home_change rc 0, no old name used outside; trial.log / kitchk.log 6b PASS, 0 clashes, 1 HEAD debt (00c2d2b0 in 00c2d420); unwt.log 45 unwind rows PASS; readers.log 1,573, rdcmp.log 87 outside readers read another text, 16 differ in names only; headtry.log 65 of 65 same on FullDecomp-B; hc/go.log tries of three local classes with their header.
## Next (build)
1. `cat lanes/HEAD4`; if moved: `flock -s lanes/head4.lock bash n2/remake.sh`, then n2/allnow.sh (everything again).
2. Ticket lane4, `bash n2/run.sh` (lists, 6b, vt6, build line), n2/expect.py, n2/pre2.sh, n2/fin.sh (HOWTO 13 to 15), copiesonly --retail on the built objects, swarm/tool/exekit.sh. Give logs/retail.tsv to the kit's logs (README names it).
3. CATALOG_EDITS.tsv holds a PassPattern line (00c38a20), the first of its kind: kit_tests.py and catalog_edits.py take it by their text; not run in a build yet.
4. README readme_nsound2.md -> rdm.py -> readme_nsound2_v.md; open tokens BASESHA GATEDSHA PREBASE STEPS STEP6 TESTLINE NONAMELINE NEQOLD. After the build look: did the 45 unwind rows and the 87 readers join?
BACK.tsv: C_NMIX_21 leaves 00c354a0 out; C_NSOUND_3 finds slot 0 done.
