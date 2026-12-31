# C_ONE_16: state when it was saved (31 Dec 2026, lane 1)
All texts and tests are written and read by the coordinator. The kit is NOT packed and NOT built.
134 rows with a changed text, and 14 rows that only include a file of the kit (thin_rows.txt; the builder joins them itself).
## Files
- e/ 134 row sources (name = address), et/ 7 changed tests, inc/engine/ 6 shared headers (CVertexStreamConverter.h is new), in.txt the rows, README.draft.md (final wording, numbers of the trial objects).
- lists/: HAND.tsv (row, old name, new name, target), KIT.tsv, CATALOG_EDITS.tsv, spec.tsv, DESCRIPTIVE.tsv, ORACLE_EDITS.tsv, MANIFEST_RELABEL.tsv, LABELS.tsv, MODEL_TESTS.tsv, HOME_CHANGE.tsv (10 lines), USED_OK.txt, DIFFCOPY_OK.txt,
  USED_DIFFERING.tsv (the 8 used copies), flags.tsv (own flags of a row), logs/, BASE.tsv (sha1 of the base files).
  HDRPATH.tsv and HDRPATH.full.tsv name C_ONE_11's headers too; lay16.sh takes out every header that is as at the head. Six must stay.
- laying/: lay16.sh and what it reads: names1/, one03/ (template of the lane folder, only the scripts that are reached), one11/ (newer versions of six of them), kitwork_*/ , lane_t/.
## Order and base
After C_ONE_11, before C_NCURE_14. No row, own header, address or name in common with C_ONE_14.
Measured with the tables of 355139f4fb and C_ONE_11's header texts under it. Three headers stand on C_ONE_11's text: C3DPrimitive2.h, CShaderResource.h, CVertexShaderInput.h. They cannot be used before C_ONE_11 has landed.
## Measured on the final trial objects
- Own functions against Fable.exe, bytes and all targets: 134 of 134 EQUAL. The 14 thin and unwind rows: EQUAL in the run before (sources unchanged).
- Own tests PASS for all rows; the 15 rows of the last change were run again, the others before it.
- Step 3d: outside definers 0, users 0. Step 6: ok, 52 tables. Step 6b: 0 clashes.
- Used copies that differ from the home: 68 at HEAD, 8 now, bytes and relocation names as in HEAD's objects.
- Outside copies that differ: 4, all unused, all behind their home in link_order.txt.
## NOT done
- Step 3b: catalog_edits passes on a draft folder, the census ends in STOP with 49 lines. All 49 are text hits, no table line is left. In C_ONE_11 the packer answered most lines of this kind; four needed a line by hand (RESIDUAL_ADD.txt).
- Steps 7b, 7c, 7d; EXPECTED_MOVES (to be MEASURED by the pre-check on the head, not derived); pack; pre-check; build.
- lay16.sh has been checked for syntax only, it has never run.
## Accepted
- By the coordinator: the 134 texts, then eight of them again with controls taken out (00a98640 00b1b4d0 00722270 007222b0 0081cd00 00bee7b0 00ab4490 00ab4640); the headers; USED_OK.txt; DIFFCOPY_OK.txt.
- By account A, on the MAY list of home_change.py: 00a986b0 00a98740 00b1b4d0 00b93eb0.
- Conditions of A for 00b93eb0: one body, in engine/CEngineSceneMap.h; the copy in 00b94540 IDENTICAL in the build and 00b94540 EQUAL; the README says "ordinary function in retail"; name ??0CEngineSceneGrid@@AAE@K@Z.
- DIFFCOPY_OK and USED_OK hold only if the packed objects show the same: unused, unchanged against HEAD, home before copy; used copies with HEAD's bytes and relocation names.
## Next commands (S = the scratch folder; every script still holds its path)
1. Put the files back: e/ to in/C_ONE_16/src, et/ to in/C_ONE_16/tests, inc/engine/ to in/C_ONE_16/hdr, lists/*.tsv to in/C_ONE_16, lists/logs to in/C_ONE_16/logs, README.draft.md as in/C_ONE_16/README.md (in/ = swarm/names1/p11/in);
   in.txt as rows.txt there; in.txt with thin_rows.txt as p11/t/o16all.rows; HDRPATH.full.tsv, USED_OK.txt and DIFFCOPY_OK.txt to swarm/names1/k16. Not needed while the scratch folder still exists.
2. bash swarm/names1/k16/lay16.sh   (stops if C_ONE_11 is not at the head, or if not exactly six headers are left)
3. bash lanes/CB1/v12/one16/lk.sh   (compiles, checks, tables, pretrial; read lk.out to LKEND)
4. bash swarm/kitwork/C_ONE_16/repack.sh   (pack, in the tree wt_cb1, which must be free), then the pre-check
hdr/ in the input also holds C_ONE_11's headers; they are not saved here, because they are at the head after its landing. If they are missing, take their lines out of HDRPATH.full.tsv first.
## Traps
- 00a92740 loses /d2inlS100 /d2inlT200: CATALOG_EDITS.tsv and spec.tsv need HEAD's old value, and the lane folder an EMPTY file flags/00a92740 (lay16.sh writes it).
- When the tables are made again, a HAND line of 00783850 for BOASTING_CROWD_MARKER_SCRIPT_NAME comes back. Only the number of the unnamed namespace differs; take it out.
- The compile script must read the `Compiler` value of the catalog; one11/comp.sh does, one03/comp.sh does not.
- hdrcommit.sh and flagcommit.sh in one03/t make local commits that are never pushed; the trailer lines of their commit text are taken out in these copies.
- 00a0bb40 keeps its old name on purpose; its type is not known (list of later rows).
