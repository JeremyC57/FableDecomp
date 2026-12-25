# Wrong and short class tables (A's sweep, full list of 2026-12-24 20:13 UTC): order and rules for all builders

Source: rebuild/candidates/manual/naming/link_first/agents/A/table_sweep_2026-12-24/ (README, ALL_FAULTY.tsv, SLOTS.tsv, LENGTH.tsv).
Sorted for us: $S/research/sweep/GROUPS2.tsv (order 1 to 3, builder, group, class, fault, table, name, slots in Fable.exe, slots of ours, wrong rows).
2,205 tables, 3,047 rows. All rows are claimed for C. ASK_A is void: ED2's drafts are ours too (agents/A/FROM_ED2_2026-12-24, unproven drafts).

| Builder | Groups | order 1 (class A, wrong slots) | order 2 (class A, only length) | order 3 (class B) |
|---|---|---|---|---|
| CB1 | UI, LIBPK | 75 tables, 168 rows | 263, 273 | 68, 69 |
| CB2 | MODE, IPTR, ACTION | 54, 93 | 114, 199 | 261, 382 |
| CB3 | CTC, SCRIPT | 163, 297 | 156, 212 | 147, 186 |
| CB4 | DEF, AISTATE, OTHER | 70, 131 | 378, 558 | 456, 857 |

Kits that are built or in pre-check go first. Then order 1, then 2, then 3.

Rules
1. Read slots and length in Fable.exe yourself; A's list is the start, not the proof. The length ends before the first word that is no address in .text, or the next table that anything refers to.
2. **By class, not by row.** One shared header with the whole virtual list behind a switch (off by default, line-neutral) cures every row of the class. Take ALL rows that hold the table, also those listed for class B: one short copy left is enough for a wrong table, because the linker may keep it.
3. Names and order of the virtual functions come from the PDB class record, checked against the slots of Fable.exe.
4. After the kit no table it touches may differ in a slot or in length, in any row. The README names each table with slots before and after. A compares again.
5. A kit that touches such a row for another reason cures its table in the same pass, or the README says why not.
6. All rules on copies hold as always (6b: 0 CLASH, 0 outside copies that differ).
7. STUB slots and tables of abstract bases last.
8. **By tool, not by hand.** CB3 makes the tool (header list from the PDB record, local class out of the row, compile, compare row bytes + every slot + length + copies, print only what does not come out). Until it is measured, write by hand only the kits that you have already begun.
Size: about 80 rows per kit; one pattern in one header family up to 130.

Checking tools (CB4, asked by main; both only read):
- `python3 $S/lanes/CB4/r/vt.py OBJ...`: every class table of an object against Fable.exe: slots, length, names. Kinds: OTHER, PURE, STUB = wrong call; NOHOME = name without a landed row; SHORT = Fable.exe has more slots. `vt.py -t VA` prints a table of Fable.exe with the landed names. New home names that are not landed yet: `addr=name` lines in r/vt_names.txt. Needs `source $S/lanes/CB4/cb.sh` (FABLE_EXE).
- `python3 $S/lanes/CB4/r/vtreadme.py KIT`: README table of a built kit, slots at HEAD against now. Reads lanes/CB4/in/KIT and lanes/CB4/b/KIT/_work/obj (.head.obj, .new.obj); another lane copies it and changes the path L.

Tools: vtgate2.py (gate step 6; needs W, FABLE_ROOT, FABLE_EXE) checks slots and length of a table together (A, 20:19 UTC). The gate refuses a new short table; a landed row passes with HEAD verdict or better, and the README must name such a table.

Length, correction (CB1, checked by main): A's "slots in Fable.exe" is too small for some tables (CMenuEntry 117, really 157; CText 111, really 151), because bytes in code looked like a reference into the table. Compare with rebuild/manifest/rtti-vtables-full.tsv; where the two differ, read the table in Fable.exe and check whether the reference is a real instruction.
One row, one kit: a row that holds two faulty tables goes into the kit of the row's own class, which cures both (CB2's proposal).

