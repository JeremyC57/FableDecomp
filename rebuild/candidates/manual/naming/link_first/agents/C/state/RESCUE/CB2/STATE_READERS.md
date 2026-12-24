# CB2: reader kits (job of 2026-12-24, in front of the resting kits)
Order (main): C_R3PLAIN_1, C_R4NAMES_02, C_R4NAMES_01, C_R3PLAIN_3, then R4 _03 _08 _07. One kit at a time; sha + files to main BEFORE the gate; gate only after main's reading.
Work folder of a kit: r/KIT (in.txt rows, out.txt rows left, patches/ own patches, e/ trial texts, cmt.tsv comments by hand, readme.txt hand text of the README, extra/KIT = DESCRIPTIVE.tsv, CATALOG_EDITS.tsv, README.md).
Run: `bash tools/go.sh KIT RDIR [build]` (RDIR = $S/r2/R3 or $S/r2/R4): rk1 compile, rk2 names, hp header policy, rkfix comments, build, rk3 class tables. It resets wt_cb2 and wt_cb2_g: never while a build runs.
One row: tools/pt.py KIT ROW (reader's text -> e/), edit, tools/try1.sh KIT ROW, tools/mkp.py KIT ROW (-> patches/).
Rows that left: R3_BACK.tsv (row, measured reason).
Then: usedchk.sh, sigchk.sh, local_models, rkreadme.py KIT, hashes.sh KIT, message to main.

## 11:35 state
- C_R3PLAIN_1: 83 rows, third build running (go.sh with build); readme.txt complete but for [checks]. Two predicted moves corrected in extra/C_R3PLAIN_1/EXPECTED_*.tsv.
- C_R4NAMES_02 next (go.sh C_R4NAMES_02 $S/r2/R4 build), 0x0055C560 by the hand route (DATA_ADDEND, handown.py) in 02 or 3; text r/C_R3PLAIN_1/e/0055c560.cpp.
- Header policy rows done: 02 all; 01 all (out.txt); R3PLAIN_3 all (out.txt); 03 all (00b98560 out); 08 all (out.txt); 07 all but 005466b0 (out.txt). Patches in r/KIT/patches, texts in r/KIT/e.
- R3_BACK.tsv: rows that leave, with the header opt-in each needs.
- ~pair rule: 0x00A3F470 out; no other row of my lists gives a home a ~pair name.

## 11:50 UTC
- C_R3PLAIN_1: 4th build running (bkonly.sh; base 193410b582); tools/textcens.sh KIT fill = census of all outside rows that the text census of respell_batch hits (now part of go.sh). Then fill [checks] of readme.txt, rkreadme.py, hashes.sh, sha to main.
- tools/cv.py KIT [-v] rows that gain cast views; tools/ww.py KIT wrong-way renames (needs pairs.tsv = after rk1). bkonly.sh KIT = build again with the b_* files.
- C_R4NAMES_02: texts done (76 rows), readme.txt missing, go.sh not run. C_R4NAMES_03: casts cleaned; 5 rows joined (claims asked). C_R4NAMES_01: 00529c30, 0080d750 rewritten; 004b4c50 0090348f 0095ab30 out. C_R4NAMES_08: 004e0a4e 00b321b0 rewritten, 00b59800 out.

## 13:05 (2026-12-24)
- C_R3PLAIN_1: first pre6 found two stops in step 5: 00471f60 (vector destructor copy, fixed: shared engine/COpinionDeedReactionDef.h, table right now) and 0048608c (selection of __uninitialized_fill_n; row out, R3_BACK.tsv). Kit = 82 rows, needs `go.sh C_R3PLAIN_1 $S/r2/R3 build` and pre6 again. README text is ready (readme.txt), only [checks] is open.
- New checks before every sha/build (rule of main): `pdbdir.py KIT` (direction) and `pdbacc.py KIT` (names in no PDB against PDB names of the same function and class); results r/pdbacc.out. Two access findings for header kits: CPlayerGui::PGuiDef (private in Ego_d), CSmallVector::Copy (protected in both PDBs), in HEADER_LATER.tsv.
- 0055c560 goes to CB3's C_TABFN_4 (main 13:00); its hand route lies in r/hand_0055c560/, text r/C_R3PLAIN_1/e/0055c560.cpp stays.
- C_R4NAMES_07: 60 rows, patches and tests of the six CDraw constructors done, all PASS.
- Order: C_R3PLAIN_1, C_R4NAMES_02, C_R4NAMES_01, C_R3PLAIN_3, _03, _08, _07.
- 13:15: C_R3PLAIN_1 has 84 rows (+ 00456903, 004dd924, claimed; - 0048608c). in.txt/out.txt/DESCRIPTIVE.tsv/readme.txt are ready; after the running pre6: go.sh build, pre6.sh (takes sd objects over from sdcache/), pdbdir/pdbacc/npr/sigchk, README, hashes, sha to main.
- 13:18: later header kit C_INVCAT_1 (inventory category): r/C_INVCAT_1/inc/engine/{CCategory.h,NInventory_CTCInventoryBase.h} = both headers with the new opt-ins; texts e/gen.py -> e/*.cpp, all EQUAL with XF="-IZ:$R/inc" tries.sh: 005bc6f9 005bc70a 005bc729 005bc7a6 005bc7ee 005bc8eb 005bc9c8 005bca46 005bccf1 005bcf51 005bcf61 005bf24a 005bf97d 005d8e20 (15 rows with 005bc754, which becomes a thin include of the unit 005bc9c8: that one defines CCategory::OnKill and CTCInventoryBase::OnKill, retail compiled them together, ecx is known to survive the call). 005bc836 is EQUAL too (iterator `items`), but ED1's CALLS_1 has an edit of it: after that lands. Still to do: old comments of the rows, tests, claims for 005bc6f9 005bc70a 005bc729 005bc754 005bc7a6 005bc8eb 005bcf61 005bf24a 005bf97d.

## 13:28
- C_R3PLAIN_1: 00450bba (CAnimationEntry destructor implicit) and 004fab40 (C2DBoxI::Overlapping from the header) reworked, because strong definitions met pick-any copies of landed units (step 6b). Rebuild with pre6 runs since 13:24 (go.sh, bk_C_R3PLAIN_1.out). sd objects carried to sdcache with tools/sdcarry.py (KIT SRCDIR OLDBASE).
- 009d4ab0 and 00996970 went to CB4's C_R3HDR_1; C_R3PLAIN_3 has 71 rows.
- READMEs of _01, _03, _07, _08 have the table of names in no PDB; fill NOPDB? from pdbacc.py after the compile.

## 14:35
- C_R3PLAIN_1: 0047200d is a thin row on the unit of 00471f60 now (??_GCOpinionDeedReactionDef, new test, PASS), because step 5 stopped at the changed copy without a home. NEEDS A NEW BUILD (go.sh ... build), started when the running pre6 (strongdef) has ended.
- Before each build: `tools/oraedit.py KIT` (then -w after rk1): ORACLE_EDITS for catalog stand-in names, else the tracker says catalog_standin.
- pre6.sh takes objects over from an older base by itself (sdcarry.py). main fetches often, so the base moves.

## 14:55 later kit C_ALLOCCOPY_1 (main): /tmp/claude-0/s/912842151751/scratchpad/research/ALLOC_COPY_PLAIN.tsv, 17 rows with the non-template _M_allocate_and_copy; ten without a claim of A: 0043212b(ED1 CALLS_1 mentions) 0045cd9b 0046656f 0047197a 005f83d7 005f8bd8 007092b0 0071f2e0 00800380 00920f90 + 00a53650; five are A's (004e9c63 004eacbb 004eafe8 004ebedb 004ec10f). Callers go with the homes. Tell main when next, then claims.
## 14:55 claimed: 00910df0 (C_R3PLAIN_3, 72 rows), 005bfa44 (C_INVCAT_1, 16 rows). README of each kit: NONAME lines of the kit's rows (none or list). Before a header kit: check that no other C kit has the same header.

## 15:05 later header kit C_HDRDECL_1 (16 rows, also 0066a670 008abaa0 00a27030 0066f060 00494380; tools/hk.sh KIT remakes patches; readme.txt, more.patch, patches made; lmod OK) (r/C_HDRDECL_1/: gen.py makes inc/engine/*.h, texts e/*.cpp all EQUAL with XF="-IZ:$R/inc"): 006a11b0 007e0700 008b0640 0090292b 00a9d730 00749d60 00749dc0 007fde60 0088fd90 0089b330 0090e590; headers CTCCarrying CTCHeroSpecialMovement CCombatSequenceBase CAIStateGroup_HoverWanderAroundThing C3DAnimationManager CTCCreatureGenerator CTCAISummon CTCHeroAttachableAppearanceModifiers CThingManager CThingCreatureBase (declaration opt-ins). To claim before the build: 007e0700.. (R4/R3 rows). Open: 0066f060 00494380 005eefb7 008abaa0 0066a670 009d3100 008913f0+004b1670

## 15:10 ORDER (main): 1 C_R3PLAIN_1 to landing. 2 C_BASECLASS_1 (17; built, only pre-check again on the new base), then C_TABLES_A (31; cure in ta.patch). 3 C_R3PLAIN_3 (72).
4 C_RES_2 (15) C_SIMPLEPOOL_1 (13) C_CWADFILE_1 (20) C_CLOTHSIM_1 (14) C_SHAPES_1 (23) C_QUADRICS_2 (20) C_IPRIM_3 (27) C_BILLBOARD_1 (8), then C_PRIMHOMES_1 (28); in between, when a build waits, R4NAMES kits and C_INVCAT_1. STOP line in queue.txt may go when I reach them.
Each before its build: patch on the newest FullDecomp-C, overlap.py, local_models.py, usedcopies.py with NONAME (copies called "unused" may be used through ??_E of a class table).
RESUME answers: C_CHUNKEDFILE_2 landed, build C_CLOTHREF_2 when it fits; stale callee names: vtown.py + 4c; no claim taken away; C_SHAPES_1 0x0096C2E0: README shows retail's bytes and ours side by side; my 40-row draft C_LIBPK_1 -> C_LIBPK_3, compare rows with $S/lanes/CB4/in first (CB4 has its own C_LIBPK_1, 17 rows).
15:13 main: 00a87140 and 00bcbea0 left table kit OTHER (oth_all.txt): CB3's C_NONAME_3 names them (??1CPhysicsFacesSegmentLeaf@@MAE@XZ, ??1CEnginePrimitiveManagerSpriteTrails@@UAE@XZ) with their deleting destructors. If a class table needs them, build OTHER after that landing.
C_CWADFILE_1: texts, pairs, README, include proof done (0x00A39B40 is now ??0CWADFile@@QAE@AAVCWADBank@@@Z, as both PDBs have); ready to build: bk.sh C_CWADFILE_1 wad_all.txt wad_ren.txt wad_pairs.tsv wad.patch
C_LIBPK_3 = my draft from B's handover (/tmp/claude-0/s/912842151751/scratchpad/wt_cb2_g/rebuild/candidates/manual/naming/link_first/agents/B/state/HANDOVER_2026-12-23/B_LIBPK_1), rows libpk3_rows.txt.
15:26 queue: tools/chain1.sh -> q.sh runs queue.txt after pre6 of C_R3PLAIN_1 (line GO KIT RDIR = go.sh build)
