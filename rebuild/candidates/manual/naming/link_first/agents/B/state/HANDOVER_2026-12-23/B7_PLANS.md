# Plans of producer B7 that have no kit folder of their own, and open points (2026-12-23)
None of these was built or gated. "patch" = plans/<KIT>/edits.patch, checked with `git apply --check` on 617ea69cba only; the rows were NOT graded again on that commit.

| Kit | Rows | What | State | Waits for / to do |
|---|---|---|---|---|
| B_REVERB_4 | 55 tests (13 function rows, 42 unwinding rows) | tests compile the rows' own sources | patch, tests passed one by one on an older base | small kit, tests only; checks must be kept or stronger |
| B_STRONG_34 | 5 | from an old plan | patch, old drafts | leave out 006e8520 006e93c0 006ea770; goes with RING |
| B_STRONG_32 | 1 (00778b30) | what is left of that kit | patch, old draft | do not edit 00c28870 or 012134d1 |
| B_GETEVENT_2 | - | plan only, no text here | not started | after B_STRONG_32 |
| B_ANIMFILTER_1 to _4 | 48, 44, 21, 3 | animation filter callers | patches, old drafts | MODECTORS sheet into _2; 00742da0 moves from _3 to _2; 007435e0 becomes a thin row of 00742da0; 0092da20 is out |
| list<long>::_M_insert_dispatch | 00513b60 005794c3 | one 48-byte function under several names | no text; copies of 005785b3 005786b5 00579f3e 00579f5f 00579fd8 0057a060 are equal | callers 00706b50 00579786; the 66-byte copies in 00579cde 00579e1b 00579e4e need the size form |
| CVertexShaderInput constructors | 00a986b0 00a98740 with 00a910e0 00a91180 00a914b0 00a92740 00a931f0 | one unit | no text | own small kit |
| lib_wide_string.obj unit | 0099af00 0099af10 0099b6b0 0099be70 0099bf30 0099bff0 0099c120 | wide string members | drafts in plans/DRAFT_B7_LOOSE/B_CALLTARGETS_2_dropped | wide text is unsigned short (mangled G) |
| Loose drafts | - | plans/DRAFT_B7_LOOSE: dropped rows of B_STLHOMES_1, B_RESIZE_1, B_CALLTARGETS_2, the CMapInfo group, 00471f60, 008e60d0; plans/DRAFT_00471f60: the 4-row draft | drafts, not all match | read NOTE.md where there is one |

K3_7 has no folder: its five rows are part of B_FILLN_1.
Further rows left for the end: 009f9a50 (needs an opt-in in fable_map.h), 0064a3ed and 00655eea (two optimize modes in one row), 0084b010, 008954a0, 00a0bac0 (after the CSoundBankLH slot names), 004fde50 (external helper into an anonymous namespace).

