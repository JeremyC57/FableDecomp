# KITS2: kits for PART2 (names from 006d7080 up)

Base: HEAD 052447ab6e. Order: names that several rows define strongly or that nothing defines first (order 1), then wrong bodies (order 2). The recipe file of a row is `<folder>/<address>.cpp`. The tests under rebuild/tests that hold a copy of a row text must be respelt with the row. Hashes `?A0x...` in PLAN2.tsv are those of the trial objects; compare them blanked. One line per name: PLAN2.tsv.

## O2_1 (order 1): player targeting shuffle, hit locations, ally filter, combo sounds

Names closed (12): 006d7640 0076d4f0 007ea960 008028d0 00807320 00807520 00809f30 0080af70 00815f00 008175d0 00818240 00818b00
Rows to edit (31):

- <plans>/src2 [sheet HEAP_THING]: 00805fe0 00806910 00806990 00807520 008081b0 00808230 00808950 00809650 00809700 00809f30 0080a240 0080af70
- <lane>/src [sheet THINGSHUFFLE]: 00807320 0080b4f0
- <lane>/src [sheet HITLOC_SORT]: 00817950 008182e0 008183e0 00818c20
- <plans>/src2 [sheet HITLOC_SORT]: 00817540
- <lane>/src [sheet HITLOC_BEST]: 008168b0 008169b0
- <lane>/recipes_draft [sheet targeting]: 007f59c0 008026a0
- <lane>/recipes [sheet targeting]: 007f98e0 008039a0
- no text change, rebuild only [sheet TARGETRANGE]: 00802d10
- <lane>/src [sheet ISANALLY_FILTER]: 006a7a40
- <lane>/src [sheet COMBOSOUND]: 006d75c0
- <plans>/src2 [sheet COMBOSOUND]: 006d7640 006d7f20 006d80e0

Headers: rebuild/include/engine/NPlayerTargeting.h line 10 (inside FABLE_RETAIL_TARGET_RANGE_COMPONENT_MAP_PASS30): put the declaration in `namespace { }`; only 00802d10 defines the macro at HEAD. No new macro.
Checked: every edited row compiled alone (HEAD b8ea67a34e to 052447ab6e): MATCH / RELOCATION_MATCH; every binder in the kit names the home right.
Risks: 00809650 and 00818240 families have anonymous-namespace names: hashes differ per row, that is expected. 00802d10 keeps the differing copies it has at HEAD (CDefPointer release and destructor, PeekTC): list them as HEAD debt. 007f59c0, 007f98e0 and 008026a0 only land together (virtual OnInitialActivate).

## O2_2 (order 1): melee ability vectors, animation sets, alert search, enemy lists, morph copies

Names closed (12): 006fcf90 0071f5e0 00737cf0 00738810 00738c20 00744d00 00746260 0076d5d0 0086d530 0086d570 0086d5a0 008f4990
Rows to edit (24):

- <lane>/recipes [sheet CTCCOMBAT_2]: 007366c0 00738720 00738810 00738c20
- <lane>/src [sheet ACTIONANIMSET]: 00693250 008f4aa0 008f4b00
- <lane>/src [sheet ANIMEVENTS]: 006f9f90
- <lane>/recipes [sheet ANIMEVENTS]: 006fd170
- <plans>/src2 [sheet FINDRECENT_ALERT]: 00744d00
- <lane>/src [sheet FINDRECENT_ALERT]: 00746260 0090f110
- <lane>/src [sheet ENEMYLIST]: 00655c13 00655f8b 0065617d 0076d6f0
- <lane>/src [sheet ENEMYLIST]: 0076d1b0
- <plans>/src2 [sheet ENEMYLIST]: 0076cc00
- <lane>/src [sheet SORT_TEXTURELAYER]: 0071f5e0
- <lane>/recipes [sheet SORT_TEXTURELAYER]: 00720cb0
- <lane>/src [sheet COPY_INSTANCES]: 0086d5a0
- <lane>/src [sheet BODYPARTMESH]: 0086d530 0086e4b0
- <plans>/src2 [sheet BODYPARTMESH]: 0086ea80

Headers: none
Order: READY TO BUILD (2026-12-23). 24 rows, 15 names of the list and 00744d00 (own name wrong: its landed caller and two PDBs say CTCPerceiveThing::ReactToAlerts). No header edit. 007366c0 00738720 00738810 00738c20 in one go; 0065617d 00655f8b 00655c13 0076d6f0 before 0076d1b0 0076cc00; 0086d530 0086d5a0 0086ea80 with 0086e4b0. Lines: O2_2_lines.tsv (selves, 31 respelt calls with target, sources, tests, expected tracker moves; no new descriptive line is needed). Tests: all 24 landed tests pass unchanged with the new objects (alone and linked); many hold a copy of the old text, so a respelt test is optional. No landed source or test includes a source of the kit.
Checked: every edited row compiled alone (HEAD b8ea67a34e to 052447ab6e): MATCH / RELOCATION_MATCH; every binder in the kit names the home right.
Risks: Copies: every other landed definer of a new self is equal (00737cf0: 00736590; 00738c20: 00736590 00736640 00739bc0; 0086d530: 0086e1c0) except 0076d270, which stays OUT: its copies of 00655c13 (_M_create_node, 58 bytes, speed mode) and 0065617d (push_back, 73 bytes) stand in it at HEAD under the same names, nothing in the object refers to them, the homes come first in the catalog; __forceinline does not remove them (tried). Two lines for DIFFCOPY_OK.txt. 0086ea80 comes IN: at HEAD it holds a used differing stand-in body of 0086e4b0; the new text (src2/0086ea80.cpp) has no differing copy left. 0076d850 keeps the old name of 0076d6f0 as its own self (nobody refers to it). 0071edd0 (__copy_backward, called by 00720cb0) is in A kit NE3: 00720cb0 binds the right name by the table until then. Leave 00721360 and 0065a852 for later (each binds one old name).

## O2_2W (order 1): CTCCombat::SetCombatType unit and the melee definition getters (WAITS for A kit GEN5, which holds 007355f0)

Names closed (3): 00737f80 00737ff0 00739bc0
Rows to edit (13):

- <lane>/recipes [sheet CTCCOMBAT_1]: 007380d0 007381f0 007382b0 00738370
- <plans>/src2 [sheet CTCCOMBAT_1]: 007355f0 (SR14 unit text merged with the landed text) 00734320 (one more opt-in) 00739030 (thin row of 00734320) 00739140 (thin row of 00734320) 00739250 (thin row of 00734320) 00739360 (thin row of 00734320)
- <plans>/src2 [sheet CTCCOMBAT_2]: 007363a0 (thin row)
- <lane>/recipes [sheet CTCCOMBAT_2]: 00737f80 00737ff0

Headers: none
Order: READY TO BUILD (2026-12-23). 13 rows, 3 names. No header edit. Tests: all 13 landed tests pass unchanged. No landed source or test includes a source of the kit, apart from the thin rows. Units: 007355f0 (merged with the landed GEN5 text) with thin row 007363a0 (`// Flags: /Gr`); 00734320 with thin rows 00739030 00739140 00739250 00739360; the four GetSubDef homes 007380d0 007381f0 007382b0 00738370; 00737f80 00737ff0. Lines: O2_2W_lines.tsv.
Checked: 8 of 13 rows graded in single compiles; the others are marked: not compiled, trial with its result, or no draft.
Risks: Land it after O2_2 (007366c0 of that kit brings the equal copy of 00737f80). Copies: 00734320 emits equal copies of the four GetSubDef homes; 00736640 and the new 007366c0 equal copies of 00737f80; 00736590 00736640 equal copies of 00739bc0. No differing copy left. The text of 007355f0 was merged at HEAD 893975767e: diff it against the landed text once more before the build.

## O2_3A (order 2): conversation find, combo and wound members, combat ring getter, combat manager sequence lists

Names closed (10): 006d7080 006e66e0 006e67a0 006e8520 006f0250 006f0e10 006f0ef0 006f42e0 007572d0 00757340
Rows to edit (29):

- <lane>/recipes [sheet CONVERSATION]: 006c3c30 007aa6b0 008cbb90 008e6940 008f2580
- <lane>/recipes [sheet CONVERSATION]: 006e5790 006e58a0 006e67a0
- <plans>/src2 [sheet COMBO]: 006d7080 (thin row)
- <lane>/recipes [sheet COMBO]: 006d7120
- <lane>/recipes_draft [sheet CWOUND]: 00757440 00757760
- <lane>/recipes [sheet CWOUND]: 00757570
- <lane>/thin [sheet CWOUND]: 007572d0 (thin row) 00757340 (thin row)
- <lane>/homes [sheet RING]: 006e8520
- <lane>/recipes [sheet RING]: 006e89b0 006e94d0 006f2c00 006f2de0
- <plans>/src2 [sheet RING]: 006e93c0
- <lane>/recipes [sheet COMBATMANAGER]: 006ec4f0 006ed270
- <lane>/try [sheet COMBATMANAGER]: 006f0e10 006f0ef0
- <plans>/src2 [sheet COMBATMANAGER]: 006eda80 006edc50 006e8c30
- <lane>/recipes [sheet RING]: 006ea770