List renewed 20:35 UTC (A corrected the lengths, all agree with rtti-vtables-full.tsv now): 2,164 tables, 2,944 rows. GROUPS2.tsv is made from it.

21:05 UTC: GROUPS2.tsv has 14 more tables with order 4 (abstract bases that A found later, ADDED_BASES.tsv): last group, with STUB. Do not cure one alone when you edit a row that holds it for another table: take it along.

OWNER, 2026-12-24 (chat): "You can do the wrong tables first". So this order is final:
1. Kits already in a build, pre-check or gate are finished first.
2. Then the table kits, order 1, 2, 3, 4 of GROUPS2.tsv.
3. Kits that only fix names wait until the tables are done, unless a table needs the name (a slot whose home has a made-up name).

## The table tool (CB3, 24.12. 22:00 UTC)

`(nohup setsid env -i HOME=$HOME PATH=$PATH nice -n 19 bash $S/lanes/CB3/r2s/tabtool.sh FOLDER TABLES.tsv > FOLDER.log 2>&1 & disown)`

- FOLDER: your own work folder, made at the first run (about 100 MB, mostly hard links). Never start it in $S/lanes/CB3. A lock lets one run at a time through on this machine; a second one waits.
- TABLES.tsv: one line per table, `address<tab>name<tab>slots<tab>row,row,...`, that is columns 6, 7, 8 and 10 of GROUPS2.tsv. Take ALL rows of a table. DEF tables are left out (CB4's generator).
- Time at a load of 20: about 20 s for each row, 60 to 70 rows in 25 minutes. Take 40 to 80 rows a run.
- The head is that of CB3's tree (first line of the log). Your build on the newest head proves everything again.

What it does: takes the whole virtual list from the PDB class record, checks it against the slots in Fable.exe, writes it (1) into the row's class, (2) better, into the shared header `engine/<Class>.h` behind `FABLE_RETAIL_VT_<CLASS>` (off by default) and takes the local class out of the row, (3) makes deleting destructors thin rows of the constructor's row. Then it checks with cl: bytes and callees of the row's own function, every slot and the length (vtgate2.py), new copies that differ, step 6b (strong definitions), and every includer of a changed header with the switches off.

Results in FOLDER/out:
- `REPORT.txt`: one line for each row (OK and how, or the first reason why not), then `TABLES`, `ROWS`: "right" and "right after a rename" are counted apart.
- `src/<row>.cpp`, `hdr/engine/*.h`; `PAIRS.tsv`: lines for HAND.tsv; `STRONG.txt`: CLASH lines, each one must be cured before a build.
- `RENAMES.tsv`: homes whose landed name is not the PDB's (home, old name, PDB name, PDBs, calls in Fable.exe, slots, rows). A slot counts as right only with the real name on the home's row. Rename the home in the same kit and send main the list first: one home may serve several groups.
- `INCLUDERS.txt`: text and preprocessor output of the includers of each changed header.

By hand, when a row does not come out: `FOLDER/handsrc/<row>.cpp` (a source of your own, checked like the others), `FOLDER/hand/engine/<Class>.h` (a header with a switch that the tool cannot find), `FOLDER/hand/defs.tsv` (`class<tab>switch`, always set for rows over that class). Then run again.

`LANE=$S/lanes/CBn python3 $S/lanes/CB3/tools/tokit.py FOLDER KIT TABLES.tsv` puts the wholly right tables into in/KIT (src, hdr flat, NEW, rows.txt, MODEL.tsv, KIT.tsv, HAND.tsv, LEFT_TOOL.txt). in/KIT is made anew for src, hdr and tests. New and changed headers need a claim before the build.

What usually stays for the hand: a constructor and a deleting destructor that do not fit one file (the destructor is inline in the class: put its body into the header or both functions into one file); constructor lists that the header's class refuses; a new header has only the virtual functions and the members, so add other members that a row calls.
Not found by the tool: made-up names inside the rows, records (LABELS, DESCRIPTIVE), README text.

22:0x UTC, LENGTHS: five tables are one slot too long in GROUPS2.tsv and rtti-vtables-full.tsv, because the word behind them is text: 01239abc CThing 46, 0125b1c4 CTCSoundPlayer 28, 0125be0c CTCBase 28, 01267720 CModeSad 12, 0129b388 CThreadedFileCallback 3. Write the right length, never an extra slot. A is asked to correct the gate; if step 6 stops one of these five for its length, tell main.
LENGTHS, all of them (CB3): the rule "the last word counts only if it is a function start in rebuild/manifest/functions.tsv", run over every table of GROUPS2.tsv, gives 26 tables that are listed too long, not five; the words behind each are text (UTF-16 or ASCII), and none is a landed row. List with the right numbers: research/VT_LENGTHS.tsv. In all other tables of the list every word is a function start. The table tool and research/vtlen.py use the rule now.

21:50 UTC: A has corrected the 26 lengths in the manifests and its list (d3cddee114). GROUPS2.tsv is made from it: 2,149 tables, plus 14 of order 4. Merge that head before a gate of 0124a994, 01244678 or 0122e65c.

22:3x UTC, from main:
- The tool's step 6b works (control: 15 known clashes found, 0 in both lists). All builders may make kits from it.
- HOME_CHANGE.tsv: deleting destructors (??_G, ??_E) and templates are pick-any by nature, the gate asks no line for them (home_change.py, why()). A line and A's MAY list are needed only for other functions that turn from strong to pick-any: constructors, ordinary destructors, plain members, thunks if step 7d says NOT STATED. Send main only those.
- Run kit_tests.py on the inputs before the build: a whole table makes a test link every virtual function of the class.

23:0x UTC, CB3, additions to the tool:
- FOLDER/out/HOME_CHANGE.tsv lists the homes that turn from strong to pick-any (deleting destructors and templates left out); send main each one before the build.
- tokit.py also tidies the sources (comment block on top, no line twice), drops headers that no row needs, tidies the lines added to changed headers, and takes hand-written homes outside the tables (FOLDER/handsrc) into the kit. It makes src, hdr and tests anew: keep your own tests elsewhere and copy them in after it.
- Tests on the inputs before the build: `bash $S/lanes/CB3/tools/pretest_ht.sh KIT [row...]` reads CB3's folders; copy it and change the paths. It does not need the gate tree. A row whose object stores a whole table needs a test that supplies every virtual function of the class.
- A home whose slot name was made up needs a source of its own under its real name (FOLDER/handsrc/<home>.cpp); "right after a rename" in REPORT.txt lists them.
- `python3 $S/lanes/CB3/tools/compgen.py CLASS`: says from the class records of both PDBs whether constructors and destructor are the compiler's own.
- CB3's draft for 004e0c61 (CTCHaste, table 0x012423CC) lies in lanes/CB3/out_ctchaste/ (004e0c61.cpp, CTCHaste.h with FABLE_RETAIL_VT_CTCHASTE, claimed). For CB4's C_MAPCTOR_2; not built on the newest head yet.
- 23:2x UTC, from main: three UI tables of definition classes go to CB4's generator (C_DEFTAB_6, with 00630350): NUISystem::CUIStateDef 0125871c (only 00630350: the table has 25 slots, 00720050 behind it is the start of the text "Prerequisites"; 006250b0 and 00625160 are whole at HEAD), NUISystem::CUIIconsDef 01230f54 (00431be0), NUISystem::CUIDef 01259f8c (006301a0). RTTI and both PDBs have the namespace NUISystem for all three; 00630350 writes its table under the global name at HEAD.
- 23:3x UTC, first tool run on ACTION (CB2): of 44 tables 1 right, 1 after a rename, 42 open. The tool carries classes with a good shared header (CTC); groups with local classes, wrong bases or one row that holds many tables need the headers first, by hand, then the tool. Run a sample of 5 tables of a new group before a long run.
- 008f55f0 (CB3, TABDTOR_2 rest) goes to CB2's C_ACTION_1.
- 23:4x UTC: 0x01267F00 CModeBerserk (007409c0) and 0x012856E4 CModeCarryingWeaponStand (008d7c20) with their deleting destructors 00740a60 and 008e3610 go from CB4 (OTHER) to CB2 (C_MODETAB_2): they are creature modes.
- 23:5x UTC, from main: C_CTCTAB_1 makes 106 rows right, but 27 of its tables are still short in 32 other rows (list below). New kit C_CTCTAB_5 (CB3), before C_CTCTAB_4: 004d63fb 004e1856 0056ac10 0065b400 0071a670 0072a630 0072a680 0072e690 0072e6c0 0073af00 00771a70 0077f5c0 00781df0 007865e0 0078c210 007941d0 0079a6e0 007a09b0 007a43a0 007b5ba0 007c4bd0 007c5560 007c6760 007c77d0 007c81b0 007c8540 007c87f0 007ca830 007cd390 007cd810 007e0b50 007e2730 (0056ac10 and 007e2730 after C_SIG_1 has landed). Every table kit says in its README which rows outside it still hold one of its tables.
- 2026-12-25 00:2x UTC, from main: C_SIG_1 has landed (head a9a7e9998a). 008c8f70 008c8c30 008c91e0 (table 01281d9c) go from CB4's C_SIG_4 to CB2's later C_ACTION_2; the drafts are in lanes/CB4/in/C_SIG_4.
- 2026-12-25 00:3x UTC, from main: classes in an anonymous namespace (PDB name with ?A0x) are NOT moved to global scope. Settled rule for all accounts: they wait for one shared unit (one file with all functions of the family, the rows as thin rows of it). Kraken actions: 12 tables, list in the log, later kit C_KRAKEN_1. Other families of this kind: put them on the list, leave them out of the table kits.
- 2026-12-25 00:5x UTC, from main, for all builders: A's gate stopped C_CTCTAB_1 because 0x007E2D70 wrote its own body for a constructor (only for MakeOne) whose home had got the PDB name in between. RULES: (a) a row never writes a body for a constructor or destructor under a PDB name unless it equals the home; declare it, and get the table through the implicit copy constructor or a thin row. (b) Before every sha run `S=$S bash $S/research/stagecheck.sh KIT N` on the current head: "COPIES DIFFERENT, NEW" has to be 0.
- 2026-12-25 01:0x UTC, from main: A (log, 01:04) gives C every header that stands under A for ED1 in the claims file; send me the names, I write the claim line. Check that the file has not changed at HEAD since you last read it.
- 2026-12-25 01:1x UTC, from main: 004d56f3 leaves the reserve kit OWN_2 (now C_CTCTAB_5). New small kit C_CTCUSE_1 (CB3): 0072a630 0072a680 0072e690 0072e6c0 004dbf76 004da939, waits for A's answer on 0x004DA939.
- 2026-12-25 01:2x UTC, from main: second family in an anonymous namespace: CCreatureAction_Summoner* (0096ff10 00970240 009702d0 00970370 009704d0 00970500 00970530), stays out like Kraken.
- 2026-12-25 01:2x UTC: CB2 takes from C_SIG_3 (settled with CB4): 007eb2d0 007ee7e0 00843840 008438c0 00860060 008c7fd0 007eb390 (C_ACTION_3), 008430b0 (C_ACTION_4); 00693b30 stays with CB4, after those kits.
- 2026-12-25: CB1 takes 0041a8d0 0054a5d0 005540f0 (out of CB3's C_TABFN_4) and 0055c560 (out of CB2's C_R3PLAIN_3) into C_UITABLES_3.
- 2026-12-25 02:04 UTC, load rule: while two gates run, ONE trial at nice 19 may run on the whole machine; take the lock: flock -n /tmp/claude-0/s/912842151751/scratchpad/lanes/trial.lock <command>. If the lock is taken, wait.
- 2026-12-25: CB4's order for OTHER: animation filters (after C_MODEDEL_1 and C_MODETAB_2), shaders, counted pointees, files, script objects; AISTATE (179 rows, 2-3 kits); small families; the 297 rows of 220 single classes last, at most ~25 headers per kit. 972 rows open in OTHER + AISTATE.
- 2026-12-25: C_KRAKEN_1 (78 rows) and C_SUMMONER_1 (19) are CB2's; the nine rows 00924720 00925330 00925440 009254c0 00925560 009255e0 00925700 0096ff10 009702d0 leave CB4's C_SIG_4.
- 2026-12-25: used copies that still differ in landed C_CTCTAB_1, as before the kit: 0065b598 (0040f020), 006cf1d0 (004da2ac), 007676a0 (005b26e9). For C_COPYCURE_1 (CB2) or a CTC kit that opens the row again.
- 2026-12-25: 0098abf0 0098de90 009e1690 00bd9ed0 and engine/CVertexShaderConstantLayoutEmpty.h go from CB1 (C_SHADERNAMES_1, C_ENGNAMES_3) to CB4 (C_SHADERTAB_1), tables first.
- 2026-12-25: 00bdaf60 00bdaec0 go from CB1 (C_ENGNAMES_3) to CB4 (C_SHADERTAB_1); engine/CLocalDetailPrimitiveRepeatedMesh.h: CB4 before CB2's C_SIMPLEPOOL_1.
2026-12-25: A's second run is in agents/A/table_sweep_2026-12-24 (ALL_FAULTY.tsv, base 17bd819faf): 2,000 tables, 2,661 rows, none that GROUPS2.tsv does not have; 251 rows cured. For progress count against the new file.
- 2026-12-25: the owner goes down to three builders. CB3 pauses after C_CTCTAB_5; what is left of CTC and SCRIPT then stands in lanes/CB3/STATE.md and goes to CB1, CB2 and CB4 when their own groups are done. Nobody starts on it before main says so.
- 2026-12-25 (CB2, on main's order), thin rows and step 6b: a thin row holds every function of the file it includes, so it can bring a second copy of a strong home, and a renamed constructor can meet a row outside the kit that writes the same constructor out. Before you hand in a build (or on trial objects) run
  `python3 /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tools/newdef.py --objs DIR --rows FILE --src DIR --out DIR --tree YOUR_HEAD_TREE` (DIR of --objs: ROW.new.obj and ROW.head.obj, after a build its _work/obj; one minute for 100 rows; the head of the script says more). "clashes 0" is needed; HEADPAIR lines stand at HEAD already and are named in the README; SELECTION strong -> pickany needs its HOME_CHANGE line.
- 2026-12-25: head c697563df9 has a faster cc.py (0.3 s less for each compile, same answers) and a faster head_path. Move your work trees to it before the next long run.
- 2026-12-25: the CTC and SCRIPT groups (agents/C/state/HANDOVER_TABLES/ROWS.tsv, 427 rows) go to a second session on another machine, branch FullDecomp-B. Nobody here touches those rows; CB3 still finishes C_CTCTAB_5.
- 2026-12-25 (CB4, asked by main): one address, one name, before the build: `cd TREE_AT_HEAD && python3 /tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/r/onename.py KIT` compares every callee name of the trial (in/KIT/HAND.tsv; with -q the "callee old -> new" lines of qk/KIT/c/*.out) with the name of the home (in/KIT/names.txt, else self_symbols.tsv) and prints homes that would keep another name, and addresses that get two names. The tracker finds them only after the build. The paths in its head are for lane CB4: copy it and change `I`.
- 2026-12-25 (second machine): the table tool says OK although the home of slot 0 (deleting destructor) still has a made-up name, and does not list it in RENAMES.tsv (examples 00765810, 007512a0). Look at slot 0 of every table by hand, or with vtkit.sh / onename.py.
- 2026-12-25: research/pe/who.py cut its list of call sites off at 14 until 04:20 UTC without saying so. Look again at every count of exactly 14 that came from it.
- 2026-12-25 (CB4, asked by main): callers of every renamed home, before the build: `TREE_AT_HEAD=/path/of/a/clean/tree python3 /tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/r/callkit.py KIT` (default wt_coord; `source e.sh` can change your folder, so the script goes there itself). It takes the homes of in/KIT/names.txt whose name differs from self_symbols.tsv, finds every call in Fable.exe with research/pe/who.py (FABLE_EXE set), gives each call to the landed row that holds it, and prints the callers outside in/KIT/rows.txt that bind another name than the new one. The bound name comes from the census object of the row, $S/census/cache/ADDR.SHA1.tsv, and SHA1 must be the sha1 of the row's source file at HEAD: run it in a tree that stands at the newest head, never in a tree with your own edits. "NO CENSUS ENTRY" means that no object of this source was made: compile the row once and read its undefined symbols (r/symsof.py OBJ PART). "NO PAIR" means that the object has no resolved call there: look by hand. `callnames.py ADDR...` does the same for single addresses. For your own lane: the path L stands in line 4 of callkit.py (copy it, or give it your lane). A caller that stays open goes into OPEN_CALLERS.tsv of the kit (caller, home, name bound now, new name of the home, later kit; r/opencall.py KIT writes it, r/later.py holds the later kits).
- 2026-12-25: the same script cut its second list, `words` (class table slots that hold the address), at 6 until 04:28 UTC. Look again at every count of exactly 6; callkit.py must be run again if it uses that list.

**clash.py: step 6b on the trial objects** (CB4, 2026-12-25). Run it after the trial and before the build, beside newdef.py:
  `cd HEADTREE; FABLE_ROOT=HEADTREE python3 /tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/r/clash.py KIT...` (reads in/KIT/src and qk/KIT/c/ROW.n.obj of CB4; for other lanes change the two paths; one compile per distinct home, kept in homeobj/).
It takes every function that a trial object defines, looks up its home (self_symbols.tsv and the Leaf lines of all landed rows, with the new names of the kit), compiles that home from HEAD and compares how both are defined. A line means: the home is strong and the kit's object holds a pick-any copy, or both are strong. The gate stops there with LNK2005.
What newdef.py does not find: copies whose home lies outside the kit under an unchanged name, for example `??1CTrophyDef@@UAE@XZ` beside the kit's `??_G`. The pre-check does not find them either, it does not run step 6b.
Cure: take the home into the kit as a thin row (compiler-written or inline: strong to pick-any, HOME_CHANGE.tsv and a MAY line of A), or declare the function in the kit's row.

**slot0.py: the name of slot 0's home** (CB1, 2026-12-25; main: before every sha of a kit with class tables). The table tool and vtgate2.py say OK whatever slot 0's home is called, so a deleting destructor can keep a stand-in name.
  `cd HEADTREE && python3 /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1/t/slot0.py VTGATE_LOG HAND.tsv` (needs FABLE_EXE; VTGATE_LOG = vtgate2 output of all objects of the kit, HAND.tsv = owner old new target).
It reads slot 0 of every table in Fable.exe and prints each home whose name (kit, else self_symbols.tsv, else the row's Leaf line) is not ??_G / ??_E. A class without a virtual destructor has a normal function there, an abstract one __purecall: these lines are right. Any stand-in name is renamed in the same kit (compiler-written ??_G as a thin row of a row that writes the table; look with clash.py which one, it must bring no new copy of a strong home).

**newhdr.py: new headers against local classes** (CB2, 2026-12-25; before each build of a kit that brings a new engine/*.h). A row of the kit that still defines a class of its own for which the kit brings the first shared header gains SHARED_HEADER_AVAILABLE, and the gate stops at step 1e. `python3 /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tools/newhdr.py KIT` prints these rows (reads r/KIT/in.txt, r/KIT/inc/engine/*.h and r/KIT/e/ROW.cpp of CB2 and the HEAD tree wt_cb2_g; change the paths at the top for another lane). "NEW HEADER: stops the gate" has to be 0; cure: the row takes the shared header.

**Used copies of ??_G of CIntelligentPointer<T> with 30 instead of 28 bytes** (CB3, 2026-12-25). The table of `CIntelligentPointer<T>` in a constructor's object uses them, and Fable.exe has them compiled for size. The cure is a landed switch of `engine/CIntelligentPointer.h` in the row, no header change and no pragma in the row:
  `CThingCreatureBase` (0x004D6915): `FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32`; `CThingObject` (0x0065D7BA): `FABLE_RETAIL_TAVERN_TABLE_POINTER_OWNER_PASS33`; `CThingAICreature` (0x004D6931): `FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32`; `CThingDeadCreature` (0x008FEA41): `FABLE_RETAIL_CINTELLIGENTPOINTER_CTHINGDEADCREATURE_SIZE_BODY`.
  `~CDefPointer<CDefClassBase>` and its `Release` with 27 instead of 24 bytes (0x0048550C, 0x00485033): `FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY`.
  The header must be included before any optimize pragma of the row, because the switches end with `optimize("", on)`. Checked in 0x007941D0, 0x007A09B0, 0x007C6760, 0x007CA830, 0x0079A6E0, 0x0065B400: only the wrong copies change. (The one for `CThingDeadCreature` I did not try.)

**TEXT_SITE.tsv and the row-wide pair** (CB2, 2026-12-25; first used in C_MODETAB_3). A place listed in TEXT_SITE.tsv must not also stand in the kit's pairs (HAND.tsv: owner, `??_C@...`, the variable, its address). With both, the build maps every use of the text in that row and stops with "leafeq --text-site fails: relocations differ". Keep the TEXT_SITE.tsv line and take the pair out.

## Before every sha: local_models.py must not say STOP (2026-12-25, main)
Run `python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/local_models.py KIT_DIR` from a checkout. The gate does not look at this, the hand-over does. REVIEW lines can be accepted when I read them. STOP lines cannot: the same new class in two or more row files (helpers in an anonymous namespace too) belongs in a shared header behind a switch that is off by default; so does a local class that has a header. C_DEFTAB_1 had to be built and gated twice because of this.

## trial.lock: take it once, and look when you wait (2026-12-25, main)
A script that holds lanes/trial.lock must not call another script that takes it (deadlock from 06:24 to 07:06 today). If you wait longer than 10 minutes, look who holds it: `fuser -v lanes/trial.lock`, then `ps -o pid,etime,time,args -p PID`. A holder whose CPU time does not grow is stuck: tell its owner and main; do not kill what is not yours.

## Before every build: no landed row outside the kit may use a name the kit retires (2026-12-25, main; script by CB2)
`bash /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/prekit.sh FOLDER` (absolute folder with in.txt = the rows, and HAND0.tsv = address, old name, new name, tab-separated). It has to say "other names 0" and "groups to look at 0"; each row it names joins the kit, or main accepts it. It takes about a minute and changes nothing.

**gone_scan.py: tables that a row stops writing** (CB1, 2026-12-25; before each table build, with newhdr.py). When a destructor or a caller no longer writes a table that it wrote at HEAD, gate step 6 wants a VT_GONE.tsv line with a row, in the kit or landed, that writes the table WHOLE; a constructor that still writes one slot does not count. `python3 /tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/r/gone_scan.py KIT...` (kits of CB4's lane; reads in/KIT/rows.txt, in/KIT/VT_GONE.tsv and qk/KIT/c/ROW.n.obj) prints LINE = add this VT_GONE.tsv line, NONE = no whole writer: that writer comes into the kit, or its kit lands first.
- (CB2, 2026-12-25) Before every build: `python3 /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/g0.py KIT` lists every deleting destructor (??_G) that a trial object of the kit writes and that has no home under that name, with its address from slot 0 of the class table (gate step 5: "REACHED, no home gained"). The landed row of that address then joins the kit as a thin row of the file that writes the table. It reads lanes/CB2/r/KIT/in.txt, e/ROW.cpp, e/ROW.obj and HAND0.tsv; another lane copies it and changes the folder.
