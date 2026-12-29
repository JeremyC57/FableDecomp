# Lines that the prepared kits need before their build: measured ahead, 29 December 2026

**How it was measured.** A tree of my own at 7af61ff8a2 (`lanes/ahead/t`). For each kit the input stood in it, `respell_batch.assemble()` wrote the kit's tables from HAND.tsv and the census (every row counted as proven), names that rows outside still define were taken from the newest symbol-cache entries as `definer_check` does, then the unchanged `land_check.sh` of that head ran with LAND_PRE=1 (files, policy, flags, tables, step 3b, 3c, tracker; it compiles nothing). Proof of the method: the real build of C_NHEAD_3 gave 86 rows, 110 table lines and the same stops. After the lines below were put into a trial copy of the input the pre-check was run again; "passes" means KIT_.._PRECHECK_PASS there. Nothing was built, no input, list or tool changed.

**Valid for 7af61ff8a2.** A kit that waits for another kit is measured again on its real base: `bash lanes/ahead/two.sh KIT` needs the tree moved to that head first (mktree.sh, pairs0.py, base.json). The faults stay, some first columns of the moves can change.

**The pre-check alone is not the whole build.** What respell_batch.py itself refuses (names, flags lines, bytes, alignment) was read from the trial objects and its text; a missing `// Flags:` line and a cut-short `// Leaf:` line it writes by itself.

**Which lists stop lanes 3 and 4.** TWONAME_OK and prekit.ok are read only by `tools/go.sh` of the other machine (`twoname.py`, `prekit.sh`); no script of lanes 3 and 4 and no gate step reads them. Their judgement was worked out all the same (`lanes/ahead/lists.txt`, whole lines). What stops lanes 3 and 4 in the same matter is the tracker (EXPECTED_MOVES), step 3b (RESIDUAL_OK, fed by in/KIT/RESIDUAL_ADD.txt), step 3c (SELF_MULTI_OK.tsv, which the builder tool takes from in/KIT) and step 3d (names without an address).
**MAY list.** `home_change.py --report` of the head on the trial objects of all 14 kits: rc 0 for each, 0 faults in the HOME_CHANGE.tsv files, no strong home that turns pick-any without a line. Every stated address stands on MAY: 004d97ce, 0065fbe1, 0048bc40 004048e0 004d4033 00b288c0 0082c4c0, 004936ec, 0058148d 00689370 00612980, 00c48770 00c48d90 00c169d0 00c16b10 00c48860. **No MAY line is missing.**
(a) to (e) = standing answers of the coordinator in RULES.md, 16:00 and 16:52.

| Kit | Passes the pre-check as it stands | With the lines below | Real faults |
|---|---|---|---|
| C_NHEAD_3 | built 16:33 | - | settled by main (00c16900, 00c20340) |
| C_NMIX_11 | no | **passes** | 1 left: `// Flags: default` in 00491ad2; the others cured by its builder with these lines (16:00) |
| C_NTEXT_7 | no | 1 line | HAND line of 006637d0 (cured in the input, YES of 16:54) |
| C_NMIX_17 | no | **passes** | 3 (two stop the build or the gate) |
| C_NCURE_6 | **yes** | nothing needed | 0 |
| C_NENGINE_1 | no | tracker measured | 4 |
| C_NTEXT_1 | no | **passes** | 0 |
| C_NCURE_17 | **yes** | nothing needed (built 16:11) | 0 |
| C_WSCRIPT_1 | **yes** | nothing needed | 5 rows, found by its own build too |
| C_NTEXT_8 | no | **passes** | 2 |
| C_NTEXT_2 | no | tracker measured | 1 (three pairs) |
| C_NMIX_24 | no | tracker measured | 6 |
| C_NSOUND_2 | no | tracker measured | 2 |
| C_NSOUND_3 | no | tracker measured | 4 |

Under the lists: `OUT` = the line goes out of EXPECTED_ADD.tsv, `CHANGE` old -> new, `ADD` = new line. ADD lines "to agree_pdb" or "to agree_std" that the builder tool also predicts by itself stand in EXPECTED_MOVES.tsv anyway (C_NMIX_17: 00512890 and 8 more; C_NTEXT_8 29, C_NTEXT_2 15, C_NMIX_24 9 of them); they do no harm in EXPECTED_ADD.tsv. "tracker measured" = all steps before the tracker passed in the trial, the list below is exactly what the tracker (last step) gave; it was not run once more with the list.

## C_NMIX_11
Its builder has taken the trial files and the coordinator has answered (16:00). Two differences to what stands in the input now: (1) `013bb660`: with `delete` instead of `replace` in DESCRIPTIVE.tsv the address becomes agree_pdb, as the builder tool predicts by itself, and nothing has to be taken out by hand; the name stands in the PDB list (ghidra_out/egod_carved_names.tsv), and a PDB name takes no descriptive line (CLAUDE.md, 30 November). (2) the trial passes with these files: `lanes/ahead/fixin/C_NMIX_11/`.

DESCRIPTIVE.tsv, instead of the `replace` line of 013bb660:

```
delete	013bb660	?g_lastLungeFrame@@3JA	the variable has its real name now (?LungeLastFrameUsed@NBalverineCombat@@3JA, Ego_r.pdb, Ego_d.pdb, FableWin.pdb)	was:?g_lastLungeFrame@@3JA
```
With it the line `013bb660 agree_descriptive agree_pdb` stands in EXPECTED_ADD.tsv.
TWONAME: seven pairs, all differ in the ?A0x number only (d); already in TWONAME_OK.txt.
**Fault that is still in the input: 00491ad2 has the line `// Flags: default` (as at HEAD), the catalog has no flag.** respell_batch.py (normalize_comments) drops only `none` and `(none)`, compares `default` with nothing and puts the row back to HEAD: the build ends "not every row proven", as 004e1d20 of C_WSCRIPT_1 did today. Cure: this comment line goes out of src/00491ad2.cpp.

## C_NTEXT_7

**Fault, cured in the input:** HAND.tsv had no line for the own name of 006637d0 (hand.py misses it, the Leaf line ends in ?A0x). Without it the pre-check stops at step 2b (LEAF_MISMATCH). The number is that of the trial object:

```
006637d0	?CreateWeaponHitTargetEffect@@YIXPBVCThing@@ABVC3DVector@@1_N22@Z	?CreateWeaponHitTargetEffect@?A0xe00886c0@@YIXPBVCThing@@ABVC3DVector@@1_N22@Z	006637d0
```

EXPECTED_ADD.tsv, one line (YES of 16:54):

```
006637d0	split_fixable	agree_pdb
```

## C_NMIX_17   (passes the pre-check with the lines below; the build itself needs fault 1 and step 3d fault 2)

### Faults
1. **00404a90 and 00405350 cannot be proven by respell_batch.py: the build puts both rows back ("not every row proven").** They name `gIME` 0x013B7CD8 plus an offset where HEAD names 19 separate variables; the number in the object changes. Measured on the trial objects: `leafeq.py` with the HAND pairs FAILS ("bytes differ", only the 19 address fields of each row differ); `leafeq.py --data-addend` with the pairs taken out of the map PASSES for both, each place proven to be the same address. The gate takes this through DATA_ADDEND.tsv (step 7d), the builder tool does not know the file; landed model with the same treatment by hand: C_NR3P3_2 (0x009BE530, 0x009E3620; there LEAFEQ.tsv has no pair for them). Needed: DATA_ADDEND.tsv in the kit, these pairs not in LEAFEQ.tsv, the two rows staged after the build as in C_NR3P3_2. This is for the coordinator to decide.

DATA_ADDEND.tsv:

```
old	new
?DefaultAppearance@CIME@NUISystem@@2UIMEUI_APPEARANCE@@A	?gIME@@3VCIME@NUISystem@@A
_g_FableImeCancelOnOkClick_013B7D28	?gIME@@3VCIME@NUISystem@@A
_g_FableImeCandidateColourBase_013B7CF8	?gIME@@3VCIME@NUISystem@@A
_g_FableImeCandidateColourBorder_013B7CFC	?gIME@@3VCIME@NUISystem@@A
_g_FableImeCandidateColourConverted_013B7D0C	?gIME@@3VCIME@NUISystem@@A
_g_FableImeCandidateColourInputError_013B7D14	?gIME@@3VCIME@NUISystem@@A
_g_FableImeCandidateColourInput_013B7D04	?gIME@@3VCIME@NUISystem@@A
_g_FableImeCandidateColourTargetConverted_013B7D08	?gIME@@3VCIME@NUISystem@@A
_g_FableImeCandidateColourTargetNotConverted_013B7D10	?gIME@@3VCIME@NUISystem@@A
_g_FableImeCandidateColourText_013B7D00	?gIME@@3VCIME@NUISystem@@A
_g_FableImeCaretWidth_013B7D20	?gIME@@3VCIME@NUISystem@@A
_g_FableImeCaretYMargin_013B7D21	?gIME@@3VCIME@NUISystem@@A
_g_FableImeCompositionTranslucence_013B7D18	?gIME@@3VCIME@NUISystem@@A
_g_FableImeSymbolColourOff_013B7CE8	?gIME@@3VCIME@NUISystem@@A
_g_FableImeSymbolColourText_013B7CEC	?gIME@@3VCIME@NUISystem@@A
_g_FableImeSymbolColour_013B7CE4	?gIME@@3VCIME@NUISystem@@A
_g_FableImeSymbolHeight_013B7CF0	?gIME@@3VCIME@NUISystem@@A
_g_FableImeSymbolPlacement_013B7CF2	?gIME@@3VCIME@NUISystem@@A
_g_FableImeSymbolTranslucence_013B7CF1	?gIME@@3VCIME@NUISystem@@A
```
   The old names stay in reloc_bindings.tsv as dead lines at 0x013B7CE4 to 0x013B7D28 (HAND.tsv gives the base address, so the tool finds no line to delete). That stops nothing; they can go through TABLE_ADD.tsv.