Headers: none
Order: READY TO BUILD (2026-12-23). 29 rows, 10 names. No header edit. Units: 006d7120 with thin row 006d7080; 00757570 with thin rows 007572d0 00757340; 006ed270 006eda80 006edc50 006ec4f0 006e8c30 together (private names of CCombatManager). Lines: O2_3A_lines.tsv. Tests: all 29 landed tests pass unchanged (alone and linked). No landed source or test includes a source of the kit.
Checked: every edited row compiled alone (HEAD b8ea67a34e to 052447ab6e): MATCH / RELOCATION_MATCH; every binder in the kit names the home right.
Risks: Copies: 006e8850 holds an equal copy of 006e8520 (59 bytes); no differing copy of any landed home in the kit objects. 006f0250 keeps its own name (11 outside pick-any copies, untouched by this kit). HEAD debt that stays as it is: GetRingRadius (006e89b0 006e94d0 006f2c00 006f2de0) and GetAttackerProngVector (006e89b0 006e94d0) are defined strongly in more than one row; `inline` keeps 006f2c00 006f2de0 but breaks 006e89b0 (350v344) and 006e94d0 (434v426). The kit adds none.

## O2_3B (order 2): handle pool access, wide string data, definition getters by index

Names closed (4): 0078b230 0079bd80 0083cfa0 00a02170
Rows to edit (19):

- <lane>/src [sheet PRIVATE_MEMBERS]: 00825440 008f60c0 00a028b0 00a62e40
- <plans>/src2 [sheet PRIVATE_MEMBERS]: 00a02140 (thin row) 00a02170 (thin row) 00a02220 00a03180
- <lane>/recipes [sheet GETDEF_CTHINGSHOTDEF]: 0078b230 008c0900 008f3100
- <plans>/src2 [sheet GETDEF_CTHINGSHOTDEF]: 007bd2d1 007c0e80
- <lane>/drafts [sheet GETDEF_CTHINGSWITCHDEF]: 0083c1e0
- <lane>/recipes [sheet GETDEF_CTHINGSWITCHDEF]: 0083cc10 0083cfa0
- <lane>/recipes [sheet GETDEF_CBRAINDEF]: 0079acc0 00833a70
- <lane>/drafts [sheet GETDEF_CBRAINDEF]: 00833a10

Headers: none
Order: Taken by B7 as B_GETDEF_2 (14 rows); the wide string rows are the kit WIDESTR. Text of the first plan: 21 rows, 5 names. A has confirmed tier 1 for 007bd2d1 (2026-12-23): the kit stays complete. No header edit. Tests: all 21 landed tests pass unchanged. Units: 0099c120 with thin row 0099b9a0 (`// Flags: /Gr`): one file in retail, both PDBs list operator+=(wchar_t), operator+(const CWideString&, wchar_t), AllocStringData and MakeOwnCopyOfData in lib_wide_string.obj (ghidra_out/egor_obj_functions.tsv 58426 58428 58437 58446, fablewin_obj_functions.tsv 163276 163287 163293 163302), and operator+ matches only with those bodies in view (measured by NF220: 184 v 177 bytes without); 00a02140 00a02170 are thin rows of landed 00a02df0 (not edited). Lines: O2_3B_lines.tsv. No landed source or test includes a source of the kit.
Checked: every edited row compiled alone (HEAD b8ea67a34e to 052447ab6e): MATCH / RELOCATION_MATCH; every binder in the kit names the home right.
Risks: Copies: equal in every outside definer: 0078b230 (007bd527 007c0ad0 0087f3a0 008c64f0 008c6860 008f3310 008f3630), 0079bd80 (008338d0 008bc1a0), 00833a10 (00834530), 0099b3c0 (0099b560 0099c1e0), 00a02140 and 00a02170 (00a01f50 00a02020 00a02730 00a02df0). 007bd2d1 and 007c0e80 held used differing copies of 0078b230 and 0099c120 strong differing copies of 0099b3c0 0099b560 0099b9a0: all equal now. 00a02220 00a03180 emitted the old public name of 00a02140: private now, no orphan. README line for 007bd2d1: "Row-end `#pragma optimize("", on)`, scaffolding under R-NF409-2; no CompilerFlags. With and without it the leaf and everything spelled out in the row are equal. GetDef<CThingShotDef> 98 -> 108 bytes (101 at HEAD), equal to its home 0x0078B230 (tier: bound address). Seven inline helpers of CDefPointer<const CThingShotDef / const CDefClassBase> change; nothing in the object refers to them, and each is byte- and reloc-identical to the copies in the landed 0x007C0AD0 0x008F3310 0x008F3630 (no optimize pragma, no CompilerFlags): tier 1. Not every emitter was compiled (about 1,000 for CDefPointer<const CDefClassBase>): 0x005C6B26 (size mode) and, for ~CDefPointer<const CThingShotDef> and its Release, 0x0078B070 have other unused copies at HEAD. The landed sibling 0x007BD527 ends with the same pragma." HEAD debt that stays: 00825440 is strong and 008203a0 holds an equal pick-any copy.

## O2_4A (order 1): animation event pair vectors

Names closed (5): 006fb830 006fb8a0 006fbae0 006fbc50 006fc6a0
Rows to edit (27):

- <lane>/src [sheet ANIMPAIR]: 006fb830 006fb8a0 006fbc50
- <plans>/src2 [sheet ANIMPAIR]: 006fbae0 006fbb30 006fc6a0 006fc2d0 006fc7a0 006fc620 006fd0b0 006fd330 006fcd90 006fb5c0 006fafe0 006fc950 006fb8f0 006fbbd0 006fbee0 006fbfd0 006fc070 006fcb30 006fcb90 006fcea0 006fd1e0 006fc3e0
- <plans>/src2 [sheet VECOVF_MEMBERS]: 006fcf40 006fa3f0

Headers: engine/CSmallVector.h: one add-only opt-in FABLE_RETAIL_CSMALLVECTOR_PUSH_BACK, patch in <plans>/src2/O2_4A_header.patch.
Order: READY TO BUILD (2026-12-23). 27 rows, 5 names. Header patch first (changed 2026-12-23: 006fa3f0 now stands on engine/NAnimationEvents_CManager.h, CSmallVector.h and CVectorMap.h; its local models are gone). No unit: every row has its own text. lmpre: 0 new models. Lines: O2_4A_lines.tsv. Tests: all 27 landed tests pass unchanged (alone and linked).
Checked: every edited row compiled alone (HEAD b8ea67a34e to 052447ab6e): MATCH / RELOCATION_MATCH; every binder in the kit names the home right.
Risks: Element: std::pair<unsigned long, CSmallVector<NAnimationEvents::CEvent, 32> >; Copy and Allocate of the small vector are protected (both PDBs), so the ten rows that call or define Copy change only `protected:` in their model. Copies: 006fa4e0 (006fbc50 006fb8a0) and 006fd400 (006fb8a0, the deleting destructor 006fd330) are equal; 006fc7a0 006fc2d0 006fc3e0 006fc950 held differing copies and are rewritten here. 006fa3f0 shows the shared noinline LowerBound body, equal to its home 006faf20. Retired names: 30 checked; one stays bound outside: 006fb960 binds ?Copy@CSmallVector_CEvent_32@@QAEXABU1@@Z at 006fb5c0 (its own private spelling), so keep that reloc_bindings line, only its witness 006fbc50 goes. HEAD debt that stays: an unused differing copy of the small vector destructor (0066c000) in 006fb8f0 006fbfd0 006fc070 006fcea0; the names of 006fb960 006fb9c0 006fbd60 (own namespaces); 006fce50 and 006fd380 bind 006fcb30 and 006fd1e0 by private names.

## O2_4B (order 1): combat ring and prong vectors, augmentation particles, fire point

Names closed (6): 006f3260 006f40a0 006f44e0 00721f70 007ca250 0095d4c0
Rows to edit (16):

- <plans>/src2 [sheet COMBATRING]: 006f44e0 006f4750 006f4930 006f48a0 0095d310 006f4d00
- <plans>/src2 [sheet OVF_PRONG]: 006f3260 006eb8a0
- <plans>/src2 [sheet FIREPT]: 0095d4c0 0095d590 (thin row)
- <plans>/src2 [sheet VECOVF_MEMBERS]: 007ca350
- <plans>/src2 [sheet tattoo]: 00721f70 00768210
- no text change, rebuild only [sheet COMBATRING]: 0076ba70 (text unchanged, includes an edited row) 0076bac0 (text unchanged, includes an edited row)
- <plans>/src2 [sheet PRONG]: 006f40f0

