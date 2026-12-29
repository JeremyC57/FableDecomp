# C_NMIX_24 (lane 4), begun 29 December 05:06, head 4c8d6bf941
Work folder lanes/CD2/x24 (staged text st.orig, stage.log).
05:1x own copies of texts in x24/src (truth), r.py ROW = own bytes + names against Fable.exe; b*.py = edits made. Rewritten on shared headers and EQUAL: 004773f1 00477428 00512410 0065d795 0065e133 00717f90 0065f317 0065f056 007f50b0 0090c2d0. 008f3020 leaves the kit (done in C_GETSUBDEF_3).
05:1x also EQUAL on shared headers: 00856a20 00858a20 00859a70 00917a10 00946b50. Left by hand: 0056ad40 00783380 0085afd0 008686e0 008687a0 00868a80 0088bac0 008d5970 008f47e0 008f4b00 00950c30 0093b740 0093c4e0 00969470 00a36df0 00ae7530 00b54100 00b54210, f3 family check. No header changed.
05:2x also EQUAL on shared headers: 0056ad40 008686e0 008687a0 00868a80 00783380 008f47e0 008f4b00 008d5970; 00f3f820 needs /GS too (CATALOG_EDITS)
05:2x also EQUAL: 00950c30 0094feb0 (b17.py)
05:2x also EQUAL: 0093c4e0 0093b740 (b18.py). Finding: 0x00956a70 0x00962af0 call slot 29 of CTCTargetingBase GetPTargetedThing, it is GetPBestEnemyCreatureForAttack
05:2x also EQUAL: 0088b870 0088bac0 0088bcb0 0088b910 008fcf50 (b19.py). Left: 00969470 00a36df0 00ae7530 00b54100 00b54210 006f9130 006f9790 006f9640 00773c00 007b9f60 0085afd0 0085b0d0 (header tries)
05:2x also EQUAL 00969470 (b20.py)
05:2x also EQUAL 00a36df0 006f9130 006f9790 (b21.py)
05:2x also EQUAL 006f9640 (b22.py) 00773c00 (b23.py)
05:2x also EQUAL 0085b0d0 0085afd0 007b9f60 (b24.py). Left: 00ae7530 00ae37d0 00ae8490 00b54100 00b54210, then b check of copies
05:2x also EQUAL 00ae7530 00b54100 00b54210 (b25.py). All 72 rows EQUAL; next: names gap fix 006604d1 switches trim, st from src, trymy (copies), tests
05:59 tests written for own objects: genA..genF.py (gens.py), genS.py/genT.py = tests that compile the row's source (unnamed namespace); one row at a time all PASS except the big ones 0056ad40 00783380 (not written; copiesonly decides). ctls.py = wrong versions of those sources. s1.sh runs in the background (all.py, hobj.sh, try -> try2.log). Then: copiesonly, controls objmut.py, trim.py, fill.sh, chkall.sh, 6b, README.
06:12 every one of the 72 rows has a test of its own code (genA..genJ own object, genS genT genU compile the source); all PASS one by one. trim.log = needless switches taken out (runs, waits for trial4.lock). Next: q.sh = the whole last chain (objects, try, tests, copiesonly, controls, fill, chkall, 6b trial, vt6, headtry) -> q.log, end word QDONE.
06:48 trim.py given up (locks too long); only 0056ad40, 00512410 and 006604d1 have shorter switch lists. End pragmas in 0065f056 008686e0 008687a0, GetTC with the number in 008f47e0 008f4b00 00950c30 0090c2d0 cure new unused copies. q.sh runs -> q.log
08:55 LATEST. 70 rows (order: 73). Left out: 008f3020 (landed right in C_GETSUBDEF_3); 00477428 + 004773f1 (texts, tests and the HOME_CHANGE line in x24/later): with the true name vector<float> 6b stops on 20 landed objects; C_NCURE_18 and _19 cure 18 of them, 006b6010 and 008894a0 are open.
  13 shared headers changed, all behind new switches (x24/hed.py -> x24/hdr; diffs in swarm/hdr/C_NMIX_24): main has to accept them. Local classes with a shared header went from 34 to 2 (x24/stay.tsv).
  LAND AFTER C_NENGINE_1: 0065b854 of that kit calls push_back of list<CIntelligentPointer<CThingBuilding>> and drops its own differing copies of _M_create_node and insert (6b stops on 0065f317 / 0065fcca until then).
  Truth: x24/src, x24/hdr, tests by gent.py from gen*.py. Whole chain: x24/q2.sh -> q.log (objects, try, tests, fill, copiesonly, retail, 6b, chkall, vt6, headtry, controls ctl.log), end word QDONE. README draft ../readme_nmix24.md, tokens readme_tok.txt, rdm.py puts them in; build line x24/line.sh, after the build x24/fin.sh.
