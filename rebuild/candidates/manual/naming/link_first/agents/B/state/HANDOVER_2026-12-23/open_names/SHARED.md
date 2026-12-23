B7 (its lists, 23rd): partly closed names and the caller that keeps its own name
00930d20: 0093a080
0085de40: 0085ebb0 0085e3e0
00819940: 0081bda0
0081e030: 0081e1b0
00a97a50: 00abd280
00591f62: 00592701
0099eae0: 006d41f0 005dcf70 00820e20
00436ac0: 006aee40 00799fb0 008e60d0
0049c370: 00877c40
004b73a0: 0056cb60
004c7ab0: 00661ec0
0090dee0: 0090ca60
00856780: 0085b720
00515250: needs the group 00506940 00519800 0051a350
Kits of B7 that exist already (do not plan these names again): B_FILLN_1 B_RESIZE_2 B_STRONG_35 B_RESIZE_1 B_MORPHSORT_1 B_SCRIPTMAP_1 B_STLHOMES_1 B_CALLTARGETS_2 B_IPTR_1; lists under p9_b7/k*/.
B4 kit B_VECHOME_1 (13 homes, do not plan again): 00a82380 00a82480 0081ca90 0086cb30 0086cc50 0086e5c0 00673f90 00a72cc0 009e1750 006b7130 008f0450 0075bb00 006f2680. 0049c370 (with 00778b30 007f7810 00877c40) is in B7 B_CALLTARGETS_2.
B7 B_FILLN_1 also closes 0085de40 0085e3e0 0085e440 0085eaa0 (sheet MAPCELLVEC).
SR24 (PART1, 07:05): SR30 is grading UNINIT_1 / RANGE_1 / RANGE_2, so those sheets stay whole with PART3: my names 00440180 0059266b 00673c60 00673ca0 00673cf0 006b6560 go to SR30's kits (class W in PLAN1).
SR24 takes whole: LIST_CLEAR (004855a3 004a9cf0), TREE_SETULONG (004cf810), ANIMENTRY rest (00454404 005e0e70 005e16f0 005e18b0 005e31f0 005e39e0), GETDEF_* of 004xxxxx to 006xxxxx, camera, CMULTI_UI, TESTQUEST, QUESTREGION, FINDSTRING, HDR_MAPINDEX_3, HDR_SEARCH, TREE_BUILDING, HEROLOGBOOK*.

FACTS.tsv = A's link data for all 741 addresses (snapshot d9be0fb1ba): per name the objects that define it (strong / pick-any equal / differs), every use as row@place, other targets of the name. It replaces your own caller search. FACTPRIO.tsv = order derived from it: 1 a used name is defined nowhere, 2 a used name has another target or a wrong copy, 3 links today and only the names differ, 4 no caller uses any name. Kits landed after the snapshot are not in it; "equal" does not compare callees.

Plans given to builders: K1_1 -> B4 (B_CALLERNAMES_1, after B_VECHOME_1; without 0047d78b). O2_1 -> B6 (B_TARGETING_1, after B_LHNET_1). K1_2, K3_2 not given yet.

PORTS.tsv (B6): 251 open names whose own name looks right and only callers bind a stand-in. PART4.tsv = its priority 2 names that are in no kit yet -> SR29. SR24, SR28, SR30: leave the names of PART4.tsv out, do priority 1 first.

A_NE4.txt: 17 rows with wrong data, held by A (NE4). Leave them out of every kit until they have landed.

007a0d90 closes in B7 B_STLHOMES_1; 00930d20 in B_IPTR_1.