Headers: engine/CDefendingCombatantInfo.h: one add-only opt-in FABLE_RETAIL_CCOMBATRING_DEBUGPRONGVECTORS, text in <plans>/src2/O2_4_header.txt.
Order: READY TO BUILD (2026-12-23). 19 rows, 8 names (006f40a0 and 007ca250 without an edit), claimed. Header line first. lmpre: 0 stops, one REVIEW (std::vector in 00721f70). Units: 0095d4c0 with thin row 0095d590; 00768210 with the landed thin rows 0076ba70 0076bac0 (text unchanged, recompile and compare them). Lines: O2_4B_lines.tsv. Tests: 18 landed tests pass unchanged; 007ca350 needs the new text in src2t (its landed test used the stand-in growth body of the old source).
Checked: 14 of 16 rows graded in single compiles; the others are marked: not compiled, trial with its result, or no draft.
Risks: Copies: equal in every outside definer: 0076bd70 0076bdd0 in 007676a0, 007ca250 and the push_back 007ca350 in 007c99f0, 00721f70 in 0071de20. 006f4d00 is in the kit only for its used copy of ~CDefendingCombatantInfo (137 against 132 bytes): one opt-in line makes it equal to 006f48a0. 006f4a00 keeps an unused 8-byte stand-in of the same destructor, as at HEAD. 007677e0: the two explicit specialisations of __destroy_aux are gone (2026-12-23): `extern template` of the two instances gives the same match; the object no longer emits a copy of 0076bd70 or 0076bdd0, and its only differing copies are those of HEAD. 00721f70 and 00768210 write the body of push_back into the back inserter: a call would leave an unused copy that differs from the size-mode home 005b3325; for that reason 00721f70 keeps its local vector (the lmpre REVIEW line). Retired names: 14 checked, none bound outside. HEAD debt that stays: ~CDefPointer<CDefClassBase> and Release (unused) and _M_increment (used) in 007677e0; __destroy_aux<CDefPointer<const CThingBaseDef>*> (005b26e9, used) in 00768210 and its thin rows; 006ec7d0 binds 006f4930 by a private name.

## O2_5A (order 1): environment theme stacks, rough area filter

Names closed (9): 00885ca0 00885dd0 00888ee0 00889010 00889230 00889300 008893d0 008895f0 008e60d0
Rows to edit (19):

- <lane>/src [sheet THEMESTACK]: 00889300 006b6710
- <plans>/src2 [sheet THEMESTACK]: 008893d0 00889da0 006689e0 006fe5b0 00877eb0 00877f40
- <plans>/src2 [sheet THEMEWEIGHT]: 00885ca0 00885dd0 00885e60 00885d90 008890f0 00889440
- <plans>/src2 [sheet THEMEWEIGHT_ASSIGN]: 00888ee0 00889650 008895f0
- <plans>/src2 [sheet ROUGHAREA_BIND3]: 008e60d0 008e57d0

Headers: engine/CThingFilter_OverlappingSphere.h: one add-only opt-in FABLE_RETAIL_CTHINGFILTER_OVERLAPPINGSPHERE_FORCEINLINE, patch in <plans>/src2/O2_5A_header.patch. engine/CEnvironmentThemePriorityStackEntry.h: one add-only opt-in FABLE_RETAIL_CENVIRONMENTTHEMEPRIORITYSTACKENTRY_THEMEWEIGHT_ACCESS (access of the private CThemeWeight), patch in O2_5A_header2.patch.
Order: READY TO BUILD (2026-12-23). 19 rows, 9 names (00889010 and 00889230 without an edit), claimed. Both header patches first (add-only). lmpre: 0 new models (six rows now include the shared CEnvironmentThemePriorityStackEntry.h). No unit. 008e60d0 008e57d0 006689e0 006fe5b0 00877eb0 00877f40 are B7's drafts of B_CALLTARGETS_2, all regraded here. Lines: O2_5A_lines.tsv. Tests: all 19 landed tests pass unchanged (alone and linked).
Checked: every edited row compiled alone (HEAD b8ea67a34e to 052447ab6e): MATCH / RELOCATION_MATCH; every binder in the kit names the home right.
Risks: 006689e0 goes strong to pick-any; its new copy in 008e60d0 is equal (112 bytes; the HEAD copy there has 109), the 11 other copies outside are equal. selpick over the kit: 6 names lose a strong definition, 12 outside objects read, 0 stop. No used differing copy in any new object. 008e60d0 had the private name ?GetAllThingsInRoughArea@CThingSearchTools_Calls@@..., which stays the self name of 007fdb10 (own row, not touched; it is not bound to 008e60d0 there). Retired names: 23 checked, none bound outside. Other copies: 006b6e10 00886d70 00889010 00889b20 equal. Not ours, HEAD debt: 0075bc40 holds a strong differing copy of 00436ac0.

## O2_5B (order 1): combat events: GetEvent of the hit events

Names closed (4): 008d4a90 008d4b50 008d4c10 008d4e30
Rows to edit (7):

- <plans>/src2 [sheet GETEVENT_2]: 008d4a90 008d1330 (thin row) 008d4b50 008d4c10 (thin row) 008d1440 (thin row) 008d4e30 008d17b0 (thin row)

Headers: engine/NEntityEvents_CEventHitBy.h and engine/NEntityEvents_CEventHitThing.h: one add-only opt-in each, text in <lane>/header.txt.
Order: READY TO BUILD (2026-12-23). 7 rows, 4 names, claimed. Header text first (two add-only opt-ins). Units: 008d4a90 with thin row 008d1330; 008d4b50 with 008d4c10 and 008d1440; 008d4e30 with 008d17b0: build each owner before its thin rows. Lines: O2_5B_lines.tsv. Tests: all 7 landed tests pass unchanged.
Checked: every edited row compiled alone (HEAD b8ea67a34e to 052447ab6e): MATCH / RELOCATION_MATCH; every binder in the kit names the home right.
Risks: No differing copy and no outside definer; lmpre 0 new models; retired names: 8 checked, none bound outside; selpick: 1 name loses a strong definition, 0 stop. The kit is small: it can be built in one run with O2_5A.

## WIDESTR (order 1): wide string: text accessors, data block, append and concatenation

Names closed (1): 0099b3c0
Rows to edit (10):

- <plans>/src2 [sheet PRIVATE_MEMBERS]: 0099af00 0099af10 0099cc40 0099b6b0 0099b940 0099b9a0 0099be70 0099bf30 0099bff0 0099c120

Headers: none
Order: READY TO BUILD (2026-12-23). 10 rows, 1 name of the list (0099b3c0 AllocStringData, no edit there). No header edit. No unit; 0099b9a0 and 0099c120 have `// Flags: /Gr`. lmpre: 0 new models. Drafts: 0099af00 0099af10 0099cc40 new, the seven others are the drafts of B7. Lines: WIDESTR_lines.tsv. Tests: eight landed tests pass unchanged; 0099af00 and 0099af10 need the new texts in src2t (the landed ones define the stand-in g_FableEmptyWideString_0129A8E0, the new sources use the literal L"").
Checked: every edited row compiled alone (HEAD b8ea67a34e to 052447ab6e): MATCH / RELOCATION_MATCH; every binder in the kit names the home right.
Risks: 0099af00 0099af10 0099cc40 go strong to pick-any: every outside copy equal (0099c1e0 0099b8d0 0099b2c0 0099af70 0099af20 0099b3c0 0099b560). selpick: 11 names lose a strong definition, 16 outside objects read, 0 stop, 3 LOOK, all unused copies of HEAD: GetAsCharArray in 0099af70 and 0099af20 (same 15 bytes, the empty text by its stand-in symbol) and UnassignString in 0047a9f0 (62 v 59). Retired names: none. Callers with private names stay as they are: 009a64b0 (0099af00), 00a0b6e0 00a3e4b0 00a3e800 (0099af10), 00406f70 (0099bff0), 0099cc80 (0099c550).

## O2_6A (order 1): definition manager: sub-definition vectors, sorts, range destroy, array trims

Names closed (8): 009b18e0 009b1a30 009b4430 009b4b80 009b4f30 009b71b0 009b8070 009b84c0
Rows to edit (21):

- <plans>/src2 [sheet CHECKDEPS_009b71b0]: 009b71b0 009b05f0 009b7ca0 009b83b0 00ae2d90 00ae3c30 009b7b10 009b8ef0 009b5a20
- <plans>/src2 [sheet DESTROY_PAIR_2]: 009b8070 009b02e0
- <plans>/src2 [sheet SUBDEFINFO_SORT]: 009b2cb0 009b6830 009b84c0 009b0200
- <plans>/src2 [sheet COPYFILL]: 009b4650 009b1a30
- <plans>/src2 [sheet CARRAY_TRIM]: 009b4430 009b6eb0 009ae5f0 00a39a00