2. **Step 3d stops: three landed rows outside the kit still define the constructors under the old signature.** 00d69450 and 00d6ed40 define `??0CQ_HangingTreeEvilScript@NScript@@QAE@PAXPAVCGameScriptInterface@@@Z` (home 00d68f00), 00d80e10 defines `??0CQ_HeroSoulsBriarScript@NScript@@QAE@PAXPAVCGameScriptInterface@@@Z` (home 00d80c30); source lines 55 and 63, 55 and 62, 65 and 75. The kit takes the last address away from both names, nohome_copies.tsv has none of them, no other kit of the order holds these rows. Cure: the three rows join with the signature of the PDBs (two parameter types).
3. **17 variables get a name without a descriptive line** (they would move to agree_unverified, 11 of them down from agree_descriptive, with HEAD's line left on the old name). All 16 member names stand letter for letter in GameCODA SDK 2.10 CODAApi.lib; `name` is there as a static of the same function with another block number.

DESCRIPTIVE.tsv:

```
add	0143bc28	?m_ffSourceCommit@CCodaEnvironment@@0IA	one-source:gamecoda-sdk	GameCODA SDK 2.10 CODAApi.lib, CodaEnvironment.obj has the same symbol; no PDB name
replace	0143bc30	?m_name@CSalCpuInfo@@0PADA	one-source:gamecoda-sdk	GameCODA SDK 2.10 CODAApi.lib, SalCpuInfo.obj has the same symbol; no PDB name; was:?g_cpuName@@3PADA
replace	0143bc60	?m_maker@CSalCpuInfo@@0PBDB	one-source:gamecoda-sdk	GameCODA SDK 2.10 CODAApi.lib, SalCpuInfo.obj has the same symbol; no PDB name; was:?g_cpuVendorName@@3PBDB
replace	0143bc64	?m_model@CSalCpuInfo@@0PBDB	one-source:gamecoda-sdk	GameCODA SDK 2.10 CODAApi.lib, SalCpuInfo.obj has the same symbol; no PDB name; was:?g_cpuModelName@@3PBDB
replace	0143bc68	?m_features@CSalCpuInfo@@0IA	one-source:gamecoda-sdk	GameCODA SDK 2.10 CODAApi.lib, SalCpuInfo.obj has the same symbol; no PDB name; was:?g_cpuFeatures@@3KA
replace	0143bc6c	?m_speed@CSalCpuInfo@@0IA	one-source:gamecoda-sdk	GameCODA SDK 2.10 CODAApi.lib, SalCpuInfo.obj has the same symbol; no PDB name; was:?g_cpuSpeedMHz@@3JA
replace	0143bc70	?m_l2CacheSize@CSalCpuInfo@@0IA	one-source:gamecoda-sdk	GameCODA SDK 2.10 CODAApi.lib, SalCpuInfo.obj has the same symbol; no PDB name; was:?g_cpuL2CacheKB@@3KA
replace	0143bc74	?m_logicalProcessors@CSalCpuInfo@@0IA	one-source:gamecoda-sdk	GameCODA SDK 2.10 CODAApi.lib, SalCpuInfo.obj has the same symbol; no PDB name; was:?g_cpuLogicalCount@@3KA
add	0143bc78	?m_bInitialized@CSalCpuInfo@@0_NA	one-source:gamecoda-sdk	GameCODA SDK 2.10 CODAApi.lib, SalCpuInfo.obj has the same symbol; no PDB name
replace	0143bc79	?m_bHasCMOV@CSalCpuInfo@@0_NA	one-source:gamecoda-sdk	GameCODA SDK 2.10 CODAApi.lib, SalCpuInfo.obj has the same symbol; no PDB name; was:?g_cpuHasCMOV@@3_NA
add	0143bc7a	?m_bHasMMX@CSalCpuInfo@@0_NA	one-source:gamecoda-sdk	GameCODA SDK 2.10 CODAApi.lib, SalCpuInfo.obj has the same symbol; no PDB name
replace	0143bc7b	?m_bHasFXSR@CSalCpuInfo@@0_NA	one-source:gamecoda-sdk	GameCODA SDK 2.10 CODAApi.lib, SalCpuInfo.obj has the same symbol; no PDB name; was:?g_cpuHasFXSR@@3_NA
add	0143bc7c	?m_bHasSSE@CSalCpuInfo@@0_NA	one-source:gamecoda-sdk	GameCODA SDK 2.10 CODAApi.lib, SalCpuInfo.obj has the same symbol; no PDB name
add	0143bc7d	?m_bHasSSE2@CSalCpuInfo@@0_NA	one-source:gamecoda-sdk	GameCODA SDK 2.10 CODAApi.lib, SalCpuInfo.obj has the same symbol; no PDB name
replace	0143bc7e	?m_bHasFPU@CSalCpuInfo@@0_NA	one-source:gamecoda-sdk	GameCODA SDK 2.10 CODAApi.lib, SalCpuInfo.obj has the same symbol; no PDB name; was:?g_cpuHasFPU@@3_NA
replace	0143bc7f	?m_bHas3DNow@CSalCpuInfo@@0_NA	one-source:gamecoda-sdk	GameCODA SDK 2.10 CODAApi.lib, SalCpuInfo.obj has the same symbol; no PDB name; was:?g_cpuHas3DNow@@3_NA
replace	0143bc80	?name@?1??Initialize@CSalCpuInfo@@CAXXZ@4PADA	one-source:gamecoda-sdk	GameCODA SDK 2.10 CODAApi.lib, SalCpuInfo.obj has the function-local static name of CSalCpuInfo::Initialize (?name@?CP@??Initialize@CSalCpuInfo@@CAXXZ@4PADA; only the number of the block differs); no PDB name; was:?g_cpuBrand@@3PADA
```
4. Two lines of HEAD stay on names that go (no check stops there; the new names stand in the PDBs):

DESCRIPTIVE.tsv:

```
delete	0126deac	?g_BeerDrunkennessUnit@@3MA	the variable has its real name now (?DrunkennessDeltaPerSecondOfDrinking@CTCDrunkenness@@0MB)	was:?g_BeerDrunkennessUnit@@3MA
delete	013c5a70	?g_FontTextureCacheDirty@@3_NA	the variable has its real name now (GFontTextureCacheUpdateFlag, unnamed namespace)	was:?g_FontTextureCacheDirty@@3_NA
```

### Lines

**EXPECTED_ADD.tsv** (measured with the descriptive lines of fault 3; 52 addresses move; whole file ready: `lanes/ahead/final/C_NMIX_17/EXPECTED_ADD.tsv`). Against the present file of the input:

```
OUT    00542140	agree_unverified	agree_pdb
OUT    00d83350	split_fixable	agree_pdb
CHANGE 00c888a0	standin	agree_descriptive   ->   00c888a0	generated_linkonly	agree_descriptive
CHANGE 00c888b0	standin	agree_descriptive   ->   00c888b0	generated_linkonly	agree_descriptive
CHANGE 00c888c0	standin	agree_descriptive   ->   00c888c0	generated_linkonly	agree_descriptive
CHANGE 00c888d0	standin	agree_descriptive   ->   00c888d0	generated_linkonly	agree_descriptive
CHANGE 00c888e0	standin	agree_descriptive   ->   00c888e0	generated_linkonly	agree_descriptive
CHANGE 00c88900	standin	agree_descriptive   ->   00c88900	generated_linkonly	agree_descriptive
ADD    00512890	split_unknown	agree_std
ADD    00519420	split_fixable	agree_pdb
ADD    00c88890	split_unknown	agree_descriptive
ADD    00cba700	split_fixable	agree_pdb
ADD    00cbbda0	split_unknown	agree_std
ADD    00cbc940	split_unknown	agree_std
ADD    00cd2bf1	split_unknown	agree_std
ADD    00cd2c7c	split_unknown	agree_std
ADD    01223f00	standin	agree_std
ADD    01223f60	standin	agree_std
ADD    0126deac	split_fixable	agree_pdb
ADD    012bf1dc	standin	agree_descriptive
ADD    013b86a0	split_fixable	agree_pdb
ADD    013c5a70	split_fixable	agree_pdb
ADD    013c5a98	split_fixable	agree_pdb
ADD    013c7ac8	split_fixable	agree_pdb
ADD    0143bc28	split_unknown	agree_descriptive
ADD    0143bc78	split_unknown	agree_descriptive
ADD    0143bc7a	split_unknown	agree_descriptive
ADD    0143bc7c	split_unknown	agree_descriptive
ADD    0143bc7d	split_unknown	agree_descriptive
```
Reasons. OUT: 00542140 and 00d83350 have their PDB name as the only name at HEAD already. CHANGE: corrected first column (a). ADD to agree_pdb: whole name in the PDBs, only the ?A0x number differs (e). 012bf1dc: class table of CNullAudioStream, whose members have descriptive lines. 00c88890: its second name `?Dtor_00c88890@T@@` goes with row 00c88900. 01223f00 and 01223f60 (`_$E7`, `_$E9`): their variables 013c5a98 and 013c7ac8 have their name now, so the start-up pieces close with them. 0143bc..: fault 3.

TWONAME, names really differ (ask), 1 pair that stays:

```
TWO C_NMIX_17 006aeb60 home outside ?IsRegionFollower@CTCRegionFollower@@QAE_NPAVCThing@@@Z | other: [('?IsRegionFollower@CTCRegionFollower@@QBE_NPBVCThing@@@Z', ['0094d020', '0095f9a0'])]
```
The kit calls 006aeb60 by its PDB name; the home gets it in C_NTEXT_2, which lands next (coordinator, 08:56). The pair at 0143bc28 vanishes: the census shows no row that still binds `?g_flags_0143bc28@@3KA`, the table line goes with the kit.

TWONAME, ?A0x number only (d), 3 pairs:

```
TWO C_NMIX_17 013c5a70 home no row - | other: [('?GFontTextureCacheUpdateFlag@?A0x07e69781@@3_NA', ['009a25d0']), ('?GFontTextureCacheUpdateFlag@?A0xd56aaf78@@3_NA', ['009a23e0']), ('?GFontTextureCacheUpdateFlag@?A0xf7be5942@@3_NA', ['009a2000'])]
TWO C_NMIX_17 013c5a98 home no row - | other: [('?g_StreamingFontCacheBufferData@?A0x07e69781@@3U?$StreamingFontCacheBufferData_static@$0CA@$0CA@@1@A', ['009a25d0']), ('?g_StreamingFontCacheBufferData@?A0x3f209476@@3U?$StreamingFontCacheBufferData_static@$0CA@$0CA@@1@A', ['009a3c20']), ('?g_StreamingFontCacheBufferData@?A0x81019e17@@3U?$StreamingFontCacheBufferData_static@$0CA@$0CA@@1@A', ['01223f00']), ('?g_StreamingFontCacheBufferData@?A0x8d2021c1@@3U?$StreamingFontCacheBufferData_static@$0CA@$0CA@@1@A', ['01223f60']), ('?g_StreamingFontCacheBufferData@?A0xb75a8b2d@@3U?$StreamingFontCacheBufferData_static@$0CA@$0CA@@1@A', ['009a1140']), ('?g_StreamingFontCacheBufferData@?A0xf7be5942@@3U?$StreamingFontCacheBufferData_static@$0CA@$0CA@@1@A', ['009a2000'])]
TWO C_NMIX_17 013c7ac8 home no row - | other: [('?g_StreamingFontCacheBufferData2@?A0x07e69781@@3U?$StreamingFontCacheBufferData_static@$0EA@$0EA@@1@A', ['009a25d0']), ('?g_StreamingFontCacheBufferData2@?A0x3f209476@@3U?$StreamingFontCacheBufferData_static@$0EA@$0EA@@1@A', ['009a3c20']), ('?g_StreamingFontCacheBufferData2@?A0x81019e17@@3U?$StreamingFontCacheBufferData_static@$0EA@$0EA@@1@A', ['01223f00']), ('?g_StreamingFontCacheBufferData2@?A0x8d2021c1@@3U?$StreamingFontCacheBufferData_static@$0EA@$0EA@@1@A', ['01223f60']), ('?g_StreamingFontCacheBufferData2@?A0xb75a8b2d@@3U?$StreamingFontCacheBufferData_static@$0EA@$0EA@@1@A', ['009a1140']), ('?g_StreamingFontCacheBufferData2@?A0xf7be5942@@3U?$StreamingFontCacheBufferData_static@$0EA@$0EA@@1@A', ['009a2000'])]
```

## C_NCURE_6
Nothing needed: the pre-check passes as it stands (8 moves as announced; 10 names lose their address, no row outside uses one). Not two-name pairs of the kit but of HEAD: 005bf24a -> 005bf00b, 005bec40 -> 005c1946.

## C_NENGINE_1

### Faults
1. **Nine files are letter for letter HEAD's text: the edit step (apsrc.py) stops with an assert before anything is compiled.** They go out of in/: src 0065edba 0065edf0 0065ee0c, tests 0075ef00 0075f0e0 0075f180 0075f1f0 0075f3e0 00a495f0 (the rows stay in rows.txt and MODEL.tsv).
2. **Two `replace` lines of DESCRIPTIVE.tsv lack `was:`, the pre-check stops at step 3 ("descriptive").** HEAD has a descriptive line for both addresses now.

DESCRIPTIVE.tsv, the two lines whole:

```
replace	007094d0	??$_Destroy@PAV?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@@std@@YIXPAV?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@0@0@Z	one-source:caller-binding	STLport 4.6 _construct.h on vector<CModifierEntry>; operator= 0x00709660 calls it; in no PDB; was:??$_Destroy@V?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@YIXPAV?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@0@0@Z
replace	0070a860	??$find@J@?$_Rb_tree@JU?$pair@$$CBJVCEngineTextureDecal@@@std@@U?$_Select1st@U?$pair@$$CBJVCEngineTextureDecal@@@std@@@2@U?$less@J@2@V?$allocator@U?$pair@$$CBJVCEngineTextureDecal@@@std@@@2@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBJVCEngineTextureDecal@@@std@@U?$_Nonconst_traits@U?$pair@$$CBJVCEngineTextureDecal@@@std@@@2@@1@ABJ@Z	one-source:caller-binding	STLport 4.6 _tree.h member template find of the tree of map<long, CEngineTextureDecal>; PeekEngineDecals 0x0070A570 calls it; in no PDB; was:?find@?$map@JVCEngineTextureDecal@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCEngineTextureDecal@@@std@@@3@@std@@QAE?AU?$_Rb_tree_iterator@U?$pair@$$CBJVCEngineTextureDecal@@@std@@@2@ABJ@Z
```
3. **Step 3d stops: 00594f78, a landed row outside the kit, defines `?CLandscapeBackgroundPatch_ScalarDeletingDestructor@@YIPAXPAXHI@Z`** (its line 7), the old name of 0065e935, which loses its only address. The row is `??_GCVirtualKeyboard@@QAEPAXI@Z` (self_symbols.tsv, its own comment: FableWin.pdb). Cure: it joins, with that function as the deleting destructor of the shared class; no kit of the order holds it.
4. **Two homes lose a name that copies outside still have: 0065d5a0 and 006e54d0.** 0065ffca defines `??1?$CCountedPointer@VCVillageTaskHorn@@@@QAE@XZ`; 006e3b90 00a43e80 00a43ee0 00a43f80 00a440f0 00a4aa10 00a4aa70 define `??1?$vector@VCLipSyncPhoneme@@V?$allocator@VCLipSyncPhoneme@@@std@@@std@@QAE@XZ`. The builder tool then keeps the two table lines, step 3b stops ("residual"), and both addresses go DOWN from agree_pdb to split_pdb_multi. BINDINGS_FOR_A.tsv does not cure it: the real homes (0x0065E2DB; none known for the vector) are no landed rows, the names would have no address and step 3d would stop at the eight rows. Either the eight rows are cured first, or both names stay for now with the lines below. Decision of the coordinator; I would take the lines and name the pair as open work.

RESIDUAL_ADD.txt (new file in in/KIT):

```
??1?$CCountedPointer@VCVillageTaskHorn@@@@QAE@XZ	the table line at 0x0065D5A0 stays: the landed row 0x0065FFCA outside the kit still defines a copy of this destructor
??1?$vector@VCLipSyncPhoneme@@V?$allocator@VCLipSyncPhoneme@@@std@@@std@@QAE@XZ	the table line at 0x006E54D0 stays: the landed rows 0x006E3B90 0x00A43E80 0x00A43EE0 0x00A43F80 0x00A440F0 0x00A4AA10 0x00A4AA70 outside the kit still define copies of this destructor
```

### Lines

**EXPECTED_ADD.tsv** (measured with 2 and the two lines of 4; 61 addresses move; whole file ready: `lanes/ahead/final/C_NENGINE_1/EXPECTED_ADD.tsv`). Against the present file of the input:

```
OUT    005bb346	split_fixable	agree_pdb
OUT    0065fecb	split_unknown	agree_descriptive
OUT    00706e00	split_fixable	agree_pdb
OUT    007094d0	split_unknown	agree_descriptive
OUT    00709970	agree_unverified	agree_pdb
OUT    0070a860	split_unknown	agree_descriptive
CHANGE 0047b330	standin	agree_pdb   ->   0047b330	generated_linkonly	agree_pdb
CHANGE 0065e935	standin	agree_descriptive   ->   0065e935	agree_unverified	agree_descriptive
CHANGE 0065fe69	split_unknown	agree_descriptive   ->   0065fe69	agree_std	agree_descriptive
ADD    0065d5a0	agree_pdb	split_pdb_multi
ADD    006e54d0	agree_pdb	split_pdb_multi
```
Reasons. OUT 0065fecb 00706e00 00709970: one name at HEAD already. OUT 007094d0 0070a860: agree_descriptive before and after. OUT 005bb346: 0077b860 (HEAD's text, C_NCURE_10) still calls `??0CCompositeBlendDescVector@@QAE@ABV0@@Z`, two names stay. CHANGE: first column (a). ADD: fault 4, not covered by a standing answer.

## C_NTEXT_1   (passes with these lines)
No fault that stops the build. 004aa610 lost HEAD's line `// Flags: /Gr` (the catalog has /Gr). The builder tool puts the line in by itself, so the stage would differ from the accepted text by one comment line; better in the source.

src/004aa610.cpp, new second line:

```
// Flags: /Gr
```

**EXPECTED_ADD.tsv** (100 addresses move; whole file ready: `lanes/ahead/final/C_NTEXT_1/EXPECTED_ADD.tsv`). Against the present file of the input:

```
OUT    004aa030	split_unknown	agree_std
```
004aa030 goes out only while 006c3e80 has HEAD's text (it uses `??$_Construct@V?$CIntelligentPointer@VCThing@@@@@std@@..`, the tool then keeps the line). This kit builds after C_NCURE_8, which cures 006c3e80: on that base the line STAYS. Measure again there.

## C_WSCRIPT_1
No line of a list is needed: no name, no table line, no move. **Five faults of texts**, which its first build of 17:22 found while this ran (the same five came out of the check here; cures stand in swarm/state/C_WSCRIPT_1.md and wait for a yes): 0093e870 0093edb0 009407e0 00943aa0 lose section alignment 16, which the 0xCC bytes before them in Fable.exe prove (no size_stretch.tsv line is right for them); 004e1d20 has `// Flags: /Gr` against a catalog without a flag.

## C_NCURE_17
Nothing needed; built.

## C_NTEXT_8   (passes with these lines)

### Faults
1. **005d92d0 `CTCInventoryItem::GetEngineGraphic` gets section alignment 1 through `#pragma optimize("s", on)` in line 10; HEAD has 16.** leafeq refuses it ("alignment differs only, but is not an improvement"), the build puts the row back. FableWin.pdb has alignment 16 for the function (size_stretch.py table), so a line in size_stretch.tsv would be wrong: the size mode may not reach the own function.
2. 0048c740 and 004a88f0 (homes outside the kit) get their PDB name as the only name, but the catalog still has a stand-in: they end as catalog_standin and not as agree_pdb. Better than another move line: the catalog names.

ORACLE_EDITS.tsv:

```
0048c740	name	_global::IsThingAlive_0048c740	IS_THING_ALIVE<CIntelligentPointer<CThingPlayerCreature> >
004a88f0	name	_global::IsThingAlive_ptr_004a88f0	IS_THING_ALIVE<CThingAICreature*>
```

### Lines

**EXPECTED_ADD.tsv** (measured with the two catalog names; 110 addresses move; whole file ready: `lanes/ahead/final/C_NTEXT_8/EXPECTED_ADD.tsv`). Against the present file of the input:

```
OUT    00515ad0	split_pdb_multi	agree_pdb
OUT    005ba146	split_unknown	agree_descriptive
CHANGE 00594706	standin	agree_descriptive   ->   00594706	split_unknown	agree_descriptive
CHANGE 0059aef9	split_unknown	agree_descriptive   ->   0059aef9	agree_std	agree_descriptive
CHANGE 00655c55	split_unknown	agree_descriptive   ->   00655c55	agree_std	agree_descriptive
CHANGE 006611f7	split_unknown	agree_descriptive   ->   006611f7	agree_std	agree_descriptive
ADD    00440260	split_unknown	agree_std
ADD    0044a140	split_fixable	agree_pdb
ADD    00462e78	split_fixable	agree_pdb
ADD    00476e3e	split_unknown	agree_std
ADD    00487bd0	split_fixable	agree_pdb
ADD    00497460	split_unknown	agree_std
ADD    00497570	split_fixable	agree_pdb
ADD    0049ddd0	split_fixable	agree_pdb
ADD    0049dec0	split_fixable	agree_pdb
ADD    004a9cb0	split_unknown	agree_std
ADD    004ae2f0	standin	agree_unverified
ADD    00514230	split_unknown	agree_std
ADD    00515bc0	split_unknown	agree_std
ADD    0051d0a0	split_unknown	agree_std
ADD    00547790	split_unknown	agree_std
ADD    0055bb40	split_unknown	agree_pdb
ADD    00568440	split_unknown	agree_std
ADD    00578c50	split_unknown	agree_std
ADD    00578cf7	split_unknown	agree_std
ADD    0057f188	split_unknown	agree_std
ADD    0059269b	split_unknown	agree_std
ADD    00593924	split_unknown	agree_std
ADD    00593e3e	split_unknown	agree_std
ADD    005946b2	split_unknown	agree_std
ADD    005c12fa	split_unknown	agree_std
ADD    005d8626	split_unknown	agree_std
ADD    005eda50	split_fixable	agree_pdb
ADD    005f9c4f	split_unknown	agree_std
ADD    006243d0	split_unknown	agree_std
ADD    009b1870	split_unknown	agree_std
```
Reasons. CHANGE: first column (a). OUT 005ba146: the caller 005bb4e6 was left out of the kit and binds the old name, two names stay. OUT 00515ad0: 0051cdf0 still calls `??0?$CArray@VCMapInfo@@@@QAE@I@Z`. ADD 004ae2f0: untouched; its name `_Forward` was shared with 0051d2d0, which gets its real name, so the mark "shared name" ends (not covered by a standing answer). The other ADD lines are right predictions of the builder tool and stand in EXPECTED_MOVES.tsv anyway; they need no line of their own.

Out of EXPECTED_MOVES.tsv after the build (b), wrong predictions of the tool:

```
0059ac9f	agree_descriptive	agree_std
00655516	agree_descriptive	agree_std
0066124b	agree_descriptive	agree_std
00661287	agree_descriptive	agree_std
```

TWONAME, names really differ (ask), 1 pair:

```
TWO C_NTEXT_8 005ba146 home in the kit ??$__uninitialized_copy@PAW4EClothingSuitPart@@PAW41@@std@@YIPAW4EClothingSuitPart@@PAW41@00ABU__false_type@0@@Z | other: [('?__uninitialized_copy@@YIPAUSValue04@@PBU1@0PAU1@ABU__false_type@@@Z', ['005bb4e6'])]
```

## C_NTEXT_2 (93 rows, input of 14:22)

### Faults
1. No stop: 005f7dd4 lost its flags line (HEAD `// Flags: /Gr`, catalog /Gr); the builder tool puts it in, better in the source.

src/005f7dd4.cpp, new second line:

```
// Flags: /Gr
```
2. **Three homes of the kit get their real name while callers outside, which fitted at HEAD, keep the old one: a link would break, and step 3b stops.** 006aeb60 <- 0094c900 (and 0095f9a0 until C_NMIX_17 has landed); 006b6180 <- 006b6560 (left out of this kit, text in nt2/later); 0070d030 <- 0070d390 (C_NHARD_9 / C_NHARD_2 of the other machine). namepairs.py looks at callers in the kit only and cannot see it (rule 08:56 asks for it). 0094c900 stands in no kit: its local class only needs the PDB signature `bool IsRegionFollower(const CThing*) const`; it should join. For the other two the kit that cures the caller has to follow at once. If the three pairs are allowed for now:

RESIDUAL_ADD.txt (new file in in/KIT):

```
?IsRegionFollower@CTCRegionFollower@@QAE_NPAVCThing@@@Z	the table line at 0x006AEB60 stays: the landed row 0x0094C900 outside the kit still calls the function by this name
??4CThemeChannel@@QAEAAU0@ABU0@@Z	the table line at 0x006B6180 stays: the landed row 0x006B6560 outside the kit still calls the function by this name
?Update@CAnimSet@@QAEXABUCAnimSetUpdateInfo@@@Z	the table line at 0x0070D030 stays: the landed row 0x0070D390 outside the kit still calls the function by this name
```

### Lines

**EXPECTED_ADD.tsv** (measured with 1 and 2; 90 addresses move; whole file ready: `lanes/ahead/final/C_NTEXT_2/EXPECTED_ADD.tsv`). Against the present file of the input:

```
OUT    006aeb60	split_fixable	agree_pdb
OUT    006b6180	split_fixable	agree_pdb
OUT    0070d030	split_fixable	agree_pdb
CHANGE 00616870	standin	agree_pdb   ->   00616870	generated_linkonly	agree_pdb
CHANGE 006409a0	split_unknown	agree_pdb   ->   006409a0	split_fixable	agree_pdb
CHANGE 0072dd10	standin	agree_pdb   ->   0072dd10	agree_unverified	agree_pdb
ADD    0058119b	split_unknown	agree_std
ADD    0059256c	split_fixable	agree_pdb
ADD    00593375	split_unknown	agree_std
ADD    00594821	split_unknown	agree_std
ADD    005f7f89	split_unknown	agree_std
ADD    005f9d4e	split_unknown	agree_std
ADD    005f9da3	split_unknown	agree_std
ADD    005fb140	split_fixable	agree_pdb
ADD    00615420	split_unknown	agree_std
ADD    006ba420	split_fixable	agree_pdb
ADD    006eae20	split_fixable	agree_pdb
ADD    00721060	split_unknown	agree_std
ADD    007280c0	split_fixable	agree_pdb
ADD    00738980	split_fixable	agree_pdb
ADD    00747b80	split_fixable	agree_pdb
```
Reasons. OUT: fault 2 (they stay split_fixable; the line comes back for each caller that is cured). CHANGE: first column (a). The ADD lines are right predictions of the builder tool, no line of their own needed.

TWONAME, names really differ (ask), 3 pairs:

```
TWO C_NTEXT_2 006aeb60 home in the kit ?IsRegionFollower@CTCRegionFollower@@QBE_NPBVCThing@@@Z | other: [('?IsRegionFollower@CTCRegionFollower@@QAE_NPAVCThing@@@Z', ['0095f9a0'])]
TWO C_NTEXT_2 006b6180 home in the kit ??4CThemeChannel@CIDrawEnvironmentParams@@QAEAAU01@ABU01@@Z | other: [('??4CThemeChannel@@QAEAAU0@ABU0@@Z', ['006b6560'])]
TWO C_NTEXT_2 0070d030 home in the kit ?Update@CAnimSet@@AAEXABVCAnimateThingUpdate@@@Z | other: [('?Update@CAnimSet@@QAEXABUCAnimSetUpdateInfo@@@Z', ['0070d390'])]
```

## C_NMIX_24

### Faults
1. **00ae81f0 has a new line `// Flags: /Gr` that the catalog does not have and that the trial did not compile with (x24/flags.tsv: /O2 /Oy): the build puts the row back.** The line goes. No stop, but better in the sources: twelve rows whose flags CATALOG_EDITS.tsv changes have no `// Flags:` line; the builder tool would put it in.

second or third line of src/00ae3920.cpp:

```
// Flags: /Gr
```

new line behind // Leaf: of src/00f3b970 00f3ba70 00f3cf50 00f3d200 00f3d830 00f3d980 00f3ea50 00f3f3a0 00f3f5a0 00f3f820 00f3f890 .cpp:

```
// Flags: /Gr /GS /d2inlT70
```
2. These eleven texts are HEAD's letter for letter now, which stops the edit step (apsrc.py); with the new line they differ.
3. **HAND.tsv: the old own names of 008686e0 008687a0 00868a80 lack the ?A0x number of HEAD's census name.** The builder compares the string exactly, takes the line for a call and not for the own name, and step 2b stops (LEAF_MISMATCH). With the bare `?A0x@` in the new names the tracker also counts one name as two: 0085afd0 would end as agree_unverified although all three PDBs have `??RCThingFilter_IsValidCombatSpline@?A0x..@@QBE_NABVCThing@@@Z` (raw search). So the full number (c) in HAND and in the Leaf line of the five rows; numbers of the trial objects, the built ones decide:

HAND.tsv, the five lines whole:

```
0085afd0	??RCThingFilter_IsValidCombatSpline@@QBE_NPAVCThing@@@Z	??RCThingFilter_IsValidCombatSpline@?A0x8cea7942@@QBE_NABVCThing@@@Z	0085afd0
0085b0d0	??$GetAllThings@VCThing@@V?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@VCUnprovenThingFilter_0085afd0@@@CThingSearchToolsMethods@@QAEXABVCUnprovenThingFilter_0085afd0@@AAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z	??$GetAllThings@VCThing@@V?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@VCThingFilter_IsValidCombatSpline@?A0x262ebfc6@@@CThingSearchTools@@QBEXABVCThingFilter_IsValidCombatSpline@?A0x262ebfc6@@AAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z	0085b0d0
008686e0	?GetArmourThresholdValueFromArmourWeights@?A0x03ad5185@@YIMW4EDamageAttribute@@ABV?$multimap@V?$CDefPointer@$$CBVCArmourDef@@@@MV?$CCompareDefPointer@$$CBVCArmourDef@@M@@@std@@M@Z	?GetArmourThresholdValueFromArmourWeights@?A0x4a7dcd1e@@YIMW4EDamageAttribute@@ABV?$multimap@V?$CDefPointer@$$CBVCArmourDef@@@@MV?$CCompareDefPointer@$$CBVCArmourDef@@M@@V?$allocator@U?$pair@$$CBV?$CDefPointer@$$CBVCArmourDef@@@@M@std@@@std@@@std@@M@Z	008686e0
008687a0	?GetArmourResponseDamageAttributeDamageMultiplier@?A0x54bf11c4@@YI_NW4EDamageAttribute@@ABV?$multimap@V?$CDefPointer@$$CBVCArmourDef@@@@MV?$CCompareDefPointer@$$CBVCArmourDef@@M@@@std@@MAAM@Z	?GetArmourResponseDamageAttributeDamageMultiplier@?A0x7298e993@@YI_NW4EDamageAttribute@@ABV?$multimap@V?$CDefPointer@$$CBVCArmourDef@@@@MV?$CCompareDefPointer@$$CBVCArmourDef@@M@@V?$allocator@U?$pair@$$CBV?$CDefPointer@$$CBVCArmourDef@@@@M@std@@@std@@@std@@MAAM@Z	008687a0
00868a80	?GetArmourResponseAugmentationDamageMultiplier@?A0xf17b0cca@@YI_NW4EObjectAugmentationType@@ABV?$multimap@V?$CDefPointer@$$CBVCArmourDef@@@@MV?$CCompareDefPointer@$$CBVCArmourDef@@M@@@std@@MAAM@Z	?GetArmourResponseAugmentationDamageMultiplier@?A0x579cbfb6@@YI_NW4EObjectAugmentationType@@ABV?$multimap@V?$CDefPointer@$$CBVCArmourDef@@@@MV?$CCompareDefPointer@$$CBVCArmourDef@@M@@V?$allocator@U?$pair@$$CBV?$CDefPointer@$$CBVCArmourDef@@@@M@std@@@std@@@std@@MAAM@Z	00868a80
```
4. **Step 3d stops: 009afb90 and 00ae2e20 (outside) define `??$fill_n@PAKIK@std@@YIPAKPAKIABK@Z`,** the old name of 0043e060, which becomes fill_n<float*> and has no other address. Cure: a line in NOHOME_BOOK.tsv, if both copies have the bytes of 0x0043E060 (not checked: no objects of the two rows here; step 3d grades it).

NOHOME_BOOK.tsv (header `symbol shape source note`):

```
??$fill_n@PAKIK@std@@YIPAKPAKIABK@Z	addr:0043e060	C_NMIX_24	fill_n over unsigned long: 0x009AFB90 and 0x00AE2E20 write out a copy; the landed function 0x0043E060 is the float instance of the same template
```
5. **009b4a20 becomes `CArray<unsigned short>::push_back`, but eight landed rows outside define the vector form** `?push_back@?$vector@GV?$allocator@G@std@@@std@@QAEXABG@Z` (009af7a0 00b6edf0 00be3970 00be42d0 00be4660 00be4fe0 00f3bdd0 00f3c990). The tool keeps the table line, step 3b stops. The pair is one function of the same source (CArray over vector); if it is allowed:

RESIDUAL_ADD.txt (new file in in/KIT):

```
?push_back@?$vector@GV?$allocator@G@std@@@std@@QAEXABG@Z	the table line at 0x009B4A20 stays: the landed rows 0x009AF7A0 0x00B6EDF0 0x00BE3970 0x00BE42D0 0x00BE4660 0x00BE4FE0 0x00F3BDD0 0x00F3C990 outside the kit still define copies under this name
```
Also open, stops nothing: `?SetStockState@CTCShop@@QAEXJ@Z` stays bound at 00773c00, because 007751a0 (C_NCURE_7) calls it so; the coordinator wanted the J form out of the table (12:09): that is possible only with 007751a0.
6. **00717f90 `CIntelligentPointer<CThingObject>::CIntelligentPointer()` gets section alignment 1** through the size mode at the end of the file (line 9; the own function is a template). 0xCC stands directly before it in Fable.exe and FableWin.pdb has 16: alignment 16 is proven, the build puts the row back, no list line is right. Same cause and same cure as in C_WSCRIPT_1 (engine/CIntelligentPointer_SizeDeletingDtor.h, no mode at the end).

### Lines

**EXPECTED_ADD.tsv** (measured with 1, 3 and 5; 43 addresses move; whole file ready: `lanes/ahead/final/C_NMIX_24/EXPECTED_ADD.tsv`). Against the present file of the input:

```
OUT    00773c00	split_fixable	agree_pdb
OUT    009b4a20	split_fixable	agree_pdb
CHANGE 006f9640	split_unknown	agree_pdb   ->   006f9640	split_fixable	agree_pdb
CHANGE 008e1150	split_unknown	agree_pdb   ->   008e1150	split_fixable	agree_pdb
ADD    006f90d0	split_fixable	agree_pdb
ADD    006f96c0	split_fixable	agree_pdb
ADD    007653b0	split_unknown	agree_std
ADD    00856780	split_fixable	agree_pdb
ADD    0085ae20	split_unknown	agree_std
ADD    0085afd0	split_unknown	agree_pdb
ADD    0085b0d0	split_fixable	agree_pdb
ADD    0085b720	split_fixable	agree_pdb
ADD    008648a0	split_fixable	agree_pdb
ADD    008686e0	split_fixable	agree_pdb
ADD    008687a0	split_fixable	agree_pdb
ADD    00868a80	split_fixable	agree_pdb
ADD    00a4eae0	split_fixable	agree_pdb
ADD    00ae83d0	split_fixable	agree_std
ADD    00b54100	split_fixable	agree_pdb
ADD    00b54210	split_fixable	agree_pdb
```
Reasons. OUT 00773c00 009b4a20: two names stay (above). CHANGE: first column (a). ADD to agree_pdb: whole name in the PDBs, only the ?A0x number differs (e).

TWONAME: all seven pairs differ in the ?A0x number only once fault 3 is cured, but for the old names of 008686e0 008687a0 00868a80; lines as the input stands now:

```
TWO C_NMIX_24 00856780 home outside ?IsValidStrikeEventName@?A0x4a7cbaaa@@YI_NABVCCharString@@AA_N111@Z | other: [('?IsValidStrikeEventName@?A0x5d98601f@@YI_NABVCCharString@@AA_N111@Z', ['00859a70']), ('?IsValidStrikeEventName@?A0xfcab76fa@@YI_NABVCCharString@@AA_N111@Z', ['0085b720'])]
TWO C_NMIX_24 0085afd0 home in the kit ??RCThingFilter_IsValidCombatSpline@?A0x@@QBE_NABVCThing@@@Z | other: [('??RCThingFilter_IsValidCombatSpline@?A0x262ebfc6@@QBE_NABVCThing@@@Z', ['0085b0d0'])]
TWO C_NMIX_24 0085b0d0 home in the kit ??$GetAllThings@VCThing@@V?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@VCThingFilter_IsValidCombatSpline@?A0x@@@CThingSearchTools@@QBEXABVCThingFilter_IsValidCombatSpline@?A0x@@AAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z | other: [('??$GetAllThings@VCThing@@V?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@VCThingFilter_IsValidCombatSpline@?A0x28f5a065@@@CThingSearchTools@@QBEXABVCThingFilter_IsValidCombatSpline@?A0x28f5a065@@AAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z', ['00859ef0'])]
TWO C_NMIX_24 0085b720 home outside ??RCGetMatchingStrikeEndEventName@?A0xaa87b4cc@@QAEXAAU?$pair@VCCharString@@M@std@@@Z | other: [('??RCGetMatchingStrikeEndEventName@?A0x5d98601f@@QAEXAAU?$pair@VCCharString@@M@std@@@Z', ['00859a70']), ('??RCGetMatchingStrikeEndEventName@?A0xab89cd4d@@QAEXAAU?$pair@VCCharString@@M@std@@@Z', ['0085b840'])]
TWO C_NMIX_24 008686e0 home outside ?GetArmourThresholdValueFromArmourWeights@?A0x43f12ea4@@YIMW4EDamageAttribute@@ABV?$multimap@V?$CDefPointer@$$CBVCArmourDef@@@@MV?$CCompareDefPointer@$$CBVCArmourDef@@M@@@std@@M@Z | other: [('?GetArmourThresholdValueFromArmourWeights@?A0x@@YIMW4EDamageAttribute@@ABV?$multimap@V?$CDefPointer@$$CBVCArmourDef@@@@MV?$CCompareDefPointer@$$CBVCArmourDef@@M@@V?$allocator@U?$pair@$$CBV?$CDefPointer@$$CBVCArmourDef@@@@M@std@@@std@@@std@@M@Z', ['008686e0']), ('?GetArmourThresholdValueFromArmourWeights@?A0xeb01399c@@YIMW4EDamageAttribute@@ABV?$multimap@V?$CDefPointer@$$CBVCArmourDef@@@@MV?$CCompareDefPointer@$$CBVCArmourDef@@M@@V?$allocator@U?$pair@$$CBV?$CDefPointer@$$CBVCArmourDef@@@@M@std@@@std@@@std@@M@Z', ['00869020'])]
TWO C_NMIX_24 008687a0 home outside ?GetArmourResponseDamageAttributeDamageMultiplier@?A0x28838ded@@YI_NW4EDamageAttribute@@ABV?$multimap@V?$CDefPointer@$$CBVCArmourDef@@@@MV?$CCompareDefPointer@$$CBVCArmourDef@@M@@@std@@MAAM@Z | other: [('?GetArmourResponseDamageAttributeDamageMultiplier@?A0x@@YI_NW4EDamageAttribute@@ABV?$multimap@V?$CDefPointer@$$CBVCArmourDef@@@@MV?$CCompareDefPointer@$$CBVCArmourDef@@M@@V?$allocator@U?$pair@$$CBV?$CDefPointer@$$CBVCArmourDef@@@@M@std@@@std@@@std@@MAAM@Z', ['008687a0']), ('?GetArmourResponseDamageAttributeDamageMultiplier@?A0xeb01399c@@YI_NW4EDamageAttribute@@ABV?$multimap@V?$CDefPointer@$$CBVCArmourDef@@@@MV?$CCompareDefPointer@$$CBVCArmourDef@@M@@V?$allocator@U?$pair@$$CBV?$CDefPointer@$$CBVCArmourDef@@@@M@std@@@std@@@std@@MAAM@Z', ['00869020'])]
TWO C_NMIX_24 00868a80 home outside ?GetArmourResponseAugmentationDamageMultiplier@?A0xf58656f3@@YI_NW4EObjectAugmentationType@@ABV?$multimap@V?$CDefPointer@$$CBVCArmourDef@@@@MV?$CCompareDefPointer@$$CBVCArmourDef@@M@@@std@@MAAM@Z | other: [('?GetArmourResponseAugmentationDamageMultiplier@?A0x@@YI_NW4EObjectAugmentationType@@ABV?$multimap@V?$CDefPointer@$$CBVCArmourDef@@@@MV?$CCompareDefPointer@$$CBVCArmourDef@@M@@V?$allocator@U?$pair@$$CBV?$CDefPointer@$$CBVCArmourDef@@@@M@std@@@std@@@std@@MAAM@Z', ['00868a80']), ('?GetArmourResponseAugmentationDamageMultiplier@?A0xeb01399c@@YI_NW4EObjectAugmentationType@@ABV?$multimap@V?$CDefPointer@$$CBVCArmourDef@@@@MV?$CCompareDefPointer@$$CBVCArmourDef@@M@@V?$allocator@U?$pair@$$CBV?$CDefPointer@$$CBVCArmourDef@@@@M@std@@@std@@@std@@MAAM@Z', ['00869020'])]
```

## C_NSOUND_2 (input of about 15:50; waits for C_NHEAD_3 and C_NTEXT_10: measure again there)

### Faults
1. No stop, the builder tool puts the line in: eleven texts have no `// Flags:` line although the catalog has /EHsc. 00c16900 00c169d0 00c16b10 lost HEAD's line `// Flags: /O2 /Oy /W3 /EHsc`; 00c354a0 00c48220 00c48300 00c483a0 00c48430 00c484b0 00c48560 00c485e0 had none, but their Module changes.

new line behind // Leaf: in the eleven sources:

```
// Flags: /EHsc
```
2. **HAND.tsv binds `__ehhandler$..` names (45 lines) to addresses of 0x0121xxxx.** The compiler's handler names then come into reloc_bindings.tsv: 20 addresses appear as new and unverified. In landed kits (C_NHEAD_3) such a line has `-` in the last column. Cure: column 4 of these 45 lines becomes `-` (whole file: `lanes/ahead/fixin/C_NSOUND_2/HAND.tsv`).
3. **Five names without a descriptive line** (they would end as agree_unverified). Proposal, wording to be read by the coordinator:

DESCRIPTIVE.tsv:

```
add	00c167b0	??0?$PKCAutoDeleteArray@G@@QAE@XZ	style	libpk, no PDB or RTTI for the class; the constructor of the class template PKCAutoDeleteArray for unsigned short (libpk/PKCAutoDeleteArray.h, named by the trace texts of its members 0x00C169D0 and 0x00C16B10)
add	00c16970	??4PKCWideString@@QAEAAV0@PBG@Z	style	libpk, no PDB or RTTI for the class; assignment from a text; the landed row has this name; libpk/PKCWideString.h
add	00c2d520	?FindQuietestInstance@CInstanceManager@@QAEPAVCInstance@@XZ	style	libpk, no PDB or RTTI for the class; the landed row has this name; member of CInstanceManager (libpk/CInstanceManager.h), called by 0x00C2D5E0
add	00c48db0	??1?$PKCStaticQueue@USDecoderMessage@@@@QAE@XZ	style	libpk, no PDB or RTTI for the class; destructor of the class template PKCStaticQueue (libpk/PKCStaticQueue.h) for the message of the decoder; called by 0x00C48220
add	00c48f80	??0?$PKCStaticQueue@USDecoderMessage@@@@QAE@J@Z	style	libpk, no PDB or RTTI for the class; constructor of the class template PKCStaticQueue (libpk/PKCStaticQueue.h) for the message of the decoder; called by 0x00C485E0
```

### Lines

**EXPECTED_ADD.tsv** (measured with 1 to 3; 76 addresses move; whole file ready: `lanes/ahead/final/C_NSOUND_2/EXPECTED_ADD.tsv`). Against the present file of the input:

```
OUT    00c16950	split_unknown	agree_descriptive
OUT    00c354a0	split_unknown	agree_descriptive
CHANGE 00c48de0	standin	agree_descriptive   ->   00c48de0	generated_linkonly	agree_descriptive
CHANGE 00c48df0	standin	agree_descriptive   ->   00c48df0	generated_linkonly	agree_descriptive
ADD    00c167b0	split_unknown	agree_descriptive
ADD    00c16970	split_unknown	agree_descriptive
ADD    00c25b10	standin	agree_descriptive
ADD    00c2d520	split_unknown	agree_descriptive
ADD    00c35510	split_unknown	agree_descriptive
ADD    00c355e0	standin	agree_descriptive
ADD    00c48db0	split_unknown	agree_descriptive
ADD    00c48f80	split_unknown	agree_descriptive
ADD    01211d00	standin	agree_std
ADD    01211d20	standin	agree_std
ADD    01211d40	standin	agree_std
ADD    01211d52	standin	agree_std
ADD    01213262	standin	agree_std
ADD    0121326d	standin	agree_std
ADD    012143d5	standin	agree_std
ADD    012143e7	standin	agree_std
ADD    012143f2	standin	agree_std
ADD    012157f0	standin	agree_std
ADD    01215810	standin	agree_std
ADD    01215818	standin	agree_std
ADD    01215820	standin	agree_std
ADD    01215943	standin	agree_std
ADD    0121594e	standin	agree_std
ADD    01215972	standin	agree_std
ADD    01215984	standin	agree_std
ADD    01215996	standin	agree_std
ADD    012159a8	standin	agree_std
ADD    012159ba	standin	agree_std
ADD    012159cc	standin	agree_std
ADD    01215a30	agree_unverified	agree_std
ADD    0128f604	split_unknown	agree_std
ADD    012b1eb8	split_unknown	agree_std
```
Reasons. OUT 00c354a0: 00c259c0 (C_NMIX_21) binds `?Dtor_00c354a0@T@@QAEXXZ`. OUT 00c16950: at least eight landed rows define `??4CIntelligentPointer@@QAEAAU0@ABU0@@Z`. CHANGE: first column (a). ADD 0121xxxx to agree_std: unwind rows that carry their parent's name. 0128f604 012b1eb8: `__real@40490fdb` and `__real@c0490fdb` instead of `_kPi`, `_kMinusPi` (rows 00c25ea0 00c3a7d0 00c45940). The rest: names with a descriptive line of the kit. None is covered by a standing answer but the CHANGE lines.

TWONAME, names really differ (ask), 3 pairs; the one at 00c628a0 fits once C_NHEAD_3 stands in the base, the one at 00c4bb00 follows its unwind rows:

```
TWO C_NSOUND_2 00c354a0 home in the kit ??1PKCThreadManager@@QAE@XZ | other: [('?Dtor_00c354a0@T@@QAEXXZ', ['00c259c0'])]
TWO C_NSOUND_2 00c4bb00 home in the kit ??1?$PKCStaticQueue@K@@QAE@XZ | other: [('??1PKCReadRequestQueue@@QAE@XZ', ['01215db0'])]
TWO C_NSOUND_2 00c628a0 home outside ?ForwardToMemberVirtualIfSet_00c628a0@CAIBrain@@QAEHXZ | other: [('?GetLength@CPKDecompressedStream@@QAEJXZ', ['00c47f10', '01215910', '01215918', '01215920', '0121592b'])]
```

## C_NSOUND_3 (waits for C_NSOUND_2; measured WITHOUT it, so the list is a first draft)

### Faults
1. **SELF_ADD.tsv stops step 3c ("one name, one address").** Its three unwind marks give the name of 00c16f00 three more addresses. The builder tool takes SELF_MULTI_OK.tsv from in/KIT. The chain of lane 4 also does not carry SELF_ADD.tsv into the built kit (lane 3 has the step in nh3/chain_hdr.sh, line 8): without it the marks do not land.

SELF_MULTI_OK.tsv (new file in in/KIT):

```
symbol	address	reason
?ReadDeferredBank@@YGXPAVCLoadLog@@PAXPAVCStreamSoundBank@@PBUSBankRequest@@@Z	01211de8	PLAN5 section 0.4: an unwind row is graded inside its parent object and carries the parent symbol. Parent 0x00C16F00.
?ReadDeferredBank@@YGXPAVCLoadLog@@PAXPAVCStreamSoundBank@@PBUSBankRequest@@@Z	01211df3	PLAN5 section 0.4: an unwind row is graded inside its parent object and carries the parent symbol. Parent 0x00C16F00.
?ReadDeferredBank@@YGXPAVCLoadLog@@PAXPAVCStreamSoundBank@@PBUSBankRequest@@@Z	01211dfe	PLAN5 section 0.4: an unwind row is graded inside its parent object and carries the parent symbol. Parent 0x00C16F00.
```
2. **41 `__ehhandler$..` lines of HAND.tsv with an address:** as C_NSOUND_2, fault 2 (`lanes/ahead/fixin/C_NSOUND_3/HAND.tsv`).
3. **Two tests are HEAD's text letter for letter** (00c088d0, 00c2cad0): the edit step (apsrc.py) stops; they go out of in/tests.
4. **There is no EXPECTED_ADD.tsv at all, and 16 names have no descriptive line** (they end as agree_unverified; for each a line is needed, or a short word that it stays open): 00c10cd0 ?AssignPendingItems@CSoundEventManager@@QAEXXZ, 00c13620 ?Get@?$PKCFrallocStatic@UCSoundEvent@@@@QAEPAUCSoundEvent@@K@Z, 00c1b9a0 ?SetDefaultRange@@YGXMM@Z, 00c20840 ?IsActive@CSoundEvent@@QBEJXZ, 00c2d160 ?StartIdleInstances@CInstanceManager@@QAE_NXZ, 00c2d210 ?FadeOutAll@CInstanceManager@@QAEXM@Z, 00c2d420 ?GetCurrentInfo@CInstanceManager@@QAEHPAJ00@Z, 00c2d840 ?GetBytesPerSecond@CAudioFormat@@QAEMXZ, 00c3b900 ??0SWaveEntry@@QAE@PAX@Z, 00c8a7e0 @ov_clear@4, 00c8a950 @ov_seekable@4, 00c8bab0 @ov_info@8, 00c8bae0 @ov_comment@8, 00c8cae0 @ov_open_callbacks@16, 0139c974 ?g_falloffExponent@@3MA, 0143baf8 ?g_SoundSystemActive@@3_NA.

### Lines

**EXPECTED_ADD.tsv** (first draft without C_NSOUND_2, measured with 1 and 2; 108 addresses move; whole file ready: `lanes/ahead/final/C_NSOUND_3/EXPECTED_ADD.tsv`). Against the present file of the input:

```
ADD    00c08a80	split_unknown	agree_descriptive
ADD    00c08ae0	agree_unverified	agree_descriptive
ADD    00c091f0	agree_unverified	agree_descriptive
ADD    00c0e7e0	split_unknown	agree_descriptive
ADD    00c0e870	split_unknown	agree_descriptive
ADD    00c10cd0	split_unknown	agree_unverified
ADD    00c11cb0	agree_unverified	agree_descriptive
ADD    00c12270	split_unknown	agree_descriptive
ADD    00c12300	agree_unverified	agree_descriptive
ADD    00c12720	agree_unverified	agree_descriptive
ADD    00c12880	agree_unverified	agree_descriptive
ADD    00c12cd0	split_unknown	agree_descriptive
ADD    00c13620	split_unknown	agree_unverified
ADD    00c14d80	split_unknown	agree_descriptive
ADD    00c14dd0	split_unknown	agree_descriptive
ADD    00c15aa0	standin	agree_descriptive
ADD    00c15b00	split_unknown	agree_descriptive
ADD    00c15c00	split_unknown	agree_descriptive
ADD    00c16c10	split_unknown	agree_descriptive
ADD    00c1a510	agree_unverified	agree_descriptive
ADD    00c1ac40	split_unknown	agree_descriptive
ADD    00c1b200	split_unknown	agree_descriptive
ADD    00c1b250	split_unknown	agree_descriptive
ADD    00c1b470	split_unknown	agree_descriptive
ADD    00c1b720	standin	agree_descriptive
ADD    00c1b950	split_unknown	agree_descriptive
ADD    00c1b9a0	split_unknown	agree_unverified
ADD    00c1bd80	split_unknown	agree_descriptive
ADD    00c1ea80	split_unknown	agree_descriptive
ADD    00c20840	split_unknown	agree_unverified
ADD    00c25c60	split_unknown	agree_descriptive
ADD    00c26090	split_unknown	agree_descriptive
ADD    00c262e0	split_unknown	agree_descriptive
ADD    00c26390	split_unknown	agree_descriptive
ADD    00c26410	agree_unverified	agree_descriptive
ADD    00c26480	agree_unverified	agree_descriptive
ADD    00c265b0	split_unknown	agree_descriptive
ADD    00c267e0	agree_unverified	agree_descriptive
ADD    00c271f0	agree_unverified	agree_descriptive
ADD    00c2bca0	split_unknown	agree_descriptive
ADD    00c2d160	split_unknown	agree_unverified
ADD    00c2d210	split_unknown	agree_unverified
ADD    00c2d2d0	split_unknown	agree_descriptive
ADD    00c2d420	split_unknown	agree_unverified
ADD    00c2d7b0	split_unknown	agree_descriptive
ADD    00c2d840	split_unknown	agree_unverified
ADD    00c2d8e0	split_unknown	agree_descriptive
ADD    00c2d900	split_unknown	agree_descriptive
ADD    00c2d910	split_unknown	agree_descriptive
ADD    00c312c0	split_unknown	agree_descriptive
ADD    00c33400	split_unknown	agree_descriptive
ADD    00c351b0	split_unknown	agree_descriptive
ADD    00c356f0	split_unknown	agree_descriptive
ADD    00c35770	split_unknown	agree_descriptive
ADD    00c3b900	split_unknown	agree_unverified
ADD    00c43e20	split_unknown	agree_descriptive
ADD    00c4b300	split_unknown	agree_descriptive
ADD    00c88780	split_unknown	agree_descriptive
ADD    00c8a7e0	split_unknown	agree_unverified
ADD    00c8a950	split_unknown	agree_unverified
ADD    00c8bab0	split_unknown	agree_unverified
ADD    00c8bae0	split_unknown	agree_unverified
ADD    00c8cae0	split_unknown	agree_unverified
ADD    01210a36	standin	agree_std
ADD    01210a48	agree_unverified	agree_std
ADD    01210b48	agree_unverified	agree_std
ADD    0121101c	agree_unverified	agree_std
ADD    01211031	agree_unverified	agree_std
ADD    012116b3	standin	agree_std
ADD    012116c5	agree_unverified	agree_std
ADD    01211731	agree_unverified	agree_std
ADD    0121175d	agree_unverified	agree_std
ADD    01211781	agree_unverified	agree_std
ADD    012119d3	agree_unverified	agree_std
ADD    012119e5	standin	agree_std
ADD    01211bd0	standin	agree_std
ADD    01211be2	standin	agree_std
ADD    01211c06	agree_unverified	agree_std
ADD    01211d70	agree_unverified	agree_std
ADD    01211d89	agree_unverified	agree_std
ADD    01212313	agree_unverified	agree_std
ADD    0121231b	agree_unverified	agree_std
ADD    01212323	agree_unverified	agree_std
ADD    0121232b	agree_unverified	agree_std
ADD    01212333	agree_unverified	agree_std
ADD    0121238e	agree_unverified	agree_std
ADD    01212396	agree_unverified	agree_std
ADD    012123a1	agree_unverified	agree_std
ADD    012123a9	agree_unverified	agree_std
ADD    012123b4	agree_unverified	agree_std
ADD    012123bf	agree_unverified	agree_std
ADD    01213280	agree_unverified	agree_std
ADD    01213288	agree_unverified	agree_std
ADD    012133c0	agree_unverified	agree_std
ADD    012137ed	agree_unverified	agree_std
ADD    01214090	standin	agree_std
ADD    0121409b	standin	agree_std
ADD    01215dd8	agree_unverified	agree_std
ADD    01215de3	agree_unverified	agree_std
ADD    01215dee	agree_unverified	agree_std
ADD    01215df6	agree_unverified	agree_std
ADD    01215dfe	agree_unverified	agree_std
ADD    01215e06	agree_unverified	agree_std
ADD    0121685d	agree_unverified	agree_std
ADD    01216865	agree_unverified	agree_std
ADD    012b4018	agree_unverified	agree_descriptive
ADD    0139c974	split_unknown	agree_unverified
ADD    0143baf8	split_unknown	agree_unverified
```

TWONAME, names really differ (ask), 2 pairs (00c17400 is a joined thin row of 00c17640):

```
TWO C_NSOUND_3 00c17740 home in the kit ?GetChecked@?$PKCAutoDelete@UCBankData@@@@QAEPAUCBankData@@XZ | other: [('?GetChecked@CBankDataOwner@@QAEPAUCBankData@@XZ', ['00c17400'])]
TWO C_NSOUND_3 00c21e20 home outside ?FindInChildThenSelf@CLookupOwner_00c21e20@@QAEPAUCObject@@J@Z | other: [('?Find@CObservable@@QAEPAUCObserver@@PAX@Z', ['00c113b0']), ('?Find@CObservable_00c114b0@@QAEPAUCObserver_00c114b0@@PAX@Z', ['00c114b0']), ('?Find@CObservable_00c11650@@QAEPAUCObserver_00c11650@@PAX@Z', ['00c11650']), ('?Find@CObservable_00c11c00@@QAEPAUCObserver_00c11c00@@PAX@Z', ['00c11c00']), ('?Find@CSoundEventSet@@QAEPAUCObserver@@PAX@Z', ['00c115d0']), ('?FindInChildThenSelf@CSoundEventSet@@QAEPAUCSoundEvent@@J@Z', ['00c11330', '00c11520', '01211506'])]
```

## Proof of the rows, read ahead from the trial objects

Own function of every row, HEAD's trial object against the kit's: size, section flags, all bytes with the numbers in the address fields. Equal rows prove in the builder tool as long as their names stand in HAND.tsv, which was compared too (0 names change without a HAND line, but for 006637d0). The rows that differ were given to leafeq.py with the pairs of HAND.tsv. FAIL: 00404a90 00405350 (C_NMIX_17), 0093e870 0093edb0 009407e0 00943aa0 (C_WSCRIPT_1), 005d92d0 (C_NTEXT_8), 00717f90 (C_NMIX_24). PASS (alignment gets better): 004d97ce 0057a5a5 0053c7d9 0065d795.

```
C_NMIX_11 compared 48 differ [('004d97ce', 'flags')] not compared []
C_NTEXT_7 compared 38 differ [] not compared []
C_NMIX_17 compared 57 differ [('00404a90', 'bytes'), ('00405350', 'bytes')] not compared ['012167d0']
C_NCURE_6 compared 77 differ [] not compared []
C_NENGINE_1 compared 105 differ [] not compared []
C_NTEXT_1 compared 111 differ [('0057a5a5', 'flags')] not compared []
C_WSCRIPT_1 compared 93 differ [('0053c7d9', 'flags'), ('0093e870', 'flags'), ('0093edb0', 'flags'), ('009407e0', 'flags'), ('00943aa0', 'flags')] not compared []
C_NTEXT_8 compared 116 differ [('005d92d0', 'flags')] not compared []
C_NTEXT_2 compared 93 differ [] not compared []
C_NMIX_24 compared 77 differ [('0065d795', 'flags'), ('00717f90', 'flags')] not compared []
C_NSOUND_2 compared 76 differ [] not compared []
C_NSOUND_3 compared 64 differ [] not compared []
```

## Not checked ahead

- Step 6b on the real base (it compiles), class tables (step 6), the link steps, the tests: only the kits' own trial results exist. 6b clashes of C_NENGINE_1 go when C_NCURE_6 and C_NCURE_8 have landed (state file).
- Step 3d was read from the newest symbol-cache entries, not compiled; names of unnamed namespaces and string literals are left out there.
- Rows that join because a changed header gives them another text (only include-only rows were followed).
- 006637d0 0073d250 and the unwind rows could not be measured for the MAY report under their HEAD name (templates, unnamed namespace or funclets: they need no line).
- C_NSOUND_2 and C_NSOUND_3 were changed by other agents while this ran.

## Class tables (gate step 6) and deleting destructors, checked ahead (18:03, HEAD c42e13ad79)

vtgate2.py and vtbetter.py as they stand, on the trial objects (HEAD's and the kit's) that hold a `??_7`, with the kit's names from its own texts and HAND.tsv. No build. Per kit: rows with tables / stops.

| kit | rows | stops | remark |
|---|---|---|---|
| C_NMIX_17 | 17 | 0 | home 0066126b, see below |
| C_NTEXT_8 | 15 | 0 | 004dcedd needs the verdict of the outside emitter 004db4d7 (measured: OK) |
| C_NCURE_6 | 23 | 0 measured | 006604eb: outside emitter 00a01b10 NOT checked (no object) |
| C_NENGINE_1 | 9 | 0 measured | 0065b854: 6 of 7 outside emitters OK, 0065e17c NOT checked (no object) |
| C_NTEXT_1 | 16 | 0 | |
| C_NTEXT_2 | 1 | 0 | |
| C_NMIX_24 | 7 | 0 | |
| C_NSOUND_2 | 10 | 2 on today's HEAD | 00c4bb00 00c4be80: slot homes 00c4beb0 00c4bb20 00c4bc00 00c4bc10 get their names from C_NTEXT_10, which must land first; with those names PASS (lane 4's vt6b.sh, not run again by me) |
| C_NSOUND_3 | 9 | 0 | |
| C_WCURE_16 | 78 | 0 | 12 rows wrong as at HEAD: slot 0 of CScriptGameResourceObjectMovieBase, copy of ??_G differs from 006e7bd0 |

Slots compared one by one with HEAD's object: every changed slot names the function that Fable.exe's table holds there, C_NSOUND_2's two rows excepted. No slot fell back to a base's function.

Deleting destructors whose home has another name at HEAD:

| kit, row | home | name at HEAD | PDB name | what changes |
|---|---|---|---|---|
| C_NMIX_17, 0065b598 | 0066126b | ?CTCVillage_ScalarDeletingDestructor@@YIPAXPAXHI@Z | ??_GCTCVillage@@UAEPAXI@Z (??_E alias in Ego_r and FableWin, ??_G in Ego_d) | more than the name: free function becomes a thin row of 0065b598's file (pattern 006dfb40). The kit's copy is equal in 28 bytes and both targets. Coordinator decides |
| C_NCURE_6, 005ec8a0 | 005eda30 | ?CTCTavernGame_scalar_deleting_destructor@@YIPAXPAVCTCTavernGame@@HI@Z | ??_GCTCTavernGame@@UAEPAXI@Z | nothing: C_NTEXT_8 renames it |
| none (leaves C_NTEXT_8 with VT_GONE; row 004db4d7) | 004dcec1 | ?CTCLightningOrb_ScalarDeletingDestructor@@YIPAXPAXHI@Z | not looked up | for a later kit |

Both joinable cases stand the same way at HEAD and give a HOME_NAME line only, no stop of the gate. Non-virtual `??_G..QAEPAXI` copies without any home (pairs, vectors, records) have no address to compare; not judged. Limit: kit names were laid over HEAD's tables; the gate's own run after the build decides.

## Gate step 6b, checked ahead (20:55, tree of HEAD d505ab0245)

kit/strongdef_check.py unchanged, in an own tree of HEAD with the kit's texts and headers laid in, on the trial objects and with HEAD's objects of the rows. "On" = the same with the texts, objects and names of the kits it waits for laid in below.

| kit | CLASH lines on HEAD | with the kits before it |
|---|---|---|
| C_NMIX_17 | 0 (62 objects, those of 20:31) | |
| C_NTEXT_8 | 0 | |
| C_NCURE_6 | 0, see note | |
| C_NTEXT_2 | 0 | |
| C_NENGINE_1 | 9 | 1 on C_NCURE_6 |
| C_NTEXT_1 | 3 | 2 on C_NTEXT_2 + C_NCURE_6 |
| C_NMIX_24 | 2 | 0 on C_NCURE_6 + C_NENGINE_1 |
| C_WCURE_16 | 0 | |
| C_NSOUND_2 | 0 | C_NTEXT_10 not laid in (no input here) |
| C_NSOUND_3 | not measurable alone: cl does not end on 00c17640 with its headers without C_NSOUND_2's | 0 on C_NSOUND_2 |

All clashes: both sides pick-any (selection 2), bytes differ, the landed copy is used by code of its own object. No strong side anywhere.

| kit | home (bytes) | landed row (bytes) | name | cure |
|---|---|---|---|---|
| C_NENGINE_1 | 005f847f (71) | 005f64dd (74) | __copy, CDefPointer<CHeroAbilityDef const> | C_NCURE_6 first |
| C_NENGINE_1 | 005f9f37 (35) | 005f4b30, 005f64dd (30) | vector<same>::_M_clear | C_NCURE_6 first |
| C_NENGINE_1 | 005f9f5a (177) | 005f64dd (178) | vector<same>::operator= | C_NCURE_6 first |
| C_NENGINE_1 | 005fa10a (176) | 005f4b30, 005f64dd (178) | vector<same>::_M_insert_overflow | C_NCURE_6 first |
| C_NENGINE_1 | 005fa3a5 (56) | 005f4b30, 005f64dd (55) | vector<same>::push_back | C_NCURE_6 first |
| C_NENGINE_1 | 0070b240 (218) | 0070b1c0 (231) | vector<CEngineTextureDecal>::_M_insert_overflow | OPEN: C_NCURE_8 first, or 0070b1c0 joins (texts in ne1/later), or 0070b240 leaves |
| C_NTEXT_1 | 0048bc40 (36) | 00659800 (25) | CThing::IsIncludedInThingScans | C_NCURE_6 first |
| C_NTEXT_1 | 0040e1e0 (39) | 0047f58b, 00597228 (39, other bytes and targets) | CPersistContext::GetDefaultVal<CCharString> | OPEN: new texts of the two rows first (C_NCURE_8, _2, _18 by the coordinator's order; which one holds them not found here), else 0040e1e0 leaves |
| C_NMIX_24 | 0065f317 (33) | 0065b854 (43) | list<CIntelligentPointer<CThingBuilding>>::_M_create_node | C_NENGINE_1 first |
| C_NMIX_24 | 0065fcca (37) | 0065b854 (38) | list<same>::insert | C_NENGINE_1 first |

Note on C_NCURE_6: the lane's sd6b.py printed five pairs (005e9760/005e5f30, 00618be0/006096e0, 00627400/00627be0 00628000, 006604eb/006c1e70), because it gives every row a self line. The kit builder writes one only for a row with a HAND line of its own name or a line at HEAD (looked at in the built kits C_NTEXT_7, C_NHEAD_3, C_WSCRIPT_1, C_NCURE_17, C_NSTL_1). Without these lines the official step does not read the five pairs: that is no cure, the copies still differ as before. If the built kit's SELF_SYMBOLS.tsv has a line for one of 005e9760 00618be0 00627400 006604eb, the pair stops.

Limits: catalog flags of HEAD for outside rows; a change of a kit text after this time is not covered.