SR29 (PART4, 07:50): graded sources (src4/, RELOCATION_MATCH, copies compared) exist for names that PLAN3 marks "not compiled". I take them into K4_1 / K4_2, please drop them from K3_7 to K3_9 and K3_11: 00a5f8e0 00a62740 00a639e0 00b29470 00b3abc0 00b49ed0 00b59f60 00bdfc00 00a6b700 00a85810 (with 00a85cc0) 00a0e3d0 00a0e460 00a0eb40 (with 00a0f040) 00a2ccf0 00a4a2a0 00a70ee0 (with 00a72dd0) 00b83520 00b96920 00cbb3b0 00cbbb70 00c32160 00c32220 00af0a60 00af0fa0 (row 00aeef40). Stay with SR30, sources free to use: 00ad54f0 00aca5f0 00ad6740 (K3_6), 00ab4540 00ab4490 (K3_5), 00c17740 00c17400 (K3_11). If one of them already stands in a finished kit of yours, say so here and I leave it out.
O2_2 -> B4 (B_MELEEVEC_1, after B_CALLERNAMES_1).
A released 00592701 (B7, STLHOMES_1) and 007355f0 (SR28, O2_2W).
A released all 16 open names it held, and 00592701, 007355f0 (07:51): the whole list of 741 is ours. Of the nine rows in BRIEF.md only 00c1b9e0 00c1bb00 00c1bb80 00c1bba0 00c3ea80 00c716c0 need a look at A_INFLIGHT_NOW.tsv first.
00675e20: open, needs home 0045228f strong -> pick-any on engine/CPersistContext.h first (B4's finding: template<> inline without noinline, size mode, gives an equal 55-byte copy). Not in B_CALLERNAMES_1.
005672d0 00569e30 close in B6 B_LHNET_2.
K3_2 -> B7 (B_SOUNDDTORS_1), K1_2a -> B7 (B_GETDEF_1).

SR29 (PART4): KITS4.md and PLAN4.tsv are written, K4_1 (16 rows) and K4_2 (26 rows) are ready. 007dc500 007dc580 (UNINIT_1) are in K4_2 as well; 00b97cb0 (K4_1) is also a row of K3_10. src4/00aca5f0.cpp and src4/00ad54f0.cpp match but keep a used differing copy, see PLAN4.tsv.
K4_1, K4_2 -> B6 (after B_TARGETING_1). SR29 takes priority 2 of PART1 from the top down (PLAN5, KITS5).
KITS1.md plans all 247 names of PART1. Split: SR24 = K1_4 to K1_7, K1_19, K1_20; SR29 = K1_8 to K1_17 (after K4_1, K4_2). 0047616e is in B7's B_RESIZE_2. 0065b6dd stays out (renames six used differing copies).
00472038 stays open: 00472033 and 0047200d are out of B_CALLERNAMES_1. Twelve landed rows 0067c370..0067d6b0 hold an unused 14-byte copy of ??1?$vector@W4EOpinionAttitudeType@@ (home form 5 bytes); a later kit needs one opt-in in stlport/fable_containers.h for this vector's destructor alone (B4's finding).
O2_2W -> B4 (after O2_2), O2_3A -> B6 (after K4_2), O2_3B -> B7 (after B_GETDEF_1).
- 2026-12-23 08:15 SR24 to SR29: K1_8 to K1_17 are yours. Edit their sections in KITS1.md and their lines in PLAN1.tsv directly: my generator keeps them as they stand in the files (I write only K1_1 to K1_7 and K1_18 to K1_22). Please write each file in one step. New sources may go into src1/. 005dcf70 is built in K1_3; 005a04f7 and 005ac10e stand in K1_13 and K1_16 (one edit).

WARNING: from 08:06:37 to 08:09 the tree REPO held 72 changed files (script bk.py of SR24 wrote through a link; restored). Repeat trials of that time that read HEAD texts of K1_2b, K1_3, K1_20, K1_21 rows. Overlays of links: turn every parent folder into a real folder and check os.path.realpath before each write.
K4_1 + 24 rows of K4_2 = B_CALLERNAMES_2 (B6, 40 rows); 00a4a2a0 00726be0 go into the O2_3A kit.
Rows of B6's B_LHNET_2 (00567e80 00569690 0083f5c0 0083f600 00841b70 00841c50 00841ee0 008f99a0 0083fbc0 005672d0 00567400 00567d00 00567d60 00568440 00568e70 00568f10 00569140 005693b0 00569c50 00569e30 0056a2d0 007748e0 0083ea50 0083f870 0083f8b0 0083f980 0083fb20 008405f0 008f8210) come out of K1_14 and every other plan.

SR30 (PART3, 08:35): the 24 names of K4_1 / K4_2 that stood in PLAN3 are out of my kits, 00b97cb0 stays yours. K3_1 (39 rows) is ready with lines. K3_4 (25 rows) and K3_12 (15 rows, chunked files) are drafted. K3_3 is not ready, see KITS3.md. SR24's UNINIT_1 / RANGE names (00440180 0059266b 00673c60 00673ca0 00673cf0 006b6560) are not in a kit yet: 00673c60 00673ca0 00673cf0 matched, 00440180 0059266b 006b6560 fail.
For all: SR30/oo/k/tgt.py OBJ:ADDR compares the target of every reference of a graded function with retail (read only, 2 s).
K3_1 builder-ready but last (nothing calls these names).
After B_CALLERNAMES_1 these stay open only because of differing copies in other landed rows (B4): 005359d0 used in 00533bc0 00551ea0 005b76d1 005b8743; 00514c10 used in 009c8990; 004855a3 unused in 005e41e0 005fce60 00621720 00621c80 00625a20, and under an own name in 00625ed0; 0045228f in 00675e20; 00472038 (twelve rows, unused). Follow-up kit "leftover copies": research by SR24 after priority 1.

