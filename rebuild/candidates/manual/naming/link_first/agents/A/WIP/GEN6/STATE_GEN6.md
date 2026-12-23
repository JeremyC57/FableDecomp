# STATE_GEN6 (generated and SDK names lane, successor of GEN5), started 2026-12-23
Paths: L = lane folder, KEEP = this folder. Tools here are copies of L/*.py.
## GEN_CTR_1 (in work): reconstruction of the lost row list
- The list and its name scheme are in no file. Rebuilt from Fable.exe: 41 concrete libpk list tables (lists.py / tiers.py): constructor, destructor, deleting destructor,
  middle-class destructor (7 bytes, self ??1T@@QAE@XZ) and its deleting destructor, two unwind funclets each.
- Precedent: the CSegment rows of GEN_LIST_1 (libpk/CSegmentFile.h, PKCTRKeyedList.h).
- mkrows.py -> GEN_CTR_1_ROWS.tsv: 290 rows = 41 families of 7 (each concrete table pairs with exactly one middle table, read from the unwind funclets) + 3 rotations; 48 are not open in the tracker (binders).
- Asked main 01:3x: class name for the middle tables without typed comparators (recommend PKCTRKeyedList_<table> / PKCTRUnkeyedList_<table>, generated:link-only); claims in CLAIM_REQUEST.txt.
- Order: thinneed.py, then pilot = CListItem family (012b1b78, 012b1c40, 012b1d50, 012b1d98), then the other families in parts, cut along families. Census cache must be DONE (all five logs) before prep / proofs.
- MAIN 2026-12-23 01:5x, new order: (1) NE3_SAL_MIXER_1 + GEN_SDK_3 together (tell NE4 and main which rows are taken from NE3.txt); (2) open link data: 00cb2820 gSkinIME, 009d9c80 LibraryStateBlockFunctions,
  01229480/0121e260, 01229e20, 0122a460 AutoTinyReverseLoopObjects, 00c4c8b0 g_slaveClass_0139ca38 (check HEAD first); (3) LK2's new open list; (4) GEN_CTR_1 and the rest.
- RULING GEN_CTR_1: PKCTRKeyedList_<table> / PKCTRUnkeyedList_<table>, generated:link-only; typed tables keep PKCTRKeyedList<...>; slot_name_check clean; one address per name; concrete classes keep CVtable_<table>. Claims granted.

## Findings of order items 1 and 2 (01:30 UTC, checked at 7b8a205111)
Item 2
- 01229480 / 01229e20 / 0122a460 are the atexit destructors (`_$E2`) of the statics that 0121e260 (CTCWife::WifeAppearanceDialogueGroupStemNames), 0121f2d0 (CTCFireheartMinigame::BlockNames) and 01221d20 (CAIStateGroup_OpinionReactionRoot::Behaviours) define. Fix: Option S thin rows that include the initializer's source, leaf `_$E2` (precedents 012294a0, 0122a890). Old binding to drop: AutoTinyReverseLoopTarget::Invoke 0099eae0 and three g_AutoTinyReverseLoopObjects_*.
- gSkinIME (013ac708): no row fault; the tool must take 0x00404040 at +4 (symbolColor) as a number from the declared type. For LK2.
- LibraryStateBlockFunctions (01396510, 7 pointers): points at five 4-byte statics 01396530..01396540 = StateBlockFunctionSolid / AlphaAdditive / AlphaMultiply / AlphaBoolean / AlphaText (FableWin.pdb, dynamic initializer names). A test compile (t/a.cpp) shows VC7.1 initialises table and statics statically, table first, statics behind it, as retail. So one row's TU can define all of it (engine/CStateBlockFunction*.h exist, opt-in macros).
- g_slaveClass_0139ca38: a static PKRASlaveObject-like object with vtable 012b93dc (inline ctor 00c62f50 stores it; PassToSlave 00c62e60 is a slot). It is the callback handed to ReadBlocks: rows 00c4c8b0, 00c4cab0 (00c4cab0 in NE3.txt).
Item 1
- The 0139c988 block is g_SalCaps (engine/CodaCaps.h), 012b5ad8 = SAL_DefaultCaps, 0143bb58 = CODA (engine/CCodaContext.h), 0143bc2c = g_pSal, 0143bc00 = CODA_Buffers, 0143bdb0 = g_OpenAL. Rows with other names: 00c448a0 00c4d340 00c43910 00c449c0 00c418c0 00c3e260 00c3f110 00c448d0 00c43390 (block); 00c336a0 00c33600 00c44360 00c33670 00c334d0 00c43390 00c3dde0 00c3cd00 (CODA); 00c57460 (g_OpenAL).

## Kit GEN_OPEN_1 (item 2): edits done in the worktree, patch in GEN_OPEN_1/edits.patch
Rows 01229480 01229e20 0122a460 (thin), 009d9c80 (defines LibraryStateBlockFunctions + five statics), 00c62e60 (PKRASlaveCallback::ReplyToUser, defines g_RASlaveCallback 0139ca38), 012164c0 (its funclet), 00c4c8b0, 00c4cab0. Leaves proven by hand, tests PASS (rt.sh). To do: build after the census; bindings ??_7PKRASlaveCallback@@6B@ 012b93dc; homes of the inline constructors (009d8bd0..009d8c00, 009de7b0, 00c62f50) in NOHOME_BOOK if asked.

## Item 1, plan (01:45 UTC)
SDK library objects extracted to $L/sdk (not kept). Names found by reading ApiGlobal.obj: 00c33470 = _CODA_GetPlatformDefaults@4 (calls _SAL_GetPlatformDefaults 00c3e260), 00c334d0 = _CODA_Create@8 (CCodaContext::Create 00c3dfd0 on CODA), 00c333e0 = _CODA_DebugSetMessages@4, 00c33770 = _CODA_HRTFFull@0, 00c3fd20 = CSalPlatform::Create, 00c3ec30 = CSalPlatform::CreateHw (retail returns bool), 00c4d340 = CSalContext::Create.
Tools: databind.py LO HI (names bound in an address range), namers.py (rows that refer to g_SalCaps / CODA / CODA_Buffers / g_pSal / g_OpenAL without the name).
What blocks the link: every name INSIDE g_SalCaps (0139c988) and, now that 01224ba0 defines CODA at full size, every name inside CODA (0143bb5c, ..70, ..d4, ..fc). Names at offset 0 are aliases the data tool can make.

## Main's answer on the claims (after 01:50 UTC)
- Granted: the five rows from NE3.txt, the 42 free ones, and the funclet rows of the parents I change (47 addresses are in p7_inflight/GEN5.txt). Main tells NE4 and LK2.
- 00c33590 and 00c1c700: main asks B; do not touch until main writes. GEN_OPEN_1 (8 rows) is its own kit and goes first if I must build before.
- Checks for item 1: (1) 01224ba0 must define CODA with the exe's size and the same first values; (2) the names inside CODA (0143bb5c, 0143bb70, 0143bbd4, 0143bbfc) must disappear from the tables and from every landed object that refers to them; list the referring rows from the census cache once it is full.
- PKRASlaveCallback::ReplyToUser is fine; class and slot get descriptive_names lines with the basis given.

## B's six rows (main, about 02:00 UTC): 00c33590 00c1c700 00c3ea60 00c3ea80 00c59960 00c599c0 are mine now (in GEN5.txt), all in the CODA kit
- B's sheet on origin/FullDecomp: naming/link_first/agents/B/state/STRONG/research/sheets/CODA_OUTPUTCONFIG/ (SHEET.md, rows.tsv, tables.tsv); six drafts in agents/B/handover/CODA_OUTPUTCONFIG/, never compiled: compile and compare each.
- 00c33590 = _CODA_GetOutputConfig@8, 00c3ea60 = CSalPlatform::GetOutputConfig, 00c3ea80 = CSalPlatform::GetSpeakerSeparation. One-source names: a descriptive line each.
- Header opt-ins for the CODA kit are written by ed3.py (CSalPlatform.h, CSalMixer.h, CodaPlatformDesc.h, CCodaContext.h).

- Main (about 02:10 UTC): 00460ea7 and 00461009 went to account B (_M_clear of vector<CMusicEntry> / vector<CMusicSetEntry>): not mine any more. B released all six CODA rows: they may be edited.
- 01:42 UTC: CODA kit: every source is written and equals the exe outside its relocations (tools ed3-ed6.py for the headers, rows3a-e.py for the rows, in keep; patch GEN_SDK_3/worktree.patch). B's draft of 00c599c0 had the wrong literal (57.29578f instead of 57.295776f), corrected. New claims wanted: 00c3d310 00c3d3e0 00c3d610 00c3d660 00c40410 00c3ce50. Next: tests (rt.sh over coda_changed.txt), then the kit inputs.
- Main 01:48: the six extra rows are granted; CreateCodaContext is fine; README of the CODA kit says whether a part can land alone; census full about 02:10.
- Main 01:56: 00c42dd0 granted; one CODA kit, reason for not splitting goes into its README; only the pre-check, no full gate; six kits of B land first.

## 02:06 UTC
- GEN_OPEN_1: inputs complete (KIT, HAND, HANDOWN.in, DATA_ADDEND, DESCRIPTIVE.in, TABLE_ADD, SELF_MULTI_OK.in, VT_ACCEPT.in, README.md, edits.patch). Build: `mk6.sh GEN_OPEN_1 <keep>/GEN_OPEN_1` when the census is full.
- GEN_SDK_3 (the CODA kit): inputs complete except README. It waits for the commit main names (leafeq --eh --data-addend, tool_patches/, ruling (a) of main) because funclet row 0x01215020 follows 0x00C3DCD0.
- Main's check 1 is done: 0x01224BA0 defines CODA in .bss with 0xA8 bytes; retail 0x0143BB58 + 0xA8 = 0x0143BC00, the next object; the range lies behind the raw data of .data, so all first values are 0 in both.
- mk6.sh resets rebuild/ of the worktree to HEAD first; the edits stand in the two edits.patch files (checked: together they are the whole diff, 94 files).

## 03:00 UTC
- GEN_OPEN_1 handed over: 9 rows (0x00C62E20 added, claim granted), two new headers (libpk/PKRASlaveCallback.h, PKRASlaveObject.h), pre-check, tests, object checks (chk6.sh, now with the gate's orphan step 3d) and the ship.sh dry run are clean.
- New header files: respell_batch does not build with them. mk6.sh moves them aside, the rows that need them go through handown.py, post6.py stages them.
- Scripts never use git clean: unnew.sh saves the diff and copies to keep/GEN6/unsaved and removes by name.
- GEN_CODA_1 builds from keep/GEN6/GEN_SDK_3 with main's merged tool patch (GP=...); hold it until main's gate run of the tools is through.
- Possible follow-up: 0x00C62E10 / 0x00C62F30 / 0x00C62C70 (NE3's claims): real names of PKRASlaveObject's destructor pair, closes ??1PKRASlaveObject.

## 03:05 UTC
- GEN_OPEN_1 has 21 rows now (19 of the two slave classes and the callback, two name-only neighbours); five claims and the include-row form for 0x00C62F30 / 0x00C62DF0 are granted. Last extension: a further row goes to LEFT.tsv.
- Inputs complete in GEN_OPEN_1/; build with mk6.sh after the CODA build, then pre6.sh, ship.sh dry. comdat_cmp of both ??_G copies goes to logs/gdtor_copies.txt.
- GEN_CTR_1, size measured: the 112 libpk list tables (82 concrete) use 180 slot functions whose landed name is no virtual member name (IsEqual 28, IsLess 25, IsKeyEqual 25, IsKeyLess 25, MorphToArray 10, MorphToTree 10, Find 9, Add 10, TransferAllFrom 6, FindByKey 32).
  A constructor row that emits its table on the shared templates needs them renamed in the same kit (a slot that disagrees is fixed, never recorded). So GEN_CTR_1 is 290 rows plus about 180, and closes no open name: tell main, propose it waits.
- RULING (main, 03:15): GEN_CTR_1 waits until the exe links. The note above (290 rows, 180 slot functions with stand-in names) is the starting point. Order now: GEN_OPEN_1, CODA kit, LK2's list.
- CODA kit: 16 unwind rows added to HAND.tsv (01212460 012133c0 0121343b, six of 00c49650, seven of 00c49820; claims granted). 00c3fd20 needs FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR (a differing ??_GCCodaObjectBase copy).

## 03:52 UTC
- GEN_OPEN_1 handed over: 21 rows, built at af5c8746f3, pre-check 21/21 moves, tests 21/21, leafeq 21/21, no copy gained, ship.sh dry rc 0.
- CODA kit builds: `both.sh GEN_CODA_1 <keep>/GEN_SDK_3 coda --headers` (mk6 then pre6). The merged tools are on FullDecomp, no tool patch any more. 0x00C3FD20 is hand-staged with /EHsc (CATALOG_EDITS.in).
- comdat trap: a unit that defines an empty destructor inlines it into its ??_G copy; `#pragma auto_inline(off)` around the definition keeps the copy equal to the landed one (0x00C62E10).

## 04:25 UTC
- CODA kit, first full build: tests 85/85, leafeq 39/39. Repaired after it: ??0CCodaListener stood twice (0x00C3CE50 strong, inline copy in 0x00C3DCD0), both units now make the listeners as an array (slot = ??_E 0x00C3D9A0); binding of ??_7CSalOutputConfig 0x012B5BA0; residual answers.
- Follow-up kit GEN_TICK_1 (closes the open name ?Tick@CAudioResources@@UAEXXZ): 0x00C1C110 becomes CAudioResources::Tick on libpk/CAudioResources.h (PManager->UpdatePlaybacks 0x00C11F50, PManager->Owner->... 0x00C092D0), 0x01212460 follows, 0x00C092D0 (CPixelShader_00c092d0::Close) becomes a CSoundSystem member. After the CODA kit, 0x00C092D0 needs a claim.

## 04:55 UTC
- CODA kit: build at 1aabe282ae, tests 85/85, leafeq 39/39, 0 clashes, no copy gained; VT_ACCEPT for 0x00C3FD20 written, 56 tracker moves read and recorded; last pre-check runs, then ship.sh dry and hand-over.
- GEN_TICK_1: inputs complete in GEN_TICK_1/ (six rows, two headers); all three functions match. Build after the CODA kit has landed (`both.sh GEN_TICK_1 <keep>/GEN_TICK_1 tick --headers`); 0x00C1C110 is based on the CODA kit's text.
- 05:05: GEN_CODA_1 handed over (85 rows; pre-check 56/56, tests 85/85, leafeq 39/39, ship.sh dry rc 0). Next: GEN_TICK_1 once the CODA kit is on FullDecomp; then LK2's list.
- 2026-12-23 05:1x: main: LINK_STILL_OPEN.tsv is out of date (LK2's full snapshot: three open names, all cured by B_LINKREPAIR_2, f072bd21f4). No edits from it. Order: hold GEN_TICK_1 until GEN_CODA_1
  is on FullDecomp, then build (both.sh GEN_TICK_1 KDIR tick --headers); new work comes from main after LK2's second run.
- Checked at 09b271d122: no line of the old list is an open name any more. Second names left at one address (the alias tool resolves them, so cosmetic): 0095ede0 g_dbgtable and 0122a460 (013bb768);
  00985f40 g_WifeAppearanceLinePrefix (013bab40); 0122a6a0 and 01229270 thunk stand-ins (013ca79c, 013ba89c); 009f83d0 and 00a09f20 CUnprovenGlobal_013ca7b0 (inside GBankFileManager, +14);
  file-private pairs TIME_TO_LEAVE_* (0094b740/01221cc0, 0093dfc0/01221c10, 0096eb40/01223c80) and GFontTextureCache (009a23e0, 009a25d0, 009a3640 / 0122a600).
- GEN_TICK_1: respell_batch build reads an empty HAND.tsv without an exit (read in the source, not run). edits.patch does not apply before CODA, as expected.
- Tool: openscan.py (list line against today's census pairs, claims, kits), syms.py (data symbols of an object).
- 2026-12-23 05:3x: GEN_OPEN_1 repaired after the refusal in gate step 4: the four rows with a local CString take engine/CString.h, two short leaf lines completed, the test of 00c62e60 fitted.
  Built at 3704a31caf; pre-check PASS 21/21, tests 21/21, strict regrade 29/29 (strict6.sh = gate step 4), leafeq 21, 0 clashes, orphans 0.
- patches/GEN6_header_policy.patch: gate step 2b (hdr_gate.py listed: HEADER_POLICY and LEAF_MISMATCH before the regrade, also in a pre-check), handown.py lists rows whose HEAD text has the same warning,
  test_hdr_listed.py (16 tests). Tried on 16 finished kits: only GEN_OPEN_1 and GEN_CODA_1 as first queued are refused; B_REVERB_2 only when judged against a later tree.
- Every later kit: run strict6.sh before the hand-over. The three CODA rows with local models (00c42dd0, 00c52980, 00c271f0): shared headers later, not now.
- 2026-12-23 05:4x: GEN_CODA_1 landed 5f46dd2e79. GEN_TICK_1 rebased (retick.sh), built at c788d20bcb and handed over: pre-check PASS 8/8, tests 6/6, strict regrade 6/6, leafeq 6, header includers 330 with 0 different,
  0 clashes, orphans 0, ship dry rc 0. An empty HAND.tsv works.