Headers: none
Order: READY TO BUILD (2026-12-23). 21 rows; 9 addresses of OPEN.tsv have one name after the kit (the 8 below and 00a39610). No header edit, no unit. All drafts in src2 match. lmpre: OK, REVIEW lines only: 009b6eb0 and 00a39a00 keep a local STL model (tag structs, vector) because with stlport/fable_containers.h they leave a USED differing copy (range insert 465 v 507 in 009b6eb0, 00a39610 in 00a39a00); 00ae2d90 keeps its local allocator. The nested class of 009b6eb0 is the shared engine/CDefinitionManager.h. Tests: all 21 landed tests PASS on the new sources, none is new. Lines: O2_6A_lines.tsv.
Checked: every edited row compiled alone (HEAD b8ea67a34e to 052447ab6e): MATCH / RELOCATION_MATCH; every binder in the kit names the home right.
Risks: B6 took out 00a39a00, 00ae3c30 (with 009b05f0 009b7ca0 009b83b0 00ae2d90) and 009b7b10: 00a39a00 gains used copies of 009b3100 and 00a39460 and changes its copy of 00a39590 (131 to 153), 00ae3c30 changes 00a71550 (225 to 210) and 00a96f00 (292 to 305), 009b7b10 changes 009b5fb0 (39 to 77) and splits 009b54e0. Names 00a39610 and 009b71b0 wait. selpick: 5 names lose a strong definition, 0 outside objects, 0 STOP, 0 LOOK. 21 names retired, none bound or defined outside.

## O2_6B (order 1): definition getters, text entry vector, symbol search, back inserter

Names closed (6): 00751190 007719c0 0098ba10 009ca4c0 009e6a70 009e9900
Rows to edit (15):

- <lane>/src [sheet GETDEF_COPINIONSOURCEDEF]: 007719c0
- <plans>/src2 [sheet GETDEF_COPINIONSOURCEDEF]: 007713c0 009e9760 00a5b650 009c82c0
- <plans>/src2 [sheet GETSUBDEF_CEXPLOSIONDEF]: 00750be0 0080c3c0
- <plans>/src2 [sheet TEXTENTRY_VEC]: 009ca4c0 009cb1f0
- <plans>/src2 [sheet FIND_SYMBOL]: 009e6a70 009e7380
- <plans>/src2 [sheet BACKINS]: 009e9900 009e99c0
- <plans>/src2 [sheet HDR_COUNTED]: 0098ba10 0098b860

Headers: engine/CAFile.h (FABLE_RETAIL_CAFILE_DEFAULT_CTOR_FORCEINLINE) and engine/CDefPointer.h (size bodies for CExplosionDef): add-only opt-ins, off by default, no line moved; texts in <plans>/src2/O2_6B_header.txt.
Order: READY TO BUILD AFTER B_SOUND_GETDEF_1 (B7, contains K3_4) HAS LANDED: 0098b860 starts from the text of that row (<lane>/p9_b7), src2/0098b860.cpp is that text with `virtual ~CShaderResource()` and `_body[0x38]`; compare with the landed text and carry only these two changes. The other 14 rows do not depend on it. 15 rows; 6 addresses of OPEN.tsv have one name after the kit. All drafts match. lmpre: OK, two REVIEW lines: CTextEntry in 009cb1f0 (also in engine/NGameText_CDataBank.h, kept local: the element is only copied) and CPred_HasGroupName in 009e6a70 (PDB name, no shared header). Tests: all 15 landed tests PASS on the new sources. Lines: O2_6B_lines.tsv.
Checked: every edited row compiled alone (HEAD b8ea67a34e to 052447ab6e): MATCH / RELOCATION_MATCH; every binder in the kit names the home right.
Risks: selpick: 6 names lose a strong definition, 8 outside objects, 8 STOP, all for ONE name: ?Compare@@YIJPBD0@Z, a stand-in body that HEAD's 009e6a70 defines strong and the new text does not need. Read by hand: 7 of the 8 (00f058d0 00d91320 004af610 0076df90 00e3ac70 00dcdf60 004b9250) define it strong themselves with the same 40 bytes as the one that goes, so the link still takes that body; 004636cf has an own pick-any copy of 37 bytes, as today. Not a change. 00a5b650 keeps two unused differing copies of HEAD (ReleaseData 0050d5b0, vector<unsigned char>::erase 00485b18): DIFFCOPY_OK. 8 names retired, none bound outside. 00a5d4d0 (CShaderResource::Initialise) stays split until its other caller 0098acf0 follows (K3_4). Lines for the README: STOP 00f058d0 no reference copy differs and is referred to: read by hand, defines ?Compare@@YIJPBD0@Z strong itself with the same 40 bytes as the body that 009e6a70 drops, no change | STOP 004636cf no reference copy differs and is referred to: read by hand, own pick-any copy of 37 bytes as today, no change | STOP 00d91320 no reference copy differs and is referred to: read by hand, defines ?Compare@@YIJPBD0@Z strong itself with the same 40 bytes as the body that 009e6a70 drops, no change | STOP 004af610 no reference copy differs and is referred to: read by hand, defines ?Compare@@YIJPBD0@Z strong itself with the same 40 bytes as the body that 009e6a70 drops, no change | STOP 0076df90 no reference copy differs and is referred to: read by hand, defines ?Compare@@YIJPBD0@Z strong itself with the same 40 bytes as the body that 009e6a70 drops, no change | STOP 00e3ac70 no reference copy differs and is referred to: read by hand, defines ?Compare@@YIJPBD0@Z strong itself with the same 40 bytes as the body that 009e6a70 drops, no change | STOP 00dcdf60 no reference copy differs and is referred to: read by hand, defines ?Compare@@YIJPBD0@Z strong itself with the same 40 bytes as the body that 009e6a70 drops, no change | STOP 004b9250 no reference copy differs and is referred to: read by hand, defines ?Compare@@YIJPBD0@Z strong itself with the same 40 bytes as the body that 009e6a70 drops, no change

## O2_8 (order 1): console parameter lists, cutscene argument maps, body part meshes, route copy

Names closed (5): 008001f0 0086d870 0086d8c0 009aace0 009ef900
Rows to edit (20):

- <plans>/src2 [sheet VECOVF_CONSOLE]: 009ebb30 009ebb80 009ebc00 009ebcb0 009ebd90 009ed190 00b31700 00b2aa50 (thin row) 00b31c70 (thin row)
- <plans>/src2 [sheet MAP_CLEAR_CUTSCENE]: 00d823a0 00e2a900 00e3e720 00e80d60 00ee2db0
- <plans>/src2 [sheet BODYPARTMESH]: 006755a0 0086d870 0086e3b0 0086e880
- <plans>/src2 [sheet COPY_INSTANCES]: 008001f0 00800c60

Headers: engine/CConsoleCommandBase.h: one add-only opt-in FABLE_RETAIL_CCONSOLECOMMANDPARAMETERS_ADDPARAMETERTYPE, patch in <plans>/src2/O2_8_header.patch.
Order: READY TO BUILD (2026-12-23). 20 rows, 5 names (009ef900, 009aace0 and 0086d8c0 without an edit), claimed. Header patch first (O2_8_header.patch, add-only; 17 files include engine/CConsoleCommandBase.h). Unit: 00b31700 with its thin rows 00b2aa50 and 00b31c70 (texts unchanged; they lose the private name of 009ebd90 with the owner): build the owner first. The five cutscene scripts (00d823a0 00e2a900 00e3e720 00e80d60 00ee2db0) got new texts on 2026-12-23, 13:15 UTC, with the findings of account C (C_FOR_B.tsv): cast map and argument map are the real std::map, so the calls to 00cd3d2e, 00cd344a, 00cd3699 and 00cbfb7d bind the landed names; 00e2a900 is in namespace NScript; 00e80d60 is NScript::CV_FishingCompetitionScript::CFishCompOrganiser::PlayCutscene (both PDBs) on the shared class header. 0086e3b0, 0086e880, 00800c60 and 008001f0 are explicit instantiations of the shared templates. New name: 009ebd90 = CConsoleCommandParameters::AddParameterType (both PDBs, directly after the four constructors, as in retail). Lines: O2_8_lines.tsv. Tests: all landed tests pass unchanged.
Checked: every edited row compiled alone (HEAD b8ea67a34e to 052447ab6e): MATCH / RELOCATION_MATCH; every binder in the kit names the home right.
Risks: uc: 0 STOP; two unused copies as PK_DEBT, emitters 00d32630 and 00cbfb7d, see PLANS/O2_8.md. 006755a0 is in the kit only for its copies: it held a used differing copy of 0086e3b0 (255 v 242) under the name that the home takes now. Its new text (two opt-ins and one file-local overload, marked) makes that copy and those of 00673e10 and 00675230 equal; its copy of 0086dc50 (92 bytes, differing) stays byte for byte as at HEAD. lmpre: 0 new models. selpick: 0 STOP. 009ed190 had a differing copy of 009ef900; its new text gives the home body. The kit does not decide whether 009aace0 is the clear() of the map or of its tree (see SHARED.md, order of clear); the name of HEAD is kept.