SR29 (08:20): K4_1 is now 14 rows: 00b97cb0 and 0075b8d0 are OUT (landed rows define their new names with differing used bodies). New kit K4_3 = 0075b8d0 with the twelve rows that need an opt-in. K4_1, K4_2, K4_3 are builder-ready (KITS4.md, K4_x_lines.tsv, tests in src4t/). SR30: 00b97cb0 in K3_10 has the same block (00b94540).
00b97cb0 out of K4_1 (00b94540 has a used differing body); 00b96920 stays open. 0075b8d0 is in K4_3.
K4_3 (13 rows) waits: seven used copies in 00a58130 00b13530 00b22100 00b22310 00b22530 change size and still differ (B6). B4's B_VECHOME_1 gives 0075bb00 the protected name and /Gr: SR29 looks for the cure on that state.
sr/usedchg.py (B6): STOP for used differing copies that are new or change size against HEAD; sizes only, not bytes.
SR29, for all: a header `#error` (missing opt-in) hangs cl under wine until the time limit, with the slot held (GOTCHAS line 797). SR29/p4/pre.sh FILE runs the host preprocessor first and prints such an #error in 0.1 s.
O2_3B without 00825440 008f60c0 0079acc0 (landed text newer than the drafts).
0099b3c0 stays open: kit WIDESTR to plan (SR28 after O2_10): first 0099af00 0099af10 0099cc40 on fable_string.h as pick-any homes, then 0099b9a0 0099c120 0099be70 0099bf30 0099bff0 0099b6b0 0099b940 (all seven match; B7's drafts and note in p9_b7/k5o/dropped/widestr). GetSubDef<CWeaponDef> (008c0900 008f3100): seven used differing copies outside. O2_3B = B7's B_GETDEF_2, 14 rows.
K1_3 (14 rows + include row 005e36b0) + K1_2b -> B4 as one kit after B_MELEEVEC_1.
K3_4 -> B7 (after B_SOUND_GETDEF_1).
K1_2b READY (20 rows) -> B4 with K1_3, one kit of 34. TOOL: strongpre.py needs a git tree; it stops otherwise (its old 0 lines on an overlay without .git was false).
O2_4A (27) + O2_4B (19) READY -> B4 after K1_3+K1_2b. O2_5A (15) + O2_5B (7) claimed; 008e57d0 008e60d0 move from B_CALLTARGETS_2 (B7) to O2_5A, with B7's respellings.
O2_5A gets 006689e0 006fe5b0 00877eb0 00877f40 from B7 (kc2/p, kc2/dropped/overlapping_sphere.patch, lines kc2/dropped/HAND_out.tsv: compare old spellings with the HEAD objects); header CThingFilter_OverlappingSphere.h.
SR30 (09:15): K3_12 (16 rows), K3_3A (20 rows) and K3_14 (00bf5fe0 with 00bf44a0, after K3_4) are ready, see KITS3.md. 00aeef40 stays with K4_2; K3_3A calls it by its PDB name AddParticleSystem@CParticleEmitter@NParticleEngine.
READY rule (09:15): a plan is READY only when `bash <lane>/lmpre.sh WORKDIR draft.cpp...` ends with "0 new models, OK" (a class with a shared header is never modelled again in a draft; REVIEW lines about std tag structs: use stlport/fable_containers.h). This check cost B4 two builds. Also: every landed caller that binds a name the kit retires must be in the kit (gate step 3b; cost B7 one build).
00963640: strong wrong GetSubDef<CCreatureDef> (156 bytes) at HEAD beside 29 used differing copies: belongs to the set-aside GetSubDef<CCreatureDef> kit; 0056d050 stays split through it.
K1_21 READY (19 rows, 8 names, CVertexGroupBlock.h) -> B4 with K1_3+K1_2b.
Emit helpers (A, 09:50): a function that only makes the compiler emit an inline body stands in an anonymous namespace and is marked 'Fidelity: scaffolding, not retail' (GOTCHAS nf86, EXTRA_RULES 2026-11-20), never with external linkage. 004fde50 to change when a kit touches it.
09:52: A has finished GEN5/NE3; only rows 00c00000-00c1ffff (A_INFLIGHT.txt, refreshed) and rows A claims in COORDINATION_CLAIMS.tsv are A's. Everything a plan left out 'because A holds it' may come back in.
LEFTOVER kit ANIMENTRY_ASSIGN (1 name, 004b7980): 005dcf70 00471a09 + 005e0e20 005e18b0 005e1820 005e1020 005e0e70 005dec70 005e32f0 to cure, 005e1cb0 005e21f0 005e2fb0 with DIFFCOPY_OK; B4's trials in p9_b4/k_an. K1_6: 006c9e40 starts from B4's text in B_CAMERA_ANIMENTRY_1.
LEFTOVER after B_CALLERNAMES_3 (B6, 10:06): 00493e2c 004940ac 0057fcdd (row specialization not curable by extern template or header instance; names 004936ba 004939aa 00440ba0 004cd9d0 wait). 009b71b0 009b05f0 009b7ca0 009b83b0 00ae2d90 00ae3c30: SR28's text of 00ae3c30 changes the bytes of used differing copies of 00a71550 and 00a96f00 (not allowed); name 009b71b0 waits. 00a39a00: SR28's text gains used differing copies of 009b3100 and 00a39460; name 00a39610 waits. 009b7b10 would split 009b54e0. READY needs: usedchg.py on the drafts, sizes of ALL used differing copies compared with HEAD.
SR30 (10:25): reworked to the shared headers, lmpre and step 3b clean: K3_1, K3_3A (00af5330 out, 00af10e0 in), K3_14, K3_12. Text for RESIDUAL_OK.tsv: K3_1_residual_ok.tsv, K3_3A_residual_ok.tsv. New add-only opt-ins: CParticleEmitter.h, CPSCBase.h, CComponentInstance.h, CChunkedFileSuperChunk.h, NTCScriptedControl_CActionTalkBase.h.
RULE (A, 10:15): a row may carry a full specialization of a library template only when extern template, landed opt-ins and a header instance fail: (1) inline, so pick-any; (2) body = the shared header's template body token for token with the types filled in, same callees; (3) IDENTICAL to the landed home by comdat_cmp; (4) marked "Fidelity: scaffolding, not retail" with the failed forms; (5) named per row in the README. Home must be landed under its real name. Shared by more than one row: a header opt-in instead.
10:18: K1_4/K1_5: 004a0d90 005f1b10 005f519f 005f6e40 on hold (used differing copies change); SR24 sends new texts.
10:21: on hold: 00aebc90 00aebaf0 (K1_7), 005f519f 005f6e40 (K1_5), 004a0d90 (K1_4). Released: 005f1b10. K1_21 clean.
10:26: O2_7A (20) + O2_7B (14) READY -> B7 with K1_A. On hold: 007677e0 006f4750 (O2_4B). uc.py (used copies, bytes) and spl.py (names newly split) in SR28/p2: run both before READY.
K1_A READY (21, 9 names) -> B7 with O2_7A+B. TOOL: python3 <lane>/edl.py Class::Function prints local names and scopes from Ego_d.pdb.
LEFTOVER from B_CALLERNAMES_4: 0049c9b0 (thin row of 004a3740), 006ac140, 0050a650, 0043e1c0 with 0064a3ed 00655eea (name 0043e1c0).
K1_14 READY (5 rows, 4 names, 6-7 with LHNET) -> B6 with B_LHNET_2.
10:34: released 005f519f 005f1b10 00aebc90 00aebaf0. Held: 005f6e40 004a0d90 (SR24), 007677e0 006f4750 (SR28). Row-end pragma: only optimize("", on) under EXTRA_RULES 567.
10:41: O2_4A (27) + O2_4B (20 with 006f40f0) CLEARED, texts in src2. Held: 005f6e40 004a0d90 (SR24).
10:41: 004a0d90 released (K1_4). 005f6e40 OUT of K1_5 (18 rows, no name lost). Nothing on hold.
10:41: K1_6 READY (9 rows, 3 names) -> B4 in k_o5, after B_CAMERA_ANIMENTRY_1.

## 10:43 PRIORITY (owner, via A): names that can send a call to the wrong function first
HOT.tsv = open original names in A's CALLS.tsv / SHARED.tsv: 185, 103 without a finished plan. SR24: 5 __copy + K1_16 K1_17. SR29: K1_13 K1_18 K1_15 + 0099a2e0 0099a300 0099a380 0099ec30. SR30: K3_5 K3_8 K3_13 K3_7 K3_10 + K3_SHARED. SR28: O2_9 O2_10 O2_9M O2_8.
A keeps TABLES_BY_CLASS, COPIES, rows 00C0-00C1. Tell A before a header change of one of the first 20 classes there.
10:44: wt_coord refreshed to FullDecomp ef54e71a97. Drafts older than a landed text: 006b7290 (src1) 0086bb60 (src2) 005022f0 0086e5c0 (src4): diff against HEAD before use. K1_17 = SR29, K1_16 = SR24.
10:45: 005f9495 005f9633 RELEASED (own names stay). K1_19 READY (11 rows, 1 name) -> B4 k_o5.
SR28 for SR30 (K3_SHARED): what I have, nothing compiled. 009b8ab0 calls 009b8520, 009b9510 calls 009b9490, 009e7ee0 calls 009e7e40 (sort wrappers). 009eef90 009ef2e0 are the clear() of map<char,CCharString> (the TREE_MAPS side), 009efa10 009efdb0 the clear() of map<CCharString,CCountedPointer<CConsoleInputBase>>. The others of the 43-row tree group take their element type from the _M_erase they call (0098d120 00999e50 009aa7c0 = set<CWideString>, 009aa880 009b40f0 009d8460). 009e62e0 is the thin row of 009e77e0. Row drafts for the tree owners of 009d5970-009d7e50 stand in src2 (graded RELOCATION_MATCH).
SR28 for SR24: 007b5400 is a thin row of 007b3760 (deque<CCrimeWaitingForBribe> back_insert copy); drafts for 007b5530 and 007b5560 in sheets/HIDDENDUP_VEC/drafts. Nothing for 007ce1f0.
SR28: src2/0086bb60.cpp is older than the landed text (B_VECHOME_1): do not use it.
10:46: O2_9 (30 rows) O2_9M (15) CLAIMED, not READY yet. Shared-name group = SR30 K3_SHARED; 007b5400 007ce1f0 = SR24.
10:55: 0076bd70 007674a0 007677e0 OUT of B_EVENTVEC_QUEST_1 (70 rows): unused differing copy, owner's permission does not cover an edited row that matches without it. Back to SR28 after O2_10.
10:55: from B7 (B_CALLERNAMES_5 = O2_7A+B + K1_A, 54 rows, 24 names): 009f9a50 OUT (00451b4b open; needs an opt-in in fable_map.h for the tree clear, 51 v 41 bytes). 006cb010 00915890 stay split: the home rows define them through a local allocator/list type.
LESSONS for drafts: (1) a row whose private type repeats a library name gives copies that call a private name: use the shared header type (0051f980 0051fa00). (2) list unreferenced ??_G/~ copies: identical landed emitter = PK_DEBT line, else use the shared header's inline destructor.
11:08: 0076bdd0 also OUT of EVENTVEC_QUEST_1 (used differing copy in 007677e0 at HEAD) -> SR28 with 0076bd70.
11:09: 00a55400 00b38cc0 00b86510 (00a555c0 00b38d10 00b866a0) OUT of B_SOUND_GETDEF_1: landed parents C3DAnimation2, CEnginePrimitiveRenderer, CEngineSubPrimitiveRenderer have a wrong slot in their table (A's TABLES_BY_CLASS). LEFTOVER until A fixes them. Drafts p9_b7/k4s/dropped.
11:15 SR28 for SR24 and the builder of K1_23: please take src2/007b3760.cpp in place of src1/007b3760.cpp. It is your text plus the real vector::push_back and _M_insert_overflow and the deque iterator's steps of 007b5030; the leaf matches and ALL its copies now equal retail (007b5400 007b5030 007b4f20 007b4be0 007b51b0 007b52b0). HEAD's text has a used differing copy of 007b5030 and an unused one of 007b4f20. My rows 007b4f20 and 007b5030 (O2_10, name 007b4be0) take the names of those copies, so they go into K1_23 or land after it.
11:15: TOOL sr/vtpre.sh KITFOLDER (class-table check before the build). OUT: 0084b010 008954a0 (00593666 open; local ??_7CIntelligentPointer has 12 bindings, vtbetter.py), 00a0bac0 (0099a2f0 open; CSoundBankLH homes 00a0b6e0 00a0b8d0 00a0b980 have invented names).
11:17: Account C works in 00980000-00BFFFFF and 00CD0000-00F3FFFF (class tables, copies, spellings). B: only rows of the original lists there (claimed, 229). No other new rows there without asking main.
B_ENGINETABLES_1 = ORIG_OPEN/RS3_early (11 rows, 2 headers, 3 names) -> B7.
11:20: vtbetter.py on FullDecomp reads by use (BY_USE): 0084b010 passes, 008954a0 not (table used only by a helper copy). Both wait for A's GetLifeTime declaration in NEntityEvents_CEventExpressionPerformedTo.h; name 00593666.

## B_SOUNDBANK_1 (SR29; from A 11:21; all CLAIMED with engine/CASoundBank.h)
CSoundBankLH : CASoundBank (RTTI). Table 0x0129C9DC, base table 0x0129C9AC. Base virtual records agree in Ego_r, FableWin, Ego_d. CSoundBankLH is in no PDB: the override names are carried over from the base (README says so).
1 00a0b630 Open(const CWideString&) | 2 00a0b6c0 Close() | 3 00a0b6e0 ?SetBinaryLocation@CSoundBankLH@@UAEXABVCWideString@@@Z (calls CWideString::GetAsCharArray: the row's CCharString is wrong) | 4 00a0ba20 CCountedPointer<const CASoundBankSoundData> GetSoundData(long, bool) const | 5 00a0b8d0 ?IsSoundDataLoaded@CSoundBankLH@@UBE_NJ_N@Z | 6 00a0b900 GetSoundDuration(long) const | 7 00a0b980 ?SetAtmosVolume@CSoundBankLH@@UAEXM@Z | 8 00a0b990 SetAsAtmosBank() | 9 00a0ba40 IsCriteriaRegistered(const CCharString&) const | 10 00a0bde0 IsAtmosBank() const | 11 00a0b8e0 not in the base, stays descriptive.
Base bodies: 00a0bd20 ?IsCriteriaRegistered@CASoundBank@@UBE_NABVCCharString@@@Z, 00a0bd30 ?IsAtmosBank@CASoundBank@@UBE_NXZ. Row 00a0bac0 (closes 0099a2f0) waits for it.
Header renames: LoadCompiledBank, SetSourceLugPath, vfunc_5, vfunc_7, SetAtmos; users of the old names must be in the kit (00991c10 ...).
11:24: K1_13 READY (5 rows, 1 name). K1_17 22 rows, 3 names, READY when 0051b560 is on the shared header. -> B6.
11:25: 00c18a80 00c18ad0 RELEASED to A (NE3_CONTAINERS_1 closes both names). OUT of K3_13.
11:26: LEFTOVER 00623390 + 004a8f50 (CTestQuest::operator=, compiler-generated copy assignment: write it out inline in the class, header opt-in; not covered by the owner's rule). 00877eb0 00877f40 out (not in OPEN).
11:32: 00623390 + 004a8f50 back IN B_UIQUEST_1 (closed there).
11:33: LEFTOVER 004507a1: 00ada240 (text ready, p9_b4) + 00adcb90 (STL written out in the row). 00ada240 stays claimed.
11:49: TOOL sr/debtpre.py kNN OBJBASE (step 5 'debt changed' on trial objects; written for p9_b6, see its header).
11:57: READY O2_9 (26 rows, 12 names) + O2_9M (15, 5) -> B7. READY O2_10 (21, 10) + O2_9S (19 rows, 3 homes right) -> B4. TOOL: selpick over the whole kit shows copies that a strong HEAD definition hid.
11:58: READY K1_17 (25 rows, 3 names) K1_18 (17 rows, 7 names, 3 HOT; after K1_9 = B_CALLERNAMES_3) + K1_13 (5, 1) -> B6 as one kit, 47 rows, 11 names. 005f64dd also in K1_16 (SR24): one text.
11:55 SR28: TOOL for every kit before READY: `bash <lane>/selpick.sh KITFOLDER` (new objects KITFOLDER/n/<addr>.obj, HEAD objects KITFOLDER/h/<addr>.obj; the layouts of vtpre.sh work too). It reads the WHOLE kit: a name that a kit row defines strongly at HEAD and that goes or turns pick-any leaves landed rows outside on their own copies. STOP = such a copy differs and is used, the row has to come in.
O2_4C = 0076bd70 0076bdd0 007674a0 007677e0 (READY after O2_4B, closes 2): src2/007677e0.cpp has no copy of 0076bd70 any more and keeps every other copy byte for byte as at HEAD.
12:08: RS3_chunkedfile (79 rows, 87 tables) from A, CLAIMED -> B4 with K3_12.
12:19: 005e31f0: the text that lands is p9_b4/k_an/out/stage. RULE: drafts of a new plan go to a folder of that plan, never over a file in src1-src4 that a lines table names.
12:20: SR28 next: O2_11 (tree destructors, 18 names) O2_12 (15) O2_13 (14 + 00877840) O2_14 (4).

## 12:21 RS4 (A): copies that BEHAVE differently from retail, in our rows
RS4/FOR_B.tsv: 321 copies in our rows; column 4 = differs (42), not decided (25), same (254). If a row of your plan or kit stands there with 'differs', cure the copy in the same edit if it is cheap (landed opt-in, extern template), else name it in the README. RS4/PROVEN.tsv and EDITS.tsv have tried one-line cures for many rows. optimize("y", on) at a row's end is allowed now under the three conditions of R-NF409-2 with the scaffolding mark.
12:27: CLEAR ORDER: lower = _Rb_tree::clear, higher = map/set::clear within one unit (R-B1-4 withdrawn by B; A asked). Evidence: CLEAR_ORDER.md (SR28). 21 landed pairs = correction kit at the end of the lists.
12:28: A AGREED on the clear order; EXTRA_RULES corrected.
12:28: O2_8 READY (20 rows, 5 names, header CConsoleCommandBase.h) -> B7 with K1_23 (16 rows, 5 HOT) as B_CALLERNAMES_8.
SR30: K3_6 21 rows (24 names), K3_SHARED 55 (50), K3_HOT 33 (12), K3_8 24 (15), K3_7 11: texts in src3, state in KITS3.md. Rows to claim: K3_CLAIMS.tsv.
12:31: K3 plans CLAIMED (112 rows, 13 headers): K3_6 21/24 names, K3_SHARED 55/50, K3_HOT 33/12, K3_8 24/15, K3_7 11, K3_10 23.
12:33: CLAIMS: read <lane>/CLAIMS_NOW.tsv (copied after every claim), not wt_coord. O2_11A/B (36 rows, 18 names) CLAIMED.
12:39: RS5 (A's research on wrong calls) copied to ORIG_OPEN/RS5; HOT_GAPS.txt: 28 HOT addresses with callers in no plan -> K1_GAPS (SR24), O2_GAPS (SR28), K3_GAPS (SR30), SR29's constructor group.
- 00841f60: write LAddress::operator= out in the class (implicit copy assignment is not covered by the owner's rule)
12:47: HOT gaps of PLAN1 settled by SR24: covered by kc2 (CALLTARGETS_2), LHNET_1/2, O2_7B; 2 groups in K1_15 (SR29). 00778b30 stands in kc2 AND k32x (STRONG_32, set aside): keep it in kc2. 00877c40 unit 008771a0+00877840+00877c40 -> SR28 with O2_13.
12:49: NAME EVIDENCE for homes without a landed caller: rebuild/manifest/function_partition/UNREFERENCED_INCOMPLETE_*.tsv lists 44,951 unreferenced functions of Fable.exe (no rows, on purpose). Their calls name a home: e.g. 004385b0 = CPlayerGui::PeekAbilityDef proves GetDef<CCreatureAbilityDef> at 0043ffa0. 004385b0 needs no row (A).
12:53: O2_11A + 009d6490 009d41b0 009d4380 (tree of 009d3e80 = map<CCharString, CArray<unsigned long>>, two PDBs), O2_GAPS 8 rows: CLAIMED. A's EDITS.tsv has the vector form for 009d4330/009d4710: ours holds.
12:53: DRAFTS: no bare __forceinline (gate: NOT_PORTABLE); use FABLE_FORCEINLINE + fable_compiler.h. To fix: src2/009b54e0 009b71b0 009b7b10. Check: grep -nE '^[^/]*\b__forceinline\b' (a '#define __forceinline inline' in the file is fine).
12:57: RS3 (A's class tables) copied to ORIG_OPEN/RS3; FOR_B.tsv sent to B4 B6 B7 SR30. RULE: deleting destructor in a class table of a PDB class = ??_G<class>@@UAEPAXI@Z, never ScalarDeletingDestructor. K1_4's 004298f3 0042990f 0042992b: ??_G..@NUISystem.
12:59: 00bc67d0 + 00bc64f0 (constructors and slots of CEngineInternalPrimitiveGroup): own small kit, end of list or A/C.
13:00: NOPLAN_34.txt = 34 open names in none of PLAN1-4 -> SR24 (plan K5); 0085b720 is in O2_GAPS, 0099a2e0/a300/a380/ec30 SR29.
13:01: A's 13 proven row texts: ORIG_OPEN/RS3/for_b_rows (snapshot ef54e71a97; since then only 0076cc00 changed).
13:06: C_FOR_B.tsv = findings of account C on 331 rows we still need (row, needed_by, plan, finding). Compare your rows before READY / build. 0099a300 + callers -> C (G01).
13:07: FILES: write each plan's section into a file of its own, ORIG_OPEN/PLANS/<PLAN>.md, not into KITS1-4.md (two of us overwrote each other there). KITS1-4.md stay as they are for old plans.
13:11: RULING 005c04bf = ReleaseData<CPerItemData> (bytes = 004291de; dtor = 5-byte jmp 005c077a). K1_12's lines for 005c1946/005bf00b dropped; kit K_PERITEM (SR29).
13:12: READY RULE addition: vtpre.sh is not enough; run vtgate2 + vtbetter on every row that emits a class table (B4's gate stopped at step 6). B_HEROABILITY_1 = 005f89f2 005eede2 008111f0 00811830 00697c10 (B4, after UIQUEST_1).
13:18: 00719cb0 is C's (C_BASEDTOR, G01). The pair 00669df0/0066a1c0 is corrected AFTER C_BASEDTOR has landed (its call must take ~list). O2_GAPS -> B6 (_6 or _9), 00858e00 on hold (test without result).
13:22: TESTS of thin rows: a landed test that includes the row's source by name now gets the whole unit; run it as the lane does (source beside the test) before READY; missing link symbols are added to the test, checks stay unchanged. OPEN 646.
13:26: K1_15 (16 rows, 10 names) -> B7, B_CALLERNAMES_5 (overlaps O2_7B: 006cb010 0070a570 0070a860). BEFORE giving a plan to a builder: grep its rows in all waiting kits (p9_b?/k*/KIT.tsv).
13:32: SPLIT K5/O2_12: K5 (SR24) keeps all rows it has drafts for; O2_12 rest = 009b54e0 009b7b10 009b3a10 0086bb60 009e6270 009e72c0 009e7c70 009f6a70 009b02e0 (SR28). NO NEW differing copies, not even unused.
- 00a3f470 (~pair without own PDB record), 00b97d90/00b98040 (RC1 held, condition 2): open, see QUEUE.md
- 0065ee66 + 0065eef1 (CVillageTaskPatrol table, IsTaskAvailable): later kit, SR29
14:24: O2_12 READY (13 rows, after K4_1 and B_VECHOME_1) and O2_12B (3 rows, after C_LOCALBODIES_1): PLANS/O2_12.md. PLAN2.tsv has all 247 names. O2_13 and O2_14 are empty (folded into O2_12, K4_2, K5, C_STRINGS).
14:33: O2_12 READY again with 16 rows (00698430 0096f770 007fbe50 added; 0075daa0 is right since B_STRONG_15). K5: take src2/009e77e0_for_K5.cpp (four const casts removed, else 009e6270 keeps two names); see PLANS/K5_COMPARE.md.
- LATER: 50 header claims of landed B kits still open (scratchpad rel.txt); release at the end after a real check (CMapInfo.h is needed by B_CALLERNAMES_6).
15:12: O2_CLEARA READY (42 rows): PLANS/O2_CLEAR.md. src2/00756d00.cpp was wrong from 14:35 to 15:12 (it held the text for O2_CLEAR); it is the O2_10 text again; the O2_CLEAR text is src2/after_O2_10/00756d00.cpp.
18:32: 008c0900 008f3100 (B_TARGETSORT_1, B4): one merged text each, src2/, lines O2_3C_lines.tsv; closes 0078b230. The other leftovers are in ready plans: 00963640 K_LEFT_1 (in B4 k_lo), 00921630 0097b900 B_STRONG_35 (B7), 00ad54f0 00aca5f0 K3_6 (24 rows, no builder yet), 009b7b10 O2_12B (3 rows, buildable now).
18:48: OPEN_NOW_LEFT.tsv = the 29 names of OPEN_NOW.txt that no plan of B closes, with the reason; OPEN_NOW_PLANS.tsv = the other 491 with plan and builder folder (SR28).
