# STATE LK2 (link tools, second container)
- 2026-12-23 01:20 read brief, jobF README, gen/README, probe tools. Base 7b8a205111.
- Plan: patch 1 probe (carry.py, carry.sh, build_objs.py address file, test_carry.py); patch 2 gen_vars / gen_vendor_objs / chain.sh;
  patch 3 gen_layouts + gen_data + check_data + tests; patch 4 open_report, find_addresses. Snapshot when the census fill logs all say DONE.
- Order from main (01:15): after the open-names list and BEFORE Job G: table of every differing copy that REACHED code uses in the build copy (names without a
  home row, and names gen_cut.py makes private): name, object, retail address if known, size of copy / of retail, reached uses, "harmless" when a script proves it
  (same code apart from size form, register choice, frame). Do NOT read the bodies again: account B does (sheet WRONG_BODY on origin/FullDecomp-B, agents/B, from ~01:30).
- Order of work: (0) small patches 1, (1) snapshot at the census commit, chain as it stands at HEAD, interim open list to main, (2) gen_layouts / gen_data / check_data, (3) final open list, (4) copies table, (5) Job G.
- capstone was missing in the container: wheel in $L/py, PYTHONPATH. dinput8.lib and strmiids.lib are on disk now (sdk/dxsdk_sum2004/Lib).
- Rulings from main (about 01:09): DirectInput formats and IID_IPinFlowControl come from the SDK libraries' own objects, every byte compared with retail, no header parsing;
  gen/README says library and member of each block; a block that differs stays open with its reason. One more detached sparse worktree at $L/root is allowed: remove
  it with git worktree remove when no longer needed, watch the disk. capstone is installed for the container now, own copy dropped.
- Done (01:12): test_carry.py passes (15 checks, synthetic repo); gen_vendor_objs --rows = the 53 listed stubs plus 00ca7200, which VENDOR_STUBS.tsv lacks. lp0 = 69 objects of the open list's rows, 0 failures.
- dinput8.lib (Summer 2004): dilib1 c_dfDIMouse, dilib2 c_dfDIKeyboard, dilib3 c_dfDIJoystick, dilib5 c_dfDIMouse2; tables c_rgodf* in the members' .text, retail too.
- Copies table, sharper order from main (about 01:14): complete at my snapshot, by script (new tool check_copies.py): (1) reached code that uses a private copy whose bytes differ from
  retail, expected empty; (2) callers of a name without a home row that are missing in moved.tsv, each a real fault; (3) class tables, which B did not cover; (4) start-up
  initialisers (_$E) that no address proves (B judges 8, e.g. 00413200, 00839940, 0098de70). (1) and (2) empty: table shrinks to these lists, Job G next. A deliberate mistake must make
  each of (1) and (2) fail. B's sample: 161 of 164 caller uses bound right, 3 keep a copy with the exe's bytes, 146 open; 0 private names reached in 4,613 objects.