## O2_7A (order 1): danger status pairs, spline key cameras, string pointer vector, heap sorts

Names closed (11): 00710980 00710f70 00748a40 00748aa0 00748af0 00749420 0075f860 0081c7d0 0086c890 00916d50 00916ef0
Rows to edit (20):

- <plans>/src2 [sheet DANGERSTATUS]: 00748af0 00749280 00749420 00749620
- <plans>/src2 [sheet KEYCAMERA]: 0075ef00 0075f1f0 0075f180 0075f0e0 0075f3e0 0075f130 0075f860 0075faa0 0075fae0 0075e460 0075e4c0
- <plans>/src2 [sheet HDR_OVERFLOW_1]: 00916ef0 00917130 0070d2f0
- <plans>/src2 [sheet SORTHEAP_MORPHS]: 0081d580 0086d0c0

Headers: engine/CTCCameraPointScriptedSpline.h: two add-only opt-ins (_KEYCAMERA_CTORS, _EDITUPDATEINSERT), off by default; <plans>/src2/O2_7A_header.patch.
Order: READY TO BUILD (2026-12-23). 20 rows in four independent groups; 11 addresses of OPEN.tsv have one name after the kit, none is newly split (spl.py). All drafts in src2 match, all 20 landed tests PASS unchanged. lmpre: 0 new models. Lines: O2_7A_lines.tsv.
Checked: every edited row compiled alone (HEAD b8ea67a34e to 052447ab6e): MATCH / RELOCATION_MATCH; every binder in the kit names the home right.
Risks: Used differing copies: 0 new, 0 changed; 7 stay byte for byte as at HEAD (uc.py, sizes and bytes). selpick: 0 STOP, 0 LOOK. 20 names retired, none bound outside. 0086da30 (introsort loop, own namespace) keeps its private name for 0086d0c0, as today: 0086d0c0 is not in OPEN.tsv. 0075e4c0 has no FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26 on purpose: it would change its used copy of 00433530. No template<> of a library template is added; the four template<> of CPersistContext in 0075e4c0 are HEAD's.

## O2_7B (order 1): hero appearance: modifier entries, mesh info, texture decals, texture layers

Names closed (5): 00709030 007091a0 00709350 0070afe0 00721060
Rows to edit (14):

- <plans>/src2 [sheet MODIFIERENTRY]: 00706e00 00709030 00709090 007092b0 007094d0 00709510 00709580 00709660 00706ec0
- <plans>/src2 [sheet MESHINFO_OVERFLOW]: 007e1990 00727c20
- <plans>/src2 [sheet TREE_DECALMAP]: 0070a570 0070a860
- <plans>/src2 [sheet TEXTURELAYER]: 00721740

Headers: engine/CTCHeroAttachableAppearanceModifiers.h (_ENTRY_ACCESS) and engine/NGraphicAppearance_CMeshInfo.h (FABLE_RETAIL_CMESHINFO_CTOR): add-only, off by default; <plans>/src2/O2_7B_header.patch.
Order: READY TO BUILD (2026-12-23). 14 rows; 5 addresses of OPEN.tsv have one name after the kit, none is newly split. All drafts match, all 14 landed tests PASS unchanged. lmpre: OK, two REVIEW lines in 00706e00: CModifierEntry and CModifierGraphic are nested classes of the owner that HEAD models in this file already. Lines: O2_7B_lines.tsv.
Checked: every edited row compiled alone (HEAD b8ea67a34e to 052447ab6e): MATCH / RELOCATION_MATCH; every binder in the kit names the home right.
Risks: Used differing copies: 0 new, 0 changed, 1 as at HEAD. selpick: 0 STOP, 0 LOOK. Taken out: 0070aa50 (with 0070b240 0070b350 0070aaf0: 0070b240 calls 005bb346 while its copy of 0070aa50 must have it expanded; every text leaves a new used differing copy of 005bb346, 0070aa50 or 0070aaf0) and 00722130 (with 00722270 007222b0 00728d10: 00722270 matches only with a used 36 byte copy of 00722130, or with the name ~CArray<CEngineTextureMorph> at 005bc0d3, which would split that address).

## O2_9 (order 1): target points, creature actions, mini map themes, search and scan callers

Names closed (12): 007f9330 00806c00 00806e10 00806ea0 00807980 0082c450 0082cb70 0084ba50 008c78f0 008c79b0 008fc430 0091ad70
Rows to edit (26):

- <plans>/src2 [sheet TARGETPOINT]: 00806c00 00806ea0 00806e10 00807980 00808520 008085c0 008092d0
- <plans>/src2 [sheet MINIMAPDATA]: 0082cb70 0082cd80 0082c450 0082c980
- <plans>/src2 [sheet GETSUBDEF]: 0084a720 007f90b0
- <plans>/src2 [sheet SEARCH_PERCEIVETC]: 008c6b20 008c6ce0 008c74f0 0094d680 008c7bb0
- <plans>/src2 [sheet THINGSEARCH_LISTS]: 0091ad70 0091b010
- <plans>/src2 [sheet SCAN_008FC430]: 008fadb0 008fac30 008fc430 008fbb90
- <plans>/src2 [sheet ROCKTROLL]: 008c7d30 008c7e00

Headers: none.
Order: READY TO BUILD (2026-12-23). 26 rows; 12 addresses of OPEN.tsv have one name after the kit, none is newly split. All drafts match. Independent of O2_9S. Lines: O2_9_lines.tsv (013893ac takes ?UnitSet@@3QBVC3DVector@@B as descriptive name in 008fc430 and 008fbb90; g_ForceModelPotentialSampleOffsets goes).
Checked: every edited row compiled alone (HEAD b8ea67a34e to 052447ab6e): MATCH / RELOCATION_MATCH; every binder in the kit names the home right.
Risks: 008c7d30 is a thin row of 008c74f0: its text does not change, only its object. 008c7e00 (Clone, new row) is in for the class table 0x0128154C: slot 11 bound a private spelling; with the MELEE header block the table is right in 008c74f0, 008c7bb0 and 008c7e00. 008fc430 and 008fbb90 are thin rows of 008fadb0 and carry its strong body, as at HEAD.

## O2_9M (order 1): map levels and map cells of CThingMap

Names closed (6): 0085de40 0085dfd0 0085e3e0 0085e440 0085e4c0 0085e570
Rows to edit (15):

- <plans>/src2 [sheet MAPCELL]: 0085d680 0085d7a0 0085d870 0085db50 0085e200 0085e570 0085d180 0085de40 0085e3e0 0085e440 0085e4c0 0085e410 0085e470 0085ebb0 0085dfd0

Headers: none.
Order: READY TO BUILD (2026-12-23). 15 rows; 5 addresses of OPEN.tsv have one name after the kit (0085e440 is HOT), none is newly split. 0085d180 takes `// Flags: /Gr`: with it every copy in that file, 0085e6c0 (272 bytes) and 0085ebb0 (308) among them, equals retail. Lines: O2_9M_lines.tsv.
Checked: every edited row compiled alone (HEAD b8ea67a34e to 052447ab6e): MATCH / RELOCATION_MATCH; every binder in the kit names the home right.
Risks: Evidence for /Gr on 0085d180. FableWin.pdb (ghidra_out/fablewin_obj_functions.tsv) has InitMapwhoLevels and every vector<CThingMapCell>, vector<vector<CThingMapCell> > and vector<CMapwhoLevelInfo> member in ONE object, debug/thing_map.obj (index 6 and 13 to 49). In retail these members call STLport's free helpers with the first two arguments in ecx and edx and the callee popping the rest: in 0085e6c0 at 0085e712 (push eax; push edi; mov edx,edi; mov ecx,ebx; call 0085dbd0 uninitialized_copy), 0085e748 (push ecx; mov ecx,ebp; call 0085d6c0 fill), 0085e761 (push edx; mov edx,ebx; mov ecx,edi; call 0085dc30 uninitialized_fill_n); the same in 0085ebb0 (0085e3e0 0085e4c0 0085e440 0085e410). The library declares them without a convention, so the unit had /Gr. 0085d180 itself calls members only (0085e870 0085ed20 0085e6c0 0085e8d0), so its own bytes do not show the flag. Flag at HEAD in the unit: 0085e6c0 0085d6c0 0085dbd0 0085dc30 (/O2 /Oy /W3 /Gr), 0085d6e0 0085d820 0085db50 (/Gr). Otherwise no risk known: no differing copy in any row, selpick 0 STOP.

