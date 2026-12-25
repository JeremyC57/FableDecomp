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

## 15:05 later header kit C_HDRDECL_1 (17 rows, also 0066a670 008abaa0 00a27030 0066f060 00494380 00557840; tools/hk.sh KIT remakes patches; readme.txt, more.patch, patches made; lmod OK) (r/C_HDRDECL_1/: gen.py makes inc/engine/*.h, texts e/*.cpp all EQUAL with XF="-IZ:$R/inc"): 006a11b0 007e0700 008b0640 0090292b 00a9d730 00749d60 00749dc0 007fde60 0088fd90 0089b330 0090e590; headers CTCCarrying CTCHeroSpecialMovement CCombatSequenceBase CAIStateGroup_HoverWanderAroundThing C3DAnimationManager CTCCreatureGenerator CTCAISummon CTCHeroAttachableAppearanceModifiers CThingManager CThingCreatureBase (declaration opt-ins). To claim before the build: 007e0700.. (R4/R3 rows). Open: 0066f060 00494380 005eefb7 008abaa0 0066a670 009d3100 008913f0+004b1670

## 15:10 ORDER (main): 1 C_R3PLAIN_1 to landing. 2 C_BASECLASS_1 (17; built, only pre-check again on the new base), then C_TABLES_A (31; cure in ta.patch). 3 C_R3PLAIN_3 (72).
4 C_RES_2 (15) C_SIMPLEPOOL_1 (13) C_CWADFILE_1 (20) C_CLOTHSIM_1 (14) C_SHAPES_1 (23) C_QUADRICS_2 (20) C_IPRIM_3 (27) C_BILLBOARD_1 (8), then C_PRIMHOMES_1 (28); in between, when a build waits, R4NAMES kits and C_INVCAT_1. STOP line in queue.txt may go when I reach them.
Each before its build: patch on the newest FullDecomp-C, overlap.py, local_models.py, usedcopies.py with NONAME (copies called "unused" may be used through ??_E of a class table).
RESUME answers: C_CHUNKEDFILE_2 landed, build C_CLOTHREF_2 when it fits; stale callee names: vtown.py + 4c; no claim taken away; C_SHAPES_1 0x0096C2E0: README shows retail's bytes and ours side by side; my 40-row draft C_LIBPK_1 -> C_LIBPK_3, compare rows with $S/lanes/CB4/in first (CB4 has its own C_LIBPK_1, 17 rows).
15:13 main: 00a87140 and 00bcbea0 left table kit OTHER (oth_all.txt): CB3's C_NONAME_3 names them (??1CPhysicsFacesSegmentLeaf@@MAE@XZ, ??1CEnginePrimitiveManagerSpriteTrails@@UAE@XZ) with their deleting destructors. If a class table needs them, build OTHER after that landing.
C_CWADFILE_1: texts, pairs, README, include proof done (0x00A39B40 is now ??0CWADFile@@QAE@AAVCWADBank@@@Z, as both PDBs have); ready to build: bk.sh C_CWADFILE_1 wad_all.txt wad_ren.txt wad_pairs.tsv wad.patch
C_LIBPK_3 = my draft from B's handover (/tmp/claude-0/s/912842151751/scratchpad/wt_cb2_g/rebuild/candidates/manual/naming/link_first/agents/B/state/HANDOVER_2026-12-23/B_LIBPK_1), rows libpk3_rows.txt.
15:26 queue: tools/chain1.sh -> q.sh runs queue.txt after pre6 of C_R3PLAIN_1 (line GO KIT RDIR = go.sh build)
15:37 cluster for later kit C_QUESTCARD_1: 008913f0 004b1670 (AddAvailableQuestCardType, PDB name), its callees 004b91f0 (__find_if of a CQuestCard list, landed as CCharString/CStringIs) and 004b99e0 (list<CQuestCard>::insert, landed CRetailList_004b99e0); engine/CQuestManager.h is claimed by A's ED1; class unit for 007eb540 = constructor 007eb490 + thin rows
15:58 C_BASECLASS_1 sha 5a558d4010 accepted, gate runs (gates.out). C_R3PLAIN_1 sha 1728daddb7 sent, waits for main's reading. C_HDRDECL_1: 17 rows + 15 headers claimed, own switch ..._ISNAKED (A's trial has ..._MODIFIER_EDITS); README table done, include proof r/C_HDRDECL_1/incl.out -> fill EQ?.
16:02 C_R3PLAIN_1 accepted by main; gate queued by tools/gq.sh after BASECLASS. 0x00479574 (COpinionDeedReactionDef copy of 0x0047200D): put in a next copy kit, tell main the kit for the claim. C_CLOTHREF_2 in queue.txt (cr2.patch remade on 233730aa91).
16:20 NEW KIT DRAFT r/C_COPYCURE_1 (e/ + inc/ CTCLightningOrb.h + readme.txt): 00479574 004dcedd 004edf0a cured by try1 (all EQUAL, copies like homes); waits for landing of C_R3PLAIN_1 (texts) and for claim 3 rows + header. 004ff150 tried: decl of _M_insert_overflow = 436v434, stays. 00b3c5d0 not tried (9 copies).
16:24 R4NAMES_07: 00651a7e helpers = real STLport of the shared vector (EQUAL, fine); PGuiDef hit explained in readme
16:35 C_COPYCURE_1 claimed (3 rows + CTCLightningOrb.h); 004db4d7 added (claim asked), 4 rows in in.txt; 00b3c5d0 extern template 1387v1363 out. C_TABLES_A: built, pre6 in step 5.
16:55 r/C_HDRDECL_2: 0095ab30 0095aa00 (HoverHornetQueen.h opt-in ..._ONREPLACE) EQUAL; needs claim 0095aa00 + header
17:05 HDRDECL_2: +00b94bf0 +00b98560 (thin on it; CEngineSceneMap.h IMPLICIT_DTOR). 0090348f = A's class table (ctor 009031ba) leave
17:40 HDRDECL_2: +00b59800 (3 headers) +00b23f00 (CEngineWaterRenderer.h): 6 rows, 6 headers, all EQUAL
16:22 00619050 dropped from C_R4NAMES_07 (58 rows now), to CB4 C_SIG_5; patch file to be remade by hk/go before build
16:30 main: 00a7d990 claimed for C_TABLES_A (33 ok); CTCInventoryMap.h mine with 00612980, 005fe830
16:35 HDRDECL_2: + action family 009034f0/00905070, 00903590/009050a0, 00905180/009054a0 (12 rows; 2 more headers, FollowCreature none), EQUAL. need claims 00903590 0095aa00
16:45 FOUND: 1105 landed rows whose name is a stand-in for ??_G (list $L/SDD_NAMES.tsv: row, name, holder, class:table:slot, headers); 892 have class + table slot from RTTI; holders C 190, none 370, A 545; 285 (not A) also have a shared header. Tell main -> kits C_SDD_n (thin row on the constructor unit with the shared class, compgen dtor implicit)
C_TABLES_A: VT_ACCEPT 00a66600 (slots 0,1 wait for B's K_FIXEDALLOC) written in extra + KITS, ask main in the sha message
16:50 main: overlaps settled: mine stay 00a8e040 00bb1760 (_03) 009f9ee0 (R3PLAIN_3) 00aafff0 (_08) 008f5060 008f5220 (_01); 00916610 was already out of _08 (56 rows)
16:50 C_BASECLASS_1 GATES_PASS on 233730aa91, README has it; tell main. C_R3PLAIN_1 gate running
17:00 C_TABLES_A sha f1c273c162 sent (33 rows; VT_ACCEPT 00a66600 asked). wait for main, then: gq.sh C_TABLES_A
17:10 main (6 points): (a) C_HDRDECL_2 all claimed; CEngineSceneMap.h also in C_PRIMHOMES_1, HoverHornetQueen.h also in CB3 C_TABFN_4: second takes header from head; README: name engine/CEngineWaterRenderer.h as taken from ED1 (THIN_1 only mentions it in a comment). (b) SDD: START NOTHING YET, A is asked; each row needs a second source beside the class table; 20 classes in no PDB list need own reading. (c) C_R4NAMES_01 rows 008f5060, 008f5220: take names of CB3's lanes/CB3/in/C_LEFTOVER_2/edit.patch (push_back 004ad520 on vector<CIntelligentPointer<CThing> >, table 01238c6c ??_7?$CIntelligentPointer@VCThing@@@@6B@; 008f5220 also Create@CTCDPhysicalObstruction 007fd4b0, Create@CTCDExplosion 0080c500), compare with landed homes. (d) check 009f9ee0 calls CPixelFormat::Initialise(_D3DFORMAT) of engine/CPixelFormat.h (R3PLAIN_3); 00aafff0 calls virtual ~C3DAnimFileSequenceChunk (_08). (e) 00bc14e0: _03 first, then CB3 C_NONAME_4, CB1 C_SHADERNAMES_1. C_BASECLASS_1 stored for A.
17:10 C_R3PLAIN_3: GO stopped at outclash (6 clashes: 004b02f0 008702d0 008fdc43 00903265)
17:25 C_R3PLAIN_3 now 69 rows (3 out, 008702d0 pick-any), GO queued first again, after C_RES_2
17:40 C_R4NAMES_01: 008f5060/5220 now CB3's text (e/, patches/), EQUAL; readme mention needed
18:00 HDRDECL_2: incl proof 187 rows 0 lines, ktest 12/12; next: queue line GO C_HDRDECL_2 after HDRDECL_1
18:20 main on C_TABLES_A: NO VT_ACCEPT; add the 8 FixedSize rows 00a65e70 00a65ec0 00a65f00 00a66160 00a661d0 00a662a0 00a663d0 00a66450 from CB3's lanes/CB3/in/C_LEFTOVER_2 (edit.patch, HAND.tsv, MODEL.tsv, EXPECTED_MOVES.tsv); header CMemoryAllocatorFixedSize.h claimed (check switches _CLASS, _CHUNKS); 00a65ff0 too if easy (claimed). README: 00994780 slot 6: home 00994c80 calls itself CDataInputStreamReader, as at HEAD. Send new sha (41/42 rows).
   Later kit C_STREAMS_1: 00994c80 009950f0 00995770 009964e0 + engine/CDataInputStream.h claimed; check PDB names + all callers first.
   HDRDECL_3 draft: 005fe830 (FindMarkerPositionsForActiveRegion, EQUAL), 00612980 (copy ctor, emission helper)
18:25 main: no C_STREAMS_1 for me, CB4 takes the four stream readers (C_R3HDR_1)
18:55 C_TABLES_A 2nd build queued first: 40 rows + 2 joined (ta.patch = ta.patch.33 + tx.patch(8 FixedSize rows, thin on 00a66450) + 00a65ff0 on shared header); old inputs *.33. README must be redone: no VT_ACCEPT, 8 rows + 00a65ff0, 00994780 slot 6 note, numbers.
19:00 main: SDD plan is MINE: all 1104 rows of SDD_NAMES.tsv are C's now, claimed. Plan (after new C_TABLES_A sha, not holding up kits):
 1 table for 891 rows: addr, class, table, PDB name (Ego_r/FableWin/both), dtor compgen flag, dtor Fable.exe calls + landed name right?, constructor row that could carry the thin row, shared header, landed objects with a copy of the new name + equal to home?
 2 groups: (a) one-line rename, (b) thin on ctor unit, (c) needs header, (d) callee/copies wrong. Kits <=130 rows from a,b first.
 3 leave out rows of ED1 DEL_1 DEL_3 THIN_3 (CB3) and in open C kits (overlap.py). 4 the 213 without table stay; note other proofs.
 A's conditions: slot 0 of RTTI table for every row; copies read per name before the kit, cured or listed, home first in link_order_first.tsv where one stays; called dtor compared. 00a399e0, 004ae300 come along (names in agents/A/WIP/ED1/ALLRS6/HAND.tsv).
 C_BASECLASS_1 queued at A. To C_COPYCURE_1 or a 2nd cure kit: copies of ??_GCInitBaseClass@@UAEPAXI@Z (0099a490) in 00a0a920 (30 b, claimed) and 00a0b590 differ+used; need engine/CSystemFont.h without declared dtor in sight, or inline switch of CInitBaseClass.h.
19:20 sdd/plan.py -> sdd/PLAN.tsv (892 rows: name, pdb, dtor compgen, calls, table refs, definers, header). next: compile definers, grade copies (pk) -> groups
19:35 00612980 EQUAL: emission helper with `#pragma inline_depth(1)` + inline CopyInto (ctor call at depth 2 stays, members inside ctor still expand). Use this form instead of inline_depth(0) when the implicit ctor must expand something. sdd/comp.py compiles 975 definers into sdd/obj (1 job, log sdd/comp.log).
19:50 main: SDD rows go to CB1 (material sent). My order: C_TABLES_A(new), C_R3PLAIN_3, list. sdd/ is closed.
20:20 C_COPYCURE_1 now 8 rows: + 00a0a8f0 00a0a920(thin) 00a0afe0 00a0b590(thin) and engine/CRenderManagerCore.h (_SCREENPIXELFORMAT). Needs claim of the header + 00a0a8f0 00a0afe0 (tell main). order kept: after landing of C_R3PLAIN_1 (hk.sh again on new HEAD).
20:10 C_RES_2 stop (00a2b690 defines the true name of 00a24430): 16th row, thin; queued after C_TABLES_A.
20:50 C_R3PLAIN_1 gate stop = orphan (006e7820 defines old FindMostRecentMessage): row added (88), requeued second. tools/predef.py = DEF/OLDDEF/BIND check for all queued kits (run before each build). C_RES_2 = 17 rows (+00a24a80 sister signature). After PRE6 of C_R3PLAIN_1: README numbers 87->88, template copy equal to home 004ab8b0, new sha to main FIRST.
21:10 C_LODINFO_1 (after queue; header engine/C3DMeshLODInfo.h claimed by main): 00a24a80, 00a256f0 on shared headers. engine/C3DMeshLODInfo.h already has all virtuals + inline ctor (PDB signature, friend C3DMeshInfo) under FABLE_RETAIL_CMESHDATABANK_STATS_LOADING_PASS33; C3DMeshInfo.h LOADSTATS/DETAILLEVEL/BOUNDINGBOX, model text = 00a25530 / 00a25470. Goal: copy of ??0C3DMeshLODInfo equal to home (64 bytes).
C_HDRDECL_3: 005fe830, 00612980 both EQUAL; readme missing.
21:30 C_LODINFO_1 texts DONE, 8 rows EQUAL (00a24430 thin, 00a2b690 thin, 00a24520 00a24a80 00a256f0 00a25bd0 00a26730 00a91640) + CMeshDataBank.h friend opt-in; globals 0139723c/40/44/48 = PhysicsMesh/Mesh/AnimationLoadingPriority (long), NextMeshID@CMeshDataBank; 013d2d6c = DataMemoryPool@N3DMeshAllocators; needs MAY 00a24430 (strong->pick-any) + claims; remake after C_RES_2 and C_CLOTHREF_2 landed. ktest + readme to do.
C_RES_2 README corrected: kept ctor copy = same 51 bytes as home (64 = with padding).
21:55 C_HDRDECL_3: 7 rows EQUAL (005fe830 00612980 + bank unit 009cd3c0 009cd850 009cbee0 009cc6c0 009d3100), headers CTCInventoryMap.h CBankFileEntryUpdateData.h; needs claims 009cbee0 009cc6c0 009cd3c0 009cd850 + header + MAY 009cc6c0. readme.txt written.
C_LODINFO_1: claims given; MAY 00a24430 asked by main; gate only after A's answer.
22:20 A refuses pick-any for 00a24430 / 009cc6c0 (own-class functions of the class's own object = ordinary functions): C_LODINFO_1 = unit file 00a24430 (ctor + 00a24a80 + 00a256f0, strong) + thin rows, header C3DMeshLODInfo.h CTOR_DECL again (re-claim!); C_HDRDECL_3 = unit file 009cbee0 (ClearInfo, dtor, DeleteEntry, CloseEntries) + thin. All EQUAL. No HOME_CHANGE.
C_HDRDECL_4 draft: 005299a0 + 0052ac10 (CThingBuilding ctor/overrides), 005eefb7 + 005f05e5 (CTCInventoryAbilities), 007eb540.
17:30 main read C_TABLES_A 0952e6e8c8: only change wanted = 00a66600 thin on 00a65ff0 (done in ta.patch, README changed, queued first after C_R3PLAIN_1). After PRE6 OK: usedchk, hashes, sha + changed files to main; after "accepted": gate at once.
C_HDRDECL_4: r/C_HDRDECL_4 gen.py(CThingBuilding.h, 0052ac10) gen_disp.py(0082d1d0) gen_ab.py(005eefb7 + CTCInventoryAbilities.h) gen_open.py(005f05e5): all EQUAL; 005299a0 thin on 0052ac10 to do; 007eb540 later (007eb490, both C's).
17:30 C_HDRDECL_4 complete as draft (7 rows: 005299a0 0052ac10 0082d1d0 005eefb7 005f05e5 007eb490 007eb540; hk OK, ktest 7/7, tables OK), readme.txt left SEES_? SELECTION? OPEN? CHECKS?. Header claim for CCreatureAction_PlayerInteractionViewQuests.h asked. C_HDRDECL_3: 00612980 is thin on 00618860 now (no helper).
17:45 C_ALLOCCOPY_1 draft (r/C_ALLOCCOPY_1, var.py ROW = tries switch variants, VO="variant" picks): EQUAL so far 0045cd9b 0045d125 005f83d7 005f8bd8 0071f2e0 00800380 00920f90; open 0046656f (class abstract: header needs Transfer/GetSizeofClass overrides), 0047197a (copy ctor of CAnimationEntry stays a call), 007092b0, 00a53650 (vector<C3DAnimationSequenceData::C3DVectorWord>). Each has ONE caller (operator=/reserve) that joins: 0045cc79 0045cfde 00466281 00471865 005f9074 005f9f5a 00709660 00721150 00800ca0 00920ff0 00a54cb0 (all FREE) + their callers. Patches of all queued kits apply on 04d0d5d33c.
17:55 C_R3PLAIN_1 build at 81b3a67e96: PRE6 STOP 17:42, tracker: 2 moves missing (004568bc 00456903). Cause: residual_ok keeps a table line silently when an outside row with the same text `Class::member` has no census. Cure: tools/premiss.py (now in bk.sh before mktab) fills these rows; the two delete lines + RESIDUAL_OK were made with the tool's own residual_ok; pre6 alone waits behind C_TABLES_A (tools/prewait.sh, output bk_C_R3PLAIN_1.pre2.out).
C_HDRDECL_4: asserts of ...ViewQuests.h now FABLE_STATIC_ASSERT_AT(30/31), iproof 0. Header proofs of C_HDRDECL_3 (96 rows), _4 (1085), C_LODINFO_1 (703): 0 differing.
C_ALLOCCOPY_1: 9 of 11 rows EQUAL, operator= EQUAL: 0045cc79 0045cfde 005f9074 00a54cb0 (varop.py)
18:05 C_ALLOCCOPY_1: 20 rows drafted EQUAL (10 pairs _M_allocate_and_copy + operator=/reserve), header NSpeechGainManager.h (..._COPY_CTOR), CATALOG_EDITS (d2inlS20 for 0047197a 00471865), lmod OK. Left out: 007092b0/00709660 (CModifierEntry private in CTCHeroAttachableAppearanceModifiers.h, with 00708830 00708ca0 00709030 00709090 00709510 007093c0 00706d10 a kit of its own). Open: ktest, homes of callees with old names (005f9f37, 00471a4f ...), rk names, comments (Leaf lines), claims (ask main).
18:15 C_LIBPK_3 inputs ready: lp_all.txt (40) lp_ren.txt lp_pairs.tsv lp.patch (applies on 5541af3fae), extra/C_LIBPK_3 (README from B with [name] changed, CATALOG_EDITS, DESCRIPTIVE, LABELS, VT_GONE). To do before the build: lmod, vtgate2, predef, claims (C holds 33 + 00c17400; 6 unwind rows + libpk headers to ask), README rewrite. B's draft had EXPECTED_MOVES/OPTION_S by fix.py.
18:30 C_ALLOCCOPY_1: +3 callers EQUAL (0045cc04 with CAppearanceModifierGraphics.h ..._IMPLICIT_ASSIGN; 0071cd90; 00465eb3) = 23 rows, ktest 20/20 PASS (without the 3). Still needed: 00471832 = ??4CAnimationSet@@QAEAAV0@ABV0@@Z (caller 004717c7 binds it, 004ebbf2 ?Copy@SubMember) with shared CAnimationSet.h _ANIMS (compiler-generated: emission) - in ED1's list, ask main. Claims to ask: all rows of in.txt + NSpeechGainManager.h, CAppearanceModifierGraphics.h.
18:40 C_ALLOCCOPY_1: + 00471832 (S20, emission helper, EQUAL, ??4CAnimationSet in both PDBs) = 24 rows. ED1 has claims on 00471832 and 004ebbf2 (caller, ?Copy@SubMember -> stays).
18:50 C_LIBPK_3 predef: 00c2ee80 (CBankData::Transfer) calls 00c2f7d0 00c2fa20 00c2fc70 as CPKSubRecordA/B/C::Transfer -> stays open with 00c17820 (= SerialiseBankMetaData, caller 00c17260) and 00c17940; part of the sound lane (NE3_BANK_CLASS_1). Name it in the README. 3 unwind rows 01213ceb 01213d3b 01213d8b follow their parents.
18:15h real time: C_TABLES_A sha 3225b19a0d SENT to main (only 00a66600 + README changed); on accept: gate via gq.sh at once. C_R3PLAIN_1 pre6 alone running at 741a1eb7e9.
18:20r C_LIBPK_3 README adapted (placeholder BASEHASH; numbers: moves/tests/22 selpick lines to re-check after build). Follow-up kit idea C_LIBPK_4: homes 00c3b7a0 00c3b840 00c3b850 00c3b960 00c3b970 + callers 00c2ef90 00c2efc0 00c30550 00c30640, 00c2ee80 00c17820 00c17940 (all FREE).
C_TABLES_A ACCEPTED (3225b19a0d). C_ALLOCCOPY_1 all rows claimed (README names 00471832 and 0045cc79 as taken from ED1; 00800380/00800ca0 mine, CB4 told). C_LIBPK_3 six unwind rows claimed; libpk headers shared with CB4's C_LIBPK_1: agree order (first builder adds PKCWideString.h + CSoundEmitter.h, both READMEs say which).
18:14r C_ALLOCCOPY_1 readme.txt written, 24 rows EQUAL, ktest all PASS, lmod OK; left OPEN? CHECKS? iproof of the 2 headers.
Idea C_LIBPK_4 (after C_LIBPK_3): libpk's PKSerialiseCParser: homes 00c31b60 00c31b70 (ForwardWithConstant@CMainGameComponent), 00c31b90, 00c31990, 00c3b7a0 00c3b840 00c3b850 00c3b960 00c3b970, 00c2ee80 00c17820 00c17940, callers 00c2ef90 00c2efc0; each callee has 2-4 names. Propose to main.
C_LIBPK_4 facts: 00c31b60 = long (loopStart/loopEnd/loopCount/frequencyDivisor), 00c31b70 = unsigned short, 00c31b80 = float (minDist maxDist), 00c31b50 unsigned long, all 'Transfer(p, n)' 00c31b30; 00c31970 = PKSerialiseCParser(reader), 00c31990 = PKSerialiseCParser(writer) (one caller each 00c17940 / 00c17820).
18:21r C_TABLES_A gate running at 27056059e3 (gates.out). C_R3PLAIN_1 pre6 in step 5 at 741a1eb7e9; README in extra/ has the 11 census rows + 2 deleted lines. Next: PRE6 OK -> facts/usedchk, README -> KITS, hashes.sh, sha to main (rows added since 1728daddb7: 006e7820).
18:22r handed back to main (harness asked for the report); on resume: read this file from the end, gates.out, bk_*.out
main (resume): C_LIBPK_4 yes, after C_LIBPK_3 at END of queue; send exact row list when drafted -> main writes claims. 00c2ee80 cured there.
C_ALLOCCOPY_1 iproof 2434 rows 0 differing (in readme).
18:33 C_TABLES_A GATES_PASS at 27056059e3; README has it; told main.
C_LIBPK_4: ktest 27 PASS, lmod OK, DESCRIPTIVE.tsv written, readme.txt drafted; iproof running (r/C_LIBPK_4/iproof.log); base must be HEAD after C_LIBPK_3 (hk.sh again).
00453e80 004e088a left C_R4NAMES_08 for CB3 (C_BLOCKDEF_1, C_DEL1_1); 007b4d60 is in C_R3PLAIN_3 and CB3 C_DEL1_1 (same new name): mine if built first.
C_LIBPK_4: all 27 + 16 unwind + 3 headers claimed by C; look in B's handover for a draft first
main ACCEPTED C_R3PLAIN_1 sha bb795e9cea: on PRE6 OK + README in KITS start gate at once (gq.sh C_R3PLAIN_1). If 6b/7b finds something write main first.
C_LIBPK_4 trials stopped 18:45 under the load rule (20 of 27 EQUAL with the new parser header; rerun run.sh for the last 7 after C_R3PLAIN_1 pre-check, nice 19); iproof 73 rows 0 differing
C_LIBPK_4 et/: 10 tests renamed (need ktest).
18:43 C_R3PLAIN_1 PRE6 OK, gate started
