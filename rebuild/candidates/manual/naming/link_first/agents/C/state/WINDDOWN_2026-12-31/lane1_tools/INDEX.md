# Scripts of lane 1 used for C_ONE_11, C_ONE_16 and C_NCURE_14 (text files, copies as they stand on 31 December 2026)

They come from swarm/names1, swarm/names1/p11, swarm/names1/k16 and lanes/CB1/v12/one11 of the scratch folder and still hold its path (S=...): set it anew before use.
They call tools of the repository (tools/decomp_pipeline/linux_lane/lane_tools) and of lanes/CB1/t, which are not copied here.

Order for a kit, before it is packed: p11/sample.py (compile), p11/chk.py (own function and copies), p11/testchk.py (tests), p11/fin16.sh (tables and input folder), names1/orph.sh (step 3d), names1/step6.py (step 6), k16/used_all.sh and k16/reln.py (used copies), names1/outcopies.py (outside copies), k16/six.sh (step 6b), k16/vars.py and k16/vcmp.py (is each control needed?). After the landing it waits for: k16/lay16.sh (lane folder on the new head), lane/repack.sh (pack). The moves are measured on the head by the pre-check, not derived.

## names1

- `names1/base.py`: base.py: shared data. Folder of the scripts = HERE; tree of the head = $W; scratchpad = $S (env1.sh sets both). REST = the two-name addresses no running kit finishes.
- `names1/dem.py`: dem.py: demangled parts of a name
- `names1/dropexp.py`: dropexp.py KIT [write]: lines of names1/in/KIT/EXPECTED_ADD.tsv for handler addresses that the table proposal bound (parent's __ehhandler$ line with a target) and the lane kit binds no more
- `names1/env1.sh`: source env1.sh : the surroundings of all scripts here. S = the scratchpad (its wine/env.sh is read), W = tree of the head (default $S/wt_coord). Set S (and W) first when yours differ.
- `names1/grade.py`: grade.py: grade(row, h, n, r, WANT) -> (grade, notes). Grades:
- `names1/hdrrows.py`: hdrrows.py KITINPUT OUT : addresses of all landed rows whose source OR test reaches a header of the kit (text graph) -> OUT
- `names1/lanekit.sh`: lanekit.sh NN MODELROW...: the lane 1 files of C_ONE_NN from names1's input, on the present head, made from those of C_ONE_03: drafts folder v12/oneNN, k/C_ONE_NN, kitwork/C_ONE_NN. Then in the background:
- `names1/orph.sh`: orph.sh KIT [KITFOLDER]: gate step 3d BEFORE the build, without a tree of its own: every name that the kit takes away (old column of RENAMED.tsv, deletes and replaces of TABLE_CHANGES.tsv, the HEAD
- `names1/outcopies.py`: outcopies.py KIT ROWS NEWOBJ HEADOBJ OUTDIR [run] : outside copies of the homes that a kit makes pick-any, ALL definers, no limit (main, 30 Dec, from C_ONE_15: 40 read of a name missed 12 of 90).
- `names1/readers.py`: readers.py HEADER.. : rows whose text reaches the header through includes (text graph, switches not looked at), directly and in all
- `names1/step3b.sh`: step3b.sh KITDIR: dry run, on a packed (or draft) kit folder, of the gate's steps 1b (catalog_edits.py) and 3 + 3b (table lines applied, residual-binder census), before a build. The code is the gate's own:
- `names1/step6.py`: step6.py KIT ROWS.txt OBJDIR HEADOBJDIR STAGE_SRC_ROOT|- VT_GONE.tsv|- [TABLES] : the gate's step 6 (land_check.sh, "# 6. vtgate2") on trial objects, before a build.
- `names1/thinof.py`: thinof.py LST: landed rows outside LST whose file includes a landed text of a row in LST (`row of parent`). The builder joins them to the kit by itself; taken.py and the claims need them named.

## p11

- `p11/base.py`: base.py: shared data. Folder of the scripts = HERE; tree of the head = $W; scratchpad = $S (env1.sh sets both). REST = the two-name addresses no running kit finishes.
- `p11/chk.py`: chk.py STAGE ROWS..|@FILE : the check while writing a text. Compiles the rows of STAGE (rebuild/src/compiled/.., changed headers in rebuild/include/..), compares each object with HEAD's
- `p11/copyhome.py`: copyhome.py STAGE ROWS.txt OUT [TESTS.tsv] : ANSWERS.md, answer of 29 Dec 19:00 (condition 4 for copies without a home). Run it over the grade 2 rows of a kit, after chk.py, tables.py and testchk.py.
- `p11/dem.py`: dem.py: demangled parts of a name
- `p11/fin16.sh`: fin11.sh: tables, copy report, input folder of C_ONE_16 (after kw16.sh). Ends FINEND
- `p11/grade.py`: grade.py: grade(row, h, n, r, WANT) -> (grade, notes). Grades:
- `p11/left.py`: left.py KIT STAGE|OBJDIR [obj] : per address of KIT in ADDR.tsv: rows whose object (compiled from STAGE, or read from OBJDIR/ROW.obj) still holds an old name of the address, or holds no wanted name at all. Reads ADDR.tsv, not dec.pkl.
- `p11/mkinput.py`: mkinput.py KIT STAGE OBJDIR OUT : the kit's input folder (src, tests, hdr, tables) as the pre-check (lanes/ahead) and the packer read it, from the stage and STAGE/tab. Tables that are written by hand stay (EXPECTED_ADD, LABELS, MANIFEST_REL
- `p11/prove.py`: prove.py: compiles rows at HEAD and with a changed text, compares the two objects and reads every call of the row's own function in Fable.exe.
- `p11/sample.py`: sample.py ROWS.txt STAGE OUTDIR : each row of STAGE compiled by itself with cc.py (the compiler call the gate grades with) into OUTDIR/obj, its text into OUTDIR/src, NAMES.tsv (address TAB name) from ADDR.tsv; time per row in OUTDIR/time.ts
- `p11/sh1.sh`: sh1.sh : to be read by every shell in p11 (S, W, paths).
- `p11/spec.py`: spec.py KIT : catalog names of the kit's homes, as desc.py + author.py of lane 1 write them at the build -> in/KIT/{CATALOG_EDITS,ORACLE_EDITS,MANIFEST_RELABEL,LABELS}.tsv, in/KIT/spec.tsv.
- `p11/tables.py`: tables.py: the table files of a kit, written from the objects as they are at the head (last step before the build; run it again after every new head).
- `p11/testchk.py`: testchk.py ROWS.txt OBJDIR OUT.tsv [TESTTREE] : the tests of the rows with the new objects, exactly as verify_and_land.behaviour_of runs them (alone first, then with the row's object).

## k16

- `k16/lay16.sh`: lay16.sh: the lane 1 files of C_ONE_16 on the present head, after C_ONE_11 has landed. Only headers that differ from the head stay in the input. lk.sh (background) ends LKEND.
- `k16/ov.py`: ov.py: t/ov9 tables = HEAD's reloc_bindings.tsv and self_symbols.tsv with the names of C_ONE_09 (called by used.sh)
- `k16/reln.py`: reln.py : used copies of C_ONE_16 that differ from their home: bytes and relocation names against HEAD's object (input k16/used.txt).
- `k16/six.sh`: six.sh : gate step 6b on the trial objects of C_ONE_16 (lane/trial6b.py); ends SIXEND.
- `k16/used_all.sh`: used_all.sh : usedcopies.py over all rows of C_ONE_16, on the head's tables with the kit's names (ov.py) -> k16/used.txt.
- `k16/vars.py`: vars.py OUT : variant stages, one control taken out per row and variant
- `k16/vcmp.py`: vcmp.py : objects of the variants of vars.py against the kit's objects, function by function (what does a control change?).

## lane

- `lane/comp.sh`: comp.sh ADDR.. : compiles the drafts of a lane folder. NEW 31 Dec: reads the `Compiler` value of the catalog; without it a row with another compiler version gets the wrong object.
- `lane/envr.sh`: envr.sh : the shell of a lane folder.
- `lane/kchecks.sh`: kchecks.sh KIT LST: early checks on kt/obj/KIT: clash.py, callkit.py, vtgate2 before/after + slot0.py, used differing copies. Needs ktree.sh + ktrial.py first.
- `lane/ktree.sh`: ktree.sh KIT: $L/v12/one11/kt/KIT/{head,new}: rebuild/{src,include} + catalog of origin/FullDecomp-C; new = with k/KIT.patch (src and include) -- plain folders, no git worktree
- `lane/ktrial.py`: ktrial.py KIT LST [only=n|h]: compiles every row of LST from kt/head_* (h) and kt/KIT (n) with the catalog's flags (n: `=flags` lines of k/KIT.spec.tsv win) -> kt/obj/KIT/ROW.{h,n}.obj; prints failures and own-function result is own.py's jo
- `lane/pack.sh`: pack.sh: alltests on the drafts, tables, pack, taken, purchk, class tables, pretrial
- `lane/packh.sh`: packh.sh KIT TREE: t/packb.sh for a kit with a new header and thin-row flags: the steps of pm/b3.sh (hdrcommit.sh, flagcommit.sh: local objects, never pushed) and addhdr.py put in, all else unchanged. Only the packing of a new kit folder (m
- `lane/pretrial.sh`: pretrial.sh KIT LST: every check on trial objects before a build, one after the other under trial.lock (plain folders, W is not touched): ktree, new headers, ktrial, kchecks, gone1, kitname, access, selscan, trial6b
- `lane/pt.sh`: pt.sh : steps 6, 6b and pretrial.sh on the lane's drafts.
- `lane/repack.sh`: repack.sh: pack of C_ONE_11 in wt_cb1. Ends REPACKEND
- `lane/trial6b.py`: trial6b.py KIT LST SRCDIR OBJDIR [OLDDIR]: gate step 6b itself (strongdef_check.py) on trial objects, before the build; a symbol a row defined strongly at HEAD and now emits pick-any (or not at all) counts too