## O2_10 (order 1): shape manager, triangles, hit parameters, bribes, particles, map brush

Names closed (10): 006e2640 00755f40 007624e0 007640f0 00764bc0 00765210 00789238 007b4be0 0082f930 008e3240
Rows to edit (21):

- <plans>/src2 [sheet SHAPEMANAGER]: 007624e0 00761200 00761f40 00762e10 00b12ef0
- <plans>/src2 [sheet FIND_SHAPE]: 007640f0 00762090 00762110
- <plans>/src2 [sheet TRIANGLE]: 00764bc0 007634e0 00763060
- <plans>/src2 [sheet PERSISTPAIR_LONGLONG]: 00755f40 00756d00
- <plans>/src2 [sheet HDR_DEFS]: 00789238 0078d250 00854dd0 0096c2e0
- <plans>/src2 [sheet VECOVF_BRIBE]: 007b4f20 007b5030
- <plans>/src2 [sheet PARTICLE_CREATE]: 006e11f0
- <plans>/src2 [sheet TREE_INSHINT_MAPS]: 0082fb90

Headers: engine/CTCShapeManager.h (FABLE_RETAIL_CTCSHAPEMANAGER_CTOR) and engine/NShape_STLHelpers.h (FABLE_RETAIL_NSHAPE_COPY_PICKANY): add-only, off by default; <plans>/src2/O2_10_header.patch. The patch is made on top of p9_b6/k73/hdr/3.patch (B_ATEXIT_1, which brings FABLE_RETAIL_CTCSHAPEMANAGER_REGISTEREDINSTANTIATIONS): that kit first. stlport/fable_map.h is not touched any more.
Order: READY TO BUILD after B_ATEXIT_1 and with or after the kit that has src2/007b3760.cpp. 21 rows; 10 addresses of OPEN.tsv have one name after the kit, none is newly split. 007b4f20 and 007b5030 (name 007b4be0) can be left out if 007b3760 is late. One new test text: src2t/0078d250_test.cpp. Lines: O2_10_lines.tsv.
Checked: every edited row compiled alone (HEAD b8ea67a34e to 052447ab6e): MATCH / RELOCATION_MATCH; every binder in the kit names the home right.
Risks: 00761200, 00761f40 and 00762e10 are thin rows of 007624e0 (one unit, four strong bodies). 0082fb90 has two marked member specializations (_M_decrement, insert_unique; rule A 10:15: inline, header text with the types filled in, copies equal to 004294e2 and 0082f860; extern template and the landed opt-in fail, reasons in the file) and `// Flags: /Gr`. 0096c2e0 gains unused copies of ~CDefPointer<CDefClassBase> and Release (27 bytes): DIFFCOPY_OK lines. lmpre: OK, one REVIEW line (_Deque_iterator_base in 007b5030, the row needs its own iterator text). 00b12ef0 replaces a wrong stand-in copy constructor by std::vector.

## O2_9S (order 1): sorts of the targeting comparators

Names closed (1): 008098b0
Rows to edit (19):

- <plans>/src2 [sheet TARGETSORT]: 0080ad90 0080bab0 0080bd30 008098b0 007f9e70 0080a140
- <plans>/src2 [sheet FPTARGETSORT]: 007f9f00 007f9ff0 007fa0e0 007fa160 007fa450 007faa20 007fac80 0080ac10 00807170 00807620 00808aa0 00807250 008082c0

Headers: engine/CThingCompare_BestForTargeting2.h (FABLE_RETAIL_CTHINGCOMPARE_BESTFORTARGETING2_BODIES, FABLE_RETAIL_TARGETING_THING_POINTER_ORDER_BODY) and engine/CVectorCompare_BestForTargeting.h (FABLE_RETAIL_CVECTORCOMPARE_BESTFORTARGETING_LENGTH_HELPER): add-only, off by default; <plans>/src2/O2_9S_header.patch.
Order: READY TO BUILD (2026-12-23). 19 rows in one kit: at HEAD 007f9e70, 007fa450, 007faa20 and 007fac80 define the scorers strongly under old names; when those go, every row with an own stand-in copy has to use the header bodies. 007f9e70 and 008098b0 are thin rows of 0080ad90. Lines: O2_9S_lines.tsv.
Checked: every edited row compiled alone (HEAD b8ea67a34e to 052447ab6e): MATCH / RELOCATION_MATCH; every binder in the kit names the home right.
Risks: The copies of GetCompareValueForPoint become 130 bytes, equal to 0x007F9660, in all 13 rows that define it (126 at HEAD). The ?A0x hash of 0080ac10, 00807170 and the other pair<C3DVector,long> rows comes from the compiled object: take it from the build, not from the lines file. How the outside rows were found: bash <lane>/selpick.sh KITFOLDER (KITFOLDER/n/<addr>.obj and KITFOLDER/h/<addr>.obj, see the head of the script).

## O2_4C (order 1): object augmentation particles: __destroy_aux of the two vectors of vectors

Names closed (2): 0076bd70 0076bdd0
Rows to edit (4):

- <plans>/src2 [sheet AUGMENTATION_VEC]: 0076bd70 0076bdd0 007674a0 007677e0

Headers: none.
Order: READY TO BUILD (2026-12-23), after O2_4B (B_EVENTVEC_QUEST_1). 4 rows taken out of O2_4B by B4. All drafts match, tests pass.
Checked: every edited row compiled alone (HEAD b8ea67a34e to 052447ab6e): MATCH / RELOCATION_MATCH; every binder in the kit names the home right.
Risks: 007677e0 has a file-local overload of __destroy_aux (marked): the unused pick-any copy of 0076bd70 is gone, and every other copy (0076c470 206 bytes, 0076c590, 0076b760, 0076b850) stays byte for byte as at HEAD.

## O2_11A (order 1): bank files and definition map: destructors of trees, maps and sets

Names closed (12): 009ab700 009ab7c0 009ac200 009ac3c0 009b6010 009b6f80 009d3e80 009d4330 009d4710 009d7430 009d7b80 009d7e50
Rows to edit (24):

- <plans>/src2 [sheet TREE_DTORS]: 009d1f90 009d23a0 009d40b0 009d41b0 009d4380 009a7b70 009aa880 009aad20 009ab700 009ab7c0 009ac200 009ac3c0 009b6010 009b6f80 009d3e80 009d4070 009d4330 009d4710 009d5a90 009d6490 009d7670 009d7a90 009d7b80 009d7e50

Headers: fable_retail_banks.h: one add-only opt-in FABLE_RETAIL_CBANKFILEMANAGER_DTOR; <plans>/src2/O2_11A_header.patch.
Order: READY TO BUILD (2026-12-23). 24 rows, all claimed; 12 addresses of OPEN.tsv have one name after the kit, none is newly split. All drafts match, all 24 landed tests PASS unchanged. Header patch first. Six containers of the bank file manager, the definition manager and CBankFileAsync; per container _M_erase, clear, ~_Rb_tree and ~map or ~set change together, with their callers 009a7b70, 009d5a90 and 009d6490. The symbol tree map<CCharString, CArray<unsigned long> > changes in one step: 009d1f90 009d23a0 009d3e80 009d4070 009d40b0 009d41b0 009d4330 009d4380 009d4710 (a search at HEAD finds no other landed row with the vector<unsigned long> spelling). Lines: O2_11A_lines.tsv. Lines for rebuild/oracles/descriptive_names.tsv: O2_11A_descriptive.tsv (five ~_Rb_tree; no PDB set has such a name, the order of the two bodies decides).
Checked: every edited row compiled alone (HEAD b8ea67a34e to 052447ab6e): MATCH / RELOCATION_MATCH; every binder in the kit names the home right.
Risks: uc: 0 STOP; two used differing copies stay byte for byte as at HEAD, no new differing copy. lmpre: 0 new models. selpick: 0 STOP; its LOOK lines are the 51-byte stand-in CTCCarryable_OnKill in other rows, to which nothing refers. vtpre OK. The clear() names follow the rule in CLEAR_ORDER.md.

## O2_11B (order 1): file, profiler and shader statistics: destructors of trees, maps and sets

Names closed (6): 0098d910 0098dbe0 0099a020 0099a0f0 009d84e0 009d8570
Rows to edit (18):

- <plans>/src2 [sheet TREE_DTORS]: 0098d120 (thin row) 0098d320 (thin row) 0098d910 (thin row) 0098dbe0 (thin row) 00999e50 00999f50 0099a020 0099a0f0 0099a140 0099a1f0 01223d40 0122a4f0 (thin row) 009d8460 009d84a0 009d84e0 009d8570 012240c0 0122a7c0 (thin row)