## Open points seen in landed rows (not cured by any kit above; notes of B7, check before use)
- 00502e90 still defines 00502b00 and 004ff750 strong (double definition as at HEAD
- it needs their bodies visible) and holds a pick-any GetSubDef<CShopDef> of the strong home 005130a0
- 00af59a0 (CParticleSystem::Update, eight local classes
- binds the sort 0076c000 through its own namespace
- 0076c360 and 0076c180 bind 0076c000 by private names)
- ports of 00b2a010, 00b91140, 00a27030
- twin 0075bc40 of 008e60d0
- 007fdb10 defines a copy under 008e60d0's old stand-in name
- 00799790 binds 00799fb0 by a local non-template GetAllThings
- 00857b70 port
- 006fda20/006fe7c0 hold 50-byte copies of 006fe5b0 (131)
- 00b3ab80's stand-in name (thin ??_G)
- twins 00baba70/00b32ff0 (AddRepeatedZSprite)
- TARGETSORT's shared body in engine/CThingCompare_BestForTargeting2.h
- follow-up 004aa030/0062ed40 `_Construct` spelling
- 00deb000 body
- CMixBuffer slot rows 00c59240 and 00c57f00 placeholder names
- 004dd118 binds 004db748 as `?Helper_4db748@@…`
- CTCHaste's ??_G 004e2b68 stand-in name
- constructor rows of the DEFDTOR classes still on local models (0045604d 00457073 00457716 0045851d 00455cd1 00456ffe 0045a0ee)
- 004d04f0/004d0bf0 family
- home 0053ca7b still named std_list_node_insert
- COptimisedPrimitive header lacks RemapGroups
- 0046c022's home has a vector without allocator argument
- CQ_MinionCampScript.h's forward declarations CMCMinion/CMCMinionGuard drop the underscore
- 00652fa4's SPEED_BODIES header parts can be retired
- 00651b04 keeps a 52-byte erase(first,last) copy
- CV_BookCollectingScript.h default size c8 is wrong (retail b8, Alloc 0x00E57A50)
- 0041c4a0's own object still holds a 30-byte ??_G copy
- 00a0b980 needs slot methods in CSoundBankLH.h
- 19 landed rows model CPSCRenderMesh locally
- homes 0059400c/005947b6/00513a80 are the pair<long,long> vector helpers
- 00918f30/00918f70/00918f90 bind ~CAIStateGroup_Gaze by private names, and 00918230/009182d0/00927c00 hold differing 12-byte copies of it
- 00448950 binds 00448380 by a private name
- 00488b20 and 004a0940 need a whole port to shared headers
- 00f3f960 / 00715a70 / 0058301a keep differing pick-any copies present at HEAD
- second file for 00548510/00548520 in fable_video_system.h model
- small unlanded SDK-matched reverb functions (00c69630 00c696c0 00c696f0 00c69750 00c697d0 00c69a30 00c69a60 00c6a410, 00c69840) in krw/SDK_MATCH.txt
- 35 funclet rows with a wrong self line (toolpatch/funclet_self_lines.tsv
- 01212100 cured)
- 012152d0's file has `// Flags:` before its EH line
- 00c21f20's comment still has old names
- 009e6fa0 keeps descriptive record model and names
- ten landed files (006b97e0 009e6910 009e66f0 00a2f740 00a6f070 00a70ff0 00a717a0 00a73db0 00a747b0 00cba8e0
- also 009e5170/00cbdf70 comments) still give CCharString::operator< the address 0x009E6530
- landed copies of operator< that differ from 0042a990 (COPIES_TO_CURE.tsv)
- used differing copies left: insert_unique in 009c47a0 (202) and 00501450 (155), _M_find 0042b467 in 0041e6d3 (73, no cure), GetSubDef<CWeaponDef> in 005cbc36 005c770c 0041e6d3 008c89d0 006ea5f0 008f3020 005c3180 (blocks 008c0900/008f3100, drafts k5o/dropped
- 0078b230's caller spelling stays open), GetSubDef<CCreatureDef> 29 used differing copies
- 0070b240's used copies of 0070aa50 (60) and 0070aaf0 (56), =HEAD, not in retail
- 00825440 008f60c0 0079acc0 landed text newer than drafts
- m_option76 v AllowSubEventDecoding naming in 00c17640 00c16d90 00c17400 00c16f00 00c2e0c0 00c2e140
- factory 00c1efc0 binds the item constructors as ??0CFactoryProduct_10101/_10102/_10103
- calltargets.py ignores `delete` lines of TABLE_CHANGES
- 00c5c130 blocked by verify_and_land NOT_GENUINE for thin rows with a Retail-asm note
- CTCSoundAtmosphere/Village have no shared header (007f50b0 007f5150 007f5620 007f5370 007f53b0 004dce75 004dce78 004dce88)
- T3 queue has no removal format
- libpk half of IPTR_CTORS
- the shared GFSerialiseVectorBinaryIn body does not fit speed instances like 00619620/00619130
- 00485a46 binds 004853bd by a private name
- 00419365 0041977d 00455e90 0045c523 (A's ED1)
- landed 0091f990 still uses local pointer model
- 00b2b120 binds 00a69f70 by a private name
- 0043027a 00655a2e 004da6c8 with 004dd7ea 004e1c5c 00818ca0 (kst/dropped/NOTE.md)
- one.py and try_hw.sh have no toolset switch
- kit_tests.py cannot read NEW_ROWS rows
- strongdef_check does not exempt a thin row whose parent is a row of the same kit though the parent's HEAD object already held the copy
- clash6b.py reports pairs of one unit
- usedchg.py misses a copy that was equal at HEAD and now differs (0047a9f0)
- respell_batch.py has no DATA_ADDEND support (008fc430's port onto the shared header left out for that)
- test of 00709970 checks nothing
- 00475e92 vector<C2DVector>::resize(n,x) (00ae7b10 holds 66 v 62 bytes)
- 00515250 / ~CMapInfo 0050f910 group (drafts kre2/dropped/CMapInfo
- callers 00506940 0051a350 0051b560)
- three catalog PassPatterns still say CLandscapeBackgroundPatch_00c699f0/00c6a3b0/00c75590, also the tests of the six 00c554c0… rows
- unwinding-row tests 0121xxxx of the reverb rows still use own models
- bank rows OpenBankFile 00c17640 00c16d90 00c17400 00c16f00 00c2e0c0 00c2e140 use m_option74..7a names
- 00c449a0 needs an own-name decision (keeps 00c3d0d0 split)
- 00c1e500 keeps a by-address class name
- CUnprovenThing_00877eb0/_00877f40 type names
- 0099eae0 still has many own-name callers
- optional K1_2b.2 005f89f2/008111f0/00811830/005eede2 (005eede2 defines a strong GetDef<CHeroAbilityDef> with a wrong 40-byte body)
- 006821e0 keeps local STLport models
- shared std::vector has no `assign`
- no shared header for CCreatureAbilityDef (only _quarantine), CShaderBankEntry, COpinionDeedMaskDef and NTCMessages::CMessageBase (0077cde0 0072e560 00705fe0 model it)
- K3_4 names that stay split: 0098b860 (00b3b5d0), 00a62920 (009d6490 009c4120), 00b83d30 (00b81d60), 00bf6d50 (00bdc150)
- stand-in ?FindDef_s7r_0 still in 007cbdc0 005bf654 005b4795 005b5be6 007713c0 005fb7e0 005ee3b3 0073af60
- 0064a3ed/00655eea (two optimize modes in one row), WIDESTR callers with private names 009a64b0 00a0b6e0 00a3e4b0 00a3e800 00406f70 0099cc80
- 009f9a50/00451b4b (tree clear size home v 51-byte copy, needs an opt-in in fable_map.h), 00915890 home with a local list type, 00593666 through 008954a0
- CGenericVar's ValSLONG has no accessor in its header, 00528610 / 0057fe4a / 0058117e homes keep local names, 0086da30 calls 0086d0c0 by a private name, 00432ee9 0049c770 0049c780 00579435 009d58d0 still have other callers with own names
- 0099a2f0 split through 00a0bac0
- 00500490 (AddToHomeBuildingList, twin of 005003e0) is not landed
- 013893ac UnitSet split through 008faa80
- 007fd4b0 (008f5490), 008092d0 (00809970), 0080c460 (008cb500), 0082cd80 (0082cea0) split through outside callers
- CCreatureAction_RockTrollShakeAndExplode/_RockTrollFallToDeath/_AlertAllNearbyToThing have no shared header
- 00b33b50 emits three wrong tables word for word as at HEAD (012a1308, 0129a054, 0129a030)
- 00792640/00797a60 use local STLport models
- 0076b320 split through 007674a0 (with 0076bd70/0076bdd0)
- 007b5030 through 007b3760 (132-byte copy v 170)
- 007ced40 defines 007ceb00's constructor name with an empty body
- 0082e250 split through 0081e960 0081e9f0 00820c90 00820b80
- 0047547d through 00475453
- 00436ac0 through 006aee40 00799fb0 008e60d0
- 0049c370 through 00877c40
- 006d41f0 matches only with two local models
- 00567240/00567a40 need CWideStringData::operator== without its named reference
- CTCCreatureTintEffect.h declares no constructor/Reset
- 006b7360 (??_GCEnvironment) landed under an invented name
- 006cade0 still bound by private names in 00bee420 00bee4e0 00bee7b0 (K3_10)
- 005bb346 differing copies in 006ca8c0 006cb390 006cb470 0070aea0 00beea00
- 00a5e9c0 split through 00a5d8b0
- 0099a3b0/0099ebf0 other callers (006e11f0 006ac910 00438570 00699090 00aa49d0)
- 009cb1f0 keeps local STLport models and a used 35-byte copy of 009cabc0
- 0065b400 (kc4) could take A's class table text (closes 11 per FOR_B.tsv)
- 00857f30 own name PAV vs AAV
- ??1CAFile's other callers (C / B6)
- 00471f60/00471f97/00471e44/00471e17 vector<EOpinionAttitudeType> names
- landed tests of 004fb310, 005eda20 and 00750e20 check nothing (print PASS only)
- 0050a650's five and 00821a80's two remaining copies
- 0044c6c2's 31-byte ??_GCGameDefinitionManager copy (own local classes)
- 004e366b's self table line is newer than its landed source.