- Next: gen_layouts.py from vendor objects (xiph sources by vendor_lib.build_tu, SDK libraries' members), test_layouts.py, chain.sh, test_small.py (gen_vars pattern, pdbdata words).
- 01:20 handed over: patches/LK2_1_probe.patch, patches/LK2_2_layouts.patch (base 7b8a205111, in this order). mkpatch.sh in the lane folder cuts patches against a shadow tree.
- gen_layouts.py: 12 names of LINK_STILL_OPEN.tsv proven as vendor data (39 blocks). carry.sh itself has never been run; carry.py only on the synthetic repo.
- Working on: gen_data.py (Layouts, _PDATA, .text data section, declared types, blocks), check_data.py. The reconstructed line tails are to be marked for main.
- Lesson: an `rm` with a bare variable is refused as a whole command; send reports only after the step has finished.
- Patches 1 and 2 are pushed to FullDecomp by main. README has to say that carry.sh is unproven until a later snapshot is carried from the one I take now.
- Check (2) of the copies tool, corrected by B: a caller missing in moved.tsv is a fault only if ALL THREE hold: not in moved.tsv; the name is no alias of the row at retail_address;
  the object's own copy lacks the exe's bytes. 150 of B's 320 caller uses are untested, my complete run settles them. 107 of the 184 pairs are placeholder bodies around a helper no
  object defines (may also be open names). Sheet: agents/B/state/STRONG/research/sheets/WRONG_BODY/ on FullDecomp (README, three tables). Read it from git show, do not move wt_lk.
- gen_data.py and check_data.py are placed from the change files (all code lines present); one deliberate change: decide() uses class members for `T*`/`T[]` names only if the name is known to be an array.
- From GEN6 via main: gSkinIME (013ac708) is no row fault: the word at +4 is a colour (member symbolColor), a number. Take it from the member types of the declared class; only if that is not known, a
  one-line entry with this reason. GEN6's next kit gives CODA its full size in 01224ba0 and removes the names of places inside it (0143bb5c, 0143bb70, 0143bbd4, 0143bbfc) and inside g_SalCaps
  (0139c988..): until it lands mark them "known, GEN6" in the open list.
- 01:33 handed over: patches/LK2_3_data.patch (gen_data, check_data, gen_vendor_objs cut, chain.sh, tables.sh, test_blocks, test_small). Applies to fca79e293d.
- Plumbing set: lp0 / out0 in the lane folder (419 objects, throwaway). chain.sh ran through on it; 5 check_link errors there come from 248 self names removed by hand (to be confirmed at the snapshot).
- Snapshot recipe: when the five logs say DONE: LP=$L/lp1, FABLE_ROOT=wt_lk (still 7b8a205111, equal to wt_census in rebuild/), build_objs.py 3 under nice -n 10, tables.sh, chain.sh, chain.sh tests.
- Next: open_report.py (kit column), check_copies.py (four lists, two deliberate mistakes), find_addresses.py.
- Patch 3 is pushed to FullDecomp by main (its four points accepted).
- Rules for the snapshot (main): the 5 check_link errors on the finished objects count as open until the full snapshot shows 0; read them one by one there, do not assume the cause; any that is left comes
  before the open list. Pin the snapshot to the FullDecomp tip at the moment the census is full (expected 02:10 to 02:40) and say which commit; check that it equals wt_census in rebuild/. nice 15 until then.
- CORRECTION: check_link on the small set said "rows without their function 31", not 5 (the script prints only the first five; read wrongly in the patch 3 report). The 248 names removed from the small
  self.tsv cannot be the cause: rows_there() skips rows without a self name. Cause not known. The full snapshot must show 0; read ALL of them there.
- check_copies.py written (copy in the keep folder), runs on the small set; its test is not written yet.
- The 31 rows of the small set are explained and measured: all 31 self names come from shortened Leaf lines (no census entry), none is a symbol of the original object, and original and finished object have the same symbols. No function was lost. Full snapshot must still show 0.
- check_copies.py + test_copies.py work on the small set (6 of 6 mistakes noticed, 0 other lines; the 234 faults there are the same uses check_link calls wrong). Not in chain.sh yet, no patch yet.
- Patch LK2_4_copies (check_copies, test_copies, open_report, test_open_report, chain.sh, README) cut, applies to origin/FullDecomp, copy equals the worktree. known_open_names.tsv = the announcements of GEN6 for --known.
- Next: find_addresses.py + test, then Job G tools on the small set, until the census is full; then the snapshot first.
- Patch LK2_5_addresses (find_addresses, test_addresses, chain, README) cut on top of 4; both apply to origin/FullDecomp. Next: Job G tools on the small set.
- ORDERS from main: (a) NE4 question: is a data name that differs only in the ?A0x hash bound to the defining object's variable? Code says yes (gen_data.py binds by address; exactly one EXTERNAL variable there), file-private
  (_WEAPON_DESCRIPTION_STRING, 0121ab5a) goes through gen_vars (__lkvar_). Real test with NE4's 14 new objects: lanes/LK2/lp2, out2; then add a small test and tell main before the kit lands.
  (b) owner's question on the 3,470 differing copies: report for the snapshot exactly: private names reached in the finished objects, from where (code, table, exception data), whether each reached body equals the exe;
  any reached and different one FIRST in the report. check_copies.py list 1 gets a `from` column and follows copies through equal copies.
- Patch LK2_6_private_names cut (test, check_copies with used_from, chain, README): 4, 5, 6 apply in order to origin/FullDecomp. NE4 question answered: covered for all 14 (13 external, 1 file-private as __lkvar_013b8bac).
- Patches 4, 5, 6 are on FullDecomp. Census full near 02:08 (second workers wrev-*); still: "DONE" in all five wfill logs is the sign.
- main: state the number of "not read" uses separately and what stands behind them. FUNCLETS (finding of B): for a funclet row the census takes the first funclet with equal bytes, its names can belong to another
  funclet (12 of 67 lines wrong). callers.tsv and private.tsv must place a funclet from the object itself (the row's own label) or list such uses separately as "funclet, name from the census".
- Job G so far: gen_exe.py (settings, order, resources, exe.rsp) works on the small set, header equals retail; /OPT:NOREF because retail has it (SDK_NEEDS.md, debug directory). check_exe.py being written.
- Patch LK2_7_exe cut (gen_exe, check_exe, test_exe, run_link, chain.sh exe / exetests, check_copies: reason of each not-read use, funclet rows that no table places). Small set: 8 of 8 deliberate mistakes noticed.
- Snapshot: lanes/LK2/snap.sh -> lp1 (3 workers, nice 10), then chain.sh on out1, chain.sh tests, chain.sh exe. Start when the five wfill logs say DONE.
- The 45 rows not found in the small exe are explained: 31 with shortened Leaf names, 14 without a census entry.
- Patch 7 is on FullDecomp. Rulings of main: /OPT:NOREF confirmed. Report the size of the exe and how much of it is private copies (owner decides later whether unused copies go). The exe stays in the lane
  folder, never in a git tree, and nobody runs it here. On the full snapshot explain EACH row that is not found; no class becomes "expected" without an example of each kind.
  Snapshot: a worktree of its own at the pinned commit (lanes/LK2/root), 2 workers, nice 15 while the landing runner works.
- SNAPSHOT started 02:09 UTC: pin bfafb86bb498fd65fd6f33f5687cabd851e6b62e in lanes/LK2/root, objects in lanes/LK2/lp1, log lanes/LK2/snap.log. Tools from wt_lk.
- 02:11 restarted in WINEPREFIX=$S/wine/prefix2 (main: runner uses the first); log lanes/LK2/snap2.log; chainenv.sh sets prefix2 for all my jobs. The two SRC_FAIL census entries (006755a0, 0122aeb0) already carry the right names.
- Patch LK2_8_lists (gap_words, exe_size, check_copies --sites, chain REPORT/SITES) cut, not yet reported to main. B sheet at lanes/LK2/wb.
- 02:18: snapshot build about 5 objects/s (2 workers, nice 15, beside the landing): done about 05:15 UTC. The older tests stop on the small set because the cases they need are missing there.
- Patch LK2_9_test_lists cut (after 8).
- When landq.log has no running kit for 5 min: stop snap.sh + build_objs by PID, remove lp1/src, run lanes/LK2/snapn.sh 4 >> snap2.log; back to 2 when the queue runs again (main 02:20). Then lanes/LK2/full.sh runs the chain on out1. Patches 9 (tests) and 10 (uuid.lib for _IID_IPersist) cut.
- 03:12 (main): build order reversed, 4 workers (BUILD_ORDER=down snapn.sh 4 >> snap2.log) until it meets the landing gate (which compiles upwards from 006f5850); then 2 while a kit is in the gate, 4 when idle. Stop: kill snapn.sh, SIGSTOP build_objs, wait for cl, move complete objects, kill. lp1/obj must stay ($S/warm/orphan_warm.py reads it). Patch 11 = BUILD_ORDER.
- 03:44 (main): part.sh builds $S/warm/todo.txt (7,279 rows of the gate) first with 6 workers, no nice, upwards; writes $S/warm/todo.done; then goes on by itself with snapn.sh 2 >> snap2.log (nice 15). stopbuild.sh stops a build without loss. 4 workers when the queue is idle.
- 04:03 part done (7,279 rows; 00a2bd20 is thin), full build goes on with 2 workers.
- 04:0x (main): part2.sh: todo2 (6 workers), todo3 (4, nice 5), each writes $S/warm/todoN.done, then full build with snap10.sh 4 (nice 10) >> snap2.log; log part2.log.
- 04:56 SNAPSHOT COMPLETE: 55,399 objects, 0 compile failures, tables done (rows 58,956; link set 55,387). full.sh runs the chain on out1, log full.log.
- 05:06 chain on out1: check_link of finished objects: rows without their function 0, 3 open names (report/LINK_STILL_OPEN.tsv), check_data OK. open_report rc 1: 148 closed without explanation -> look.
- 05:08 root moved to d9be0fb1bac4df87bd6c90a1ecbf09c1623d8d87 (old pin's tree as plain copy in root_old); carry_run.sh -> lp3 (OLD_ROOT = wt_census fa48c665, read only), then chain on out3, then exe_full. out1/lp1 stay.
- 05:16 out1: all chain steps OK (0 faults; private names reached 1 of 3450, 3 uses, all equal; B sheet 1251 of 1251 settled). tests running on out1 (tests1.log). carry planning (carry.log).
- 05:32 FOUND: 26 names with equal copies marked `no duplicates` (cl, out-of-class) -> LNK2005 in a link without /FORCE. gen_cut.py now gives them selection any (duplicates.tsv), check_link.py counts double.tsv as error, test in test_names.py. out1 is WITHOUT that; out3 gets it. Tests repaired: implibs (path through a link), vars, data, names.
- 05:50 out3 (pin d9be0fb1ba, lp3): CHAIN OK, 0 open names, 0 defined twice, copies lists 0 faults, 1 of 3459 private names reached (3 uses, all equal). 05:56 link of the exe started: EXE=lanes/LK2/exe_full, log exe3.log, no FORCE.
- main 06:0x asks (after the exe): (a) the 11 differing copies of B_REFPAIRS_1 (6f23dbd018, DIFFCOPY_REF.tsv): each use must end at the home (004DA6F7 005BC080 005BC0A3 0053CC6A 0053CDA0 005B26E9), by uses and in the map; does the exe hold any of the 11. (b) B_CHARLESS_1 397f976288 (after snapshot): ??MCCharString@@QBE_NABV0@@Z home 0042A990; objects 00490BE0 (40 b), 00CBFB7D (37 b) differ: what does the present link pick. (c) exe report: say what was checked by reading the file, what only running shows.
- 06:08 dc2.py on out3: the 11 copies of B_REFPAIRS_1: only the home definition exists in the finished objects, all uses go to it (0076ba70, 0076bac0 are thin rows of 00768210); map check open. ??MCCharString (B_CHARLESS_1): in the present link private, 221 copies, 0 reached; 00490BE0 40 b: no user left; 00CBFB7D 37 b: 3 users (lower_bound copies), none reached.
- 06:20 link time: quadratic in the length of the common start of the object names. Hard links with reversed address as name (v/0ec0447700.obj style) = ~6 min instead of 2.5 h of CPU. Asked main whether to stop the present run. Doing: gen_exe.py short names + byte comparison on the small set.
- 06:22 (main agreed): slow linker stopped, fast link runs (run_link.py with short names, short_names.tsv beside the exe), log exe3.log. TODO: README cause + table, a test for run_link.py, patch.
- 06:47 exe linked without /FORCE; reading check_exe errors. main wants also: symbols made private in 0083ebd0, retail MSVCP71 call + slot, uses at another place, export of 005da680, sizes beside retail.
- check_exe findings: reserve@basic_string at 0083EC5B goes to MSVCP71 (retail 00777DB0) REAL; 8 rows with wrong text; __TI1/__CTA1 throw types; rewriting check_exe to compare whole things (same()).
- main 07:0x: wants LIST for B: all names an object uses or defines for a landed function that an import library also has (row, retail target, reached or not). Full report: check_exe errors in 3 groups (faults of the exe w/ address + what the game does wrong; faults of the check; cannot judge by reading). 005DA680 goes into a kit of main.
- 06:55 LIB_NAMES.tsv sent. exe5.sh runs (chain from gen_cut + second link into exe_full; first exe kept in exe_first). NOW: rewrite check_exe same().
- main 06:58: make the cut safe in general: use bound to the home row when a copy is cut; gen_cut must STOP if a use would end elsewhere; prove on whole set: count cuts, uses at home / other row / import library (last two 0 or explained). Numbers into the full report. 00C71710 cured, 00C33120+00C3FD20 to NE4.
- 07:1x gen_cut binds + followed(): 80999 uses: 80951 home, 26 own row, 0 other, 0 library, 22 several (open, unreached). exe5.sh runs from gen_vars. ce_new.py = new check_exe (L/ce_new.py), to be trimmed (tables: length to last slot; text inside data.obj; const data in retail .text).
- check_exe new: 41 lines left on first exe (13 values w/o exception types). Next: users, exception types analysis, test_exe update.
- main RUNS exe_first in wine itself ($S/run_build, prefix $S/run_retail/prefix, screen :77): do not touch, do not press Accept. Wants path of 2nd build.exe+map AT ONCE. Never edit chain.sh while a run reads it (copy per run). Asked: is _IID_IQualityControl only a result of the quote error?
- test_names binding part OK; exe5 at check_data 07:11. Then: exetests, 11 copies in map, report.
- 07:17 SECOND EXE ready, copy in exe_second/ (never overwrite). path to be sent to main.
- 07:22 EXE2 checked: 39 lines (8 texts, 1 zlib table, 29 exception types, 1 table). tests5.sh runs (tests5.log). main asks: (1) FIRST part of report = TSV of all rows with such faults: row, place of use, retail, build, kind (string/exception type/constant/other), cause row source or build -> main gives rows out. (2) a TOOL: one compiled row object + row address + Fable.exe only: compares every string, fp constant, exception record behind relocated fields; test with deliberate mistakes; <1 s per row; for the landing gate. NE4 repairs 0099A6A0 009944A0 0047EEE4.
- row_data.py done (17 s all rows, 17 rows differ, all row source). NOW: test_row_data.py, KEEP/ROW_FAULTS.tsv, report.
- main order 07:2x: (1) ONE git patch on current FullDecomp (all changed gen/, row_data, chain.sh with own copy per run, README, build_objs) + test results; main adds row_data to land_check.sh. (2) compare the 18 lib data names. (3) the 9 variables with zeroed words behind: what retail has there, how size was fixed. (4) CharString only with a new snapshot. NO full link until asked.
- 07:33 tests5 (all tests) and tests6 (exetests after it) run. (2) done: 18 lib names equal. (3) facts read (all sizes proven by end marker / GUID 16 / __int64). Next: one patch LK2_13 on current FullDecomp, report.
- 07:45 patch LK2_13_all.patch (on FullDecomp) cut, all 19 test programs OK. Report 1-3 to main next. Then: LINK_DUPLICATES.tsv, plain addresses compare; wait for repaired rows / next snapshot.
- sizes of the 9 variables checked: no pointer in retail (code or data) to the words behind; report 1-3 sent.
- main: LK2_13 is on FullDecomp; exe 2 runs to New Game/autosave. Plain addresses: 21 of 21 cured on FullDecomp, nothing new (only 90 text pieces). LINK_DUPLICATES.tsv being finished. Third link only on request.
- LINK_DUPLICATES.tsv done (32 names, none reached, control ok). Extras all delivered. Wait for the third link request / next snapshot (then 397f976288 CharString check).
- NEW: main orders the THIRD LINK (origin/FullDecomp now, carry.sh, chain, link to lanes/LK2/exe_third, keep exe_second; 2 compile jobs, nice; check 3 texts PC_RING..; row_data --all; CharString 397f976288; report by SubagentHandback: sha256, map, rows.tsv, counts vs second link).
- 09:3x root moved to 83b8c40e2a; carry4.sh (lp1+wt_census -> lp4), log carry4.log; then chain on out4, exe -> exe_third
- third.sh waits for carry4 and then runs chain (out4) and link (exe_third), log third.log
- 10:20 exe_third linked, EXE OK 0 errors. Now row_data --all, texts, CharString, counts, exetests, report.
- 10:3x third link done: exe_third/build.exe sha d8e42e38ff89, 0 errors, row_data 0 differences, texts right, CharString row at 0042A990 (nothing in retail calls it). Final report by SubagentHandback. root worktree kept at 83b8c40e2a.