Headers: engine/CAFile.h: one add-only opt-in FABLE_RETAIL_CAFILE_DEBUGREADONLYDRIVES; new file engine/NProfileTimer_CProfilingInfo.h (Ego_r.pdb and FableWin.pdb). <plans>/src2/O2_11B_header.patch. Both headers are claimed.
Order: READY TO BUILD (2026-12-23), independent of O2_11A. 18 rows, all claimed; 6 addresses of OPEN.tsv have one name after the kit, none is newly split. All drafts match, all 18 landed tests PASS unchanged. Header patch first. Units: 0098d120, 0098d320, 0098d910 and 0098dbe0 are thin rows of the landed 0098dd10 (its text does not change); 01223d40 with thin row 0122a4f0; 012240c0 with thin row 0122a7c0: owner first. Lines: O2_11B_lines.tsv; descriptive lines: O2_11B_descriptive.tsv (three ~_Rb_tree).
Checked: every edited row compiled alone (HEAD b8ea67a34e to 052447ab6e): MATCH / RELOCATION_MATCH; every binder in the kit names the home right.
Risks: The names CAFile::DebugReadOnlyDrives (013bca04, private static std::set<char>) and NProfileTimer::ProfilingInfo (013ca86c, static map<long, NProfileTimer::CProfilingInfo>) stand in ONE PDB only (Ego_d.pdb): the tracker notes them as such. Their types also follow from FableWin.pdb, which has the initializer and the exit function of both. The ?A0x hash in the names of the four 0098* rows comes from the compiled object: take it from the build. uc: 0 STOP, no differing copy; lmpre: 0 new models; selpick: 0 STOP, 0 LOOK; vtpre OK.

For account C (constructors of the same containers; no caller in the code section for any of them; the type follows from size and position beside the rows above):

- 00999f90 = std::_Rb_tree_base<char, std::allocator<char> >::_Rb_tree_base(const std::allocator<char>&) (node 0x14, ret 4)
- 00999fe0 = std::_Rb_tree<char, char, std::_Identity<char>, std::less<char>, std::allocator<char> >::_Rb_tree(const std::less<char>&, const std::allocator<char>&) (ret 8)
- 0099a0b0 = std::set<char>::set() (no argument)
- 009d8410 = std::_Rb_tree<long, std::pair<const long, NProfileTimer::CProfilingInfo>, ...>::_Rb_tree(const std::less<long>&, const allocator&) (node 0x28, ret 8)
- 009d8530 = std::map<long, NProfileTimer::CProfilingInfo>::map() (no argument)
- Evidence: the only containers of these units are CAFile::DebugReadOnlyDrives and NProfileTimer::ProfilingInfo (Ego_d.pdb); node sizes fit: 0x10 + 1 (0x14 aligned) and 0x10 + 0x18 (key 4, padding 4, value 0x10); _M_erase 00999e50 and 009d8460 of the same types lie directly beside them.

## O2_GAPS (order 1): calls to the wrong function: map destructor, protected base constructor, strike event names

Names closed (4): 00856780 0085b720 0099a2f0 0099eae0
Rows to edit (8):

- <plans>/src2 [sheet HOT_GAPS]: 00820e20 00827880 (thin row) 00a0bd80 00a38080 0085b720 00856780 (thin row) 00858e00 (thin row) 0085b840 (thin row)

Headers: none (engine/CBaseClassNonCopyable.h and fable_string.h as they are at HEAD).
Order: READY TO BUILD (2026-12-23). 8 rows, all claimed. No name of OPEN.tsv becomes single by it (other callers of 0099a2f0 and 0099eae0 are in other kits), but seven HOT calls go to the right function. Independent groups: 00820e20; 00827880 (thin row of the landed CMap::CMap 008224e0, whose text does not change); 00a0bd80; 00a38080; unit 0085b720 with thin rows 00856780, 00858e00 and 0085b840: build the owner first, one object holds the four functions in retail order. Wrong today: 00820e20 calls ~CCharString under a private namespace; 00827880 calls the destructor of its own model class; 00a0bd80 and 00a38080 call a public CBaseClassNonCopyable constructor (retail: protected, 0099a2f0); the strike unit calls its neighbours under class or global names. Lines: O2_GAPS_lines.tsv. Tests: seven landed tests PASS unchanged; 00858e00 needs the new text src2t/00858e00_test.cpp: the landed test includes the row source and links it, so it now gets the whole unit and has to define what the other three functions need (four string constants, CMainGameComponent::ConstantFPS, ~vector). All its cases and checks are unchanged (PASS).
Checked: every edited row compiled alone (HEAD b8ea67a34e to 052447ab6e): MATCH / RELOCATION_MATCH; every binder in the kit names the home right.
Risks: The ?A0x hash of the four strike rows comes from the compiled object (all four carry the same one after the kit): take it from the build, not from the lines file. 00859a70, fifth function of that unit, stays in B_STRONG_35 and names 00856780 and 0085b720 in its own way until then. uc: 0 STOP, 1 used differing copy byte for byte as at HEAD; spl: 0 newly split; lmpre: 0 new models; selpick 0 STOP; vtpre OK. 00a38080 keeps its strong constructor and destructor as at HEAD. 008b2140, 008b2580 and 008b3180 of HOT_GAPS.txt need no row: B_FILLN_1 has them.

## O2_12 (order 1): range inserts, definition manager, line of sight, input event package: callers of single-copy names

Names closed (5): 00725f10 00877840 009d5060 009e6270 009f6a70
Rows to edit (16):

- <plans>/src2 [sheet NOPLAN]: 0086bb60 009e6270 009e72c0 009e7c70 009f6a70 009b02e0 009b9270 00877840 00877c40 (thin row) 008771a0 (thin row) 0092e950 00450bff 00450be3 (thin row) 00698430 0096f770 007fbe50

Headers: none.
Order: READY TO BUILD (2026-12-23). 16 rows, all claimed. Built as ONE kit with K5 (SR24) after B_CALLERNAMES_2 (K4_1 + K4_2) has landed. After K4_1 (009e7c70 calls 009e73f0, 009e6270 is its callee), after or together with K5 (009b02e0 calls 009fc5c0 by its new virtual name) and after B_VECHOME_1 (B4 has 0086bb60: put FABLE_RETAIL_CDEFSTRING_CTOR_SETSTRING on its text, that is src2/0086bb60.cpp). Independent groups: (1) 009e6270 009e72c0 009e7c70; (2) 0086bb60; (3) 009f6a70; (4) unit 009b02e0 with thin row 009b9270, and unit 00450bff with thin row 00450be3; (5) unit 00877840 with thin rows 00877c40 and 008771a0 (texts of B7's set-aside k32x); (6) 0092e950. Owner first, then the thin rows. New test texts in src2t: 0086bb60 (stub SetString instead of the constructor), 009b9270 (links the row, all six callees defined). The other 11 landed tests PASS unchanged. (5) 00698430, 0096f770 and 007fbe50 call 00877c40 under its PDB name NCameraModes::CTools::IsLineOfSight (they had the made-up CTools::IsLineOfSightFiltered, which does not link); the fourth caller 0075daa0 has the right name since B_STRONG_15 and needs no edit.
Checked: every edited row compiled alone (HEAD b8ea67a34e to 052447ab6e): MATCH / RELOCATION_MATCH; every binder in the kit names the home right.
Risks: Names of OPEN.tsv with one name after this kit: 00877840 and 009f6a70; with K4_2 also 00725f10, with K4_1 009e6270, with K5 009d5060 and 009fc5c0; 0086cc50 closes in B_VECHOME_1. PK_DEBT: 0086bb60 ??0CDefString@@QAE@ABVCCharString@@@Z, emitter 009adc90 (IDENTICAL). The class table 0129b28c gets its three slots (deleting destructor, HandleFailedAllocation, _purecall); 009b0470 (C, C_CTABLES) writes the same table and follows there. 00450be3: the landed 0044c6c2 holds a 31 byte copy of the deleting destructor (its unit has optimize("y", off); a row-end reset does not change it): as at HEAD, not touched. uc 0 STOP, spl 0 newly split, lmpre 2 new models OK, selpick 0 STOP, vtpre OK for 5 class tables. OVERLAP WITH K5: no row is in both kits and neither kit edits a header. Names shared by address: 009d5060 and 009fc5c0 are the same in both; 009e6270 DIFFERED: the K5 draft of 009e77e0 casts to const pointers and so calls a second instantiation (PBU) of __uninitialized_copy; retail has one body and STLport 4.6 passes the plain pointers. Text without the four casts: <plans>/src2/009e77e0_for_K5.cpp (RELOCATION_MATCH, calls the PAU name of 009e6270).

## O2_12B (order 1): range insert of the handle pair vector

Names closed (2): 009b2620 009b54e0
Rows to edit (3):

- <plans>/src2 [sheet NOPLAN]: 009b54e0 009b3a10 009b7b10

Headers: none.
Order: READY TO BUILD (2026-12-23) after C_LOCALBODIES_1 (account C) and O2_6A have landed. 3 rows: 009b54e0 (on C's form: std::copy is only declared), its callee 009b3a10 and its caller 009b7b10. The kit O2_12 does not need it. All three landed tests PASS unchanged.
Checked: every edited row compiled alone (HEAD b8ea67a34e to 052447ab6e): MATCH / RELOCATION_MATCH; every binder in the kit names the home right.
Claims needed before the build (newest line is not "B claimed"): 009b54e0
Risks: Closes 009b2620, the only name that stays open without this part. uc 0 STOP 0 LOOK, 0 newly split, lmpre OK, no class table.

## O2_CLEARA (order 1): STLport clear() pairs: _Rb_tree::clear at the lower address, map::clear or set::clear at the higher one

Names closed (40): 004abb90 004ac190 004adc70 004c6790 005284e0 005537b0 00553ba0 005680b0 00568890 0056d810 0056dc80 005e8e10 005e8f90 00615250 006166e0 006199d0 00619c10 00623a40 006240c0 0067af20 0067af90 0067b000 0067b1c0 0067b220 0067b280 006ae460 006c3560 00708dd0 00739510 007397c0 007560c0 007563e0 00769f70 0076a620 00776ef0 007774a0 008832c0 00883c20 00a61210 00a61400
Rows to edit (42):

- <plans>/src2 [sheet NOPLAN]: 004abb90 004c6790 004ac190 00708dd0 004adc70 006c3560 005284e0 006ae460 005537b0 00553ba0 005680b0 00568890 0056d810 0056dc80 005e8e10 005e8f90 00615250 006166e0 006199d0 00619c10 00623a40 006240c0 0067af20 0067b1c0 0067af90 0067b220 0067b000 0067b280 00739510 007397c0 007560c0 007563e0 00769f70 0076a620 00776ef0 007774a0 008832c0 00883c20 00a61210 00a61400 006096e0
- <plans>/src2/after_O2_10 [sheet NOPLAN]: 00756d00

Headers: none.
Order: READY TO BUILD (2026-12-23). 42 rows, all claimed: 20 pairs and the two callers. No wait, except that 00756d00 stands on the O2_10 text (B_CALLERNAMES_4): the text is src2/after_O2_10/00756d00.cpp; if O2_10 has not landed, build it together or leave the pair 007560c0 / 007563e0 and 00756d00 out. The two rows of a pair exchange their whole text apart from the address line, so both must land in one commit. Descriptive lines: <plans>/O2_CLEAR_descriptive.tsv (42 lines, two belong to part B). Table and trials: <plans>/CLEAR_ORDER.md.
Checked: every edited row compiled alone (HEAD b8ea67a34e to 052447ab6e): MATCH / RELOCATION_MATCH; every binder in the kit names the home right.
Risks: Checks: 42 rows RELOCATION_MATCH; 42 landed tests PASS unchanged; uc 0 STOP 0 LOOK; selpick 0 STOP 0 LOOK, no name loses a strong definition; vtpre OK (006096e0); 0 newly split. BINDERS: by the relocation census of all landed objects no object outside the kit refers to one of the 40 names; the only callers are 006096e0 (0x006166E0) and 00756d00 (0x007563E0), both in the kit. COPIES: for all 40 names the new home object was compared with the object that holds the name at HEAD (its twin): 40 times IDENTICAL, so every landed pick-any copy stands to its home exactly as before. closes 0: this kit corrects names, it closes none of the list.

## O2_CLEARB: dropped (main, 2026-12-23)

009aace0 and 009ef320 keep the names of HEAD; reason in CLEAR_ORDER.md. Do not build O2_CLEARB_lines.tsv.

## O2_WIDE (order 1): three callers of the wide string group

State 2026-12-23 (main): accepted with 3 rows, 00a3e4b0 00a3e800 0099cc80; C has released them, B holds the claim. 00406f70 is out (account C), its opt-in in engine/CUserProfileManager.h goes with it (hdr_00406f70_for_C.patch).
009a64b0 is out as well: C_STRINGS_1 gives its callee the PDB name. 0099af00 closes with C_STRINGS_1, 0099bff0 and the second name of 00406e30 with C's text of 00406f70.
00a3e800 returns bool and has no return on the path without a sound system (39 bytes, RELOCATION_MATCH; `return false` there gives 45). engine/CASoundManager.h stays as it is.

Names closed (0): 
Rows to edit (3):

- <plans>/src2 [sheet NOPLAN]: 00a3e4b0 00a3e800 0099cc80

Headers: two files, patch <plans>/hdr_O2_WIDE.patch, to be landed first: engine/CSoundManagerLH.h (FABLE_RETAIL_CSOUNDMANAGERLH_WIDE_NAMES), engine/LHA_CMusicSystem.h (FABLE_RETAIL_LHA_CMUSICPLAYOPTIONS). fable_string.h is not touched.
Order: READY TO BUILD (2026-12-23) after the wide string kit WIDESTR (homes 0099af00 0099af10 0099bff0 0099c550) has landed. 3 rows. engine/CSoundManagerLH.h is in the claim of account C (C_CTABLES): settle this before the build. The three landed tests are used as they are. 0099af10 closes together with B_SOUNDBANK_1 (00a0b6e0).
Checked: every edited row compiled alone (HEAD b8ea67a34e to 052447ab6e): MATCH / RELOCATION_MATCH; every binder in the kit names the home right.
Claims needed before the build (newest line is not "B claimed"): 0099cc80 00a3e4b0 00a3e800
Risks: Checks: 3 rows RELOCATION_MATCH; 3 tests PASS; uc 0 STOP 0 LOOK, 0 newly split, selpick 0 STOP 0 LOOK, no row writes a class table, lmpre OK with one new model (0099cc80: _String_base, also in stlport/fable_string.h). Names of OPEN.tsv with one name after WIDESTR and this kit: 0099c550.

## HL_1 (order 1): growth of the texture decal vector: 0070aa50 under one name

Names closed (0): 
Rows to edit (3):

- <plans>/src2 [sheet NOPLAN]: 0070b240 0070b350 0070aaf0

Headers: none.
Checked: every edited row compiled alone (HEAD b8ea67a34e to 052447ab6e): MATCH / RELOCATION_MATCH; every binder in the kit names the home right.

## HL_2 (order 1): growth of the vector of (CCharString, unsigned long): 009b71b0 under one name

Names closed (1): 009b71b0
Rows to edit (6):

- <plans>/src2 [sheet NOPLAN]: 009b71b0 009b05f0 009b7ca0 009b83b0 00ae2d90 00ae3c30

Headers: none.
Checked: every edited row compiled alone (HEAD b8ea67a34e to 052447ab6e): MATCH / RELOCATION_MATCH; every binder in the kit names the home right.

## HL_3 (order 1): CArray<pair<unsigned long, long> >::DeallocateUnusedMemory: 00a39610 under one name

Names closed (0): 
Rows to edit (1):

- <plans>/src2 [sheet NOPLAN]: 00a39a00

Headers: none.
Checked: every edited row compiled alone (HEAD b8ea67a34e to 052447ab6e): MATCH / RELOCATION_MATCH; every binder in the kit names the home right.

## O2_3C (two rows for B_TARGETSORT_1): GetDef<CThingShotDef>: the last two callers with stand-ins

Names closed (1): 0078b230
Rows to edit (2):

- <plans>/src2 [sheet GETDEF_CTHINGSHOTDEF]: 008c0900 008f3100

Headers: none.
Order: Not a kit of its own (main, 2026-12-23): part of B_TARGETSORT_1 (B4, k_o9s, plan K5_IPTR). These texts replace src_K5_IPTR/008c0900.cpp and 008f3100.cpp; they have the same names and three more.
Lines: O2_3C_lines.tsv.
Checked: RELOCATION_MATCH alone, both landed tests PASS unchanged, 8 of 8 copies of landed functions equal retail in each object, lmpre 0 new models OK, vtpre OK, selpick 0 names lose a strong definition.
Risks: Closes 0078b230 (one PDB, FableWin). 007c0690 gets one name as well (not in OPEN.tsv).
  GetSubDef<CWeaponDef> 0042b1a6 stays a strong definition in both rows, as at HEAD, but with the header's body: 162 bytes, equal to retail (HEAD: 29 bytes that call a function that does not exist). The pick-any opt-in is NOT used yet: gate step 6b (strongdef_check.py, selection change) stops at a strong definition in any other landed row, and the home and five rows have one. Declared only, the row does not match (529 bytes against 513). The texts with the opt-in are ready in src2/after_GETSUBDEF_WEAPON; they need the rows 0042b1a6 0041e6d3 005c770c 006ea5f0 008c89d0 008f3020 (strong) and 005c3180 005cbc36 (pick-any, differing) cured first.
