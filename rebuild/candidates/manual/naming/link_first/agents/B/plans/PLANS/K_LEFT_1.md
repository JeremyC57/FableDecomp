# K_LEFT_1 leftover names of the original lists: READY, 15 rows; graded and tested 2026-12-23 (SR29)

Homes and callers of NOCLOSE_1525.tsv that no built kit holds, with the rows whose copies of the new names had to be cured. No header edit, no other kit needed before it.

Names:
- **00440180** = `std::uninitialized_fill_n<CEnginePrimitiveHandle*, unsigned, CEnginePrimitiveHandle>`; its copy of the handle's deleting destructor is the one of the class's home (VTPRE OK).
- **0059266b**, **00592d0a** = `std::__copy` / `__copy_ptrs` over `CTCInventory::CContextSensitiveItem*`; 00592d0a binds 0059266b.
- **00673c60 00673ca0 00673cf0** = `std::__uninitialized_copy` from the const pairs of the three morph vectors (texture, skeletal, expression).
- **006b6560** = `std::fill<CIDrawEnvironmentParams::CThemeChannel*>`; binds the class's operator= 006b6180, which takes the shared engine/CIDrawEnvironment.h (its name stays).
- **00963640** CAIStateGroup_VersusScorpionKing::IsRunnable: calls 0056d050 as the member template `GetPFirstThing<CThingFilter_HasScriptName, CThing>` (0056d050 has one name when B_STRONG_35 has also landed: 00921630, 0097b900).
- **00599d5c** CFrontEndManager::DoPressStart: GetProfileNames 005955ab takes a `vector<CWideString>&`; the row's vector is the shared one now, its used copy of 00412330 is EQUAL.

Cure rows (names stay, sources change so that their copies of the homes above are EQUAL):
- **00442350**: `uninitialized_fill_n` calls its inner helper inlined, as the home has it; `_M_insert_overflow` is declared only (the row had an own used copy that differed from 004413c0; it calls the home now).
- **0059310d**: options at the end of the file, for the implicit instances.
- **006741e0 00674400**: the pair's copy constructor, as STLport has it.
- **006b6b30**: declares CThemeChannel::operator=. The include rows 006b5b80 and 006b6590 compile this source; their used copies of 006b6560 become EQUAL with it.

Copies: no used differing copy in any of the rows.
Left out: 00c123b0 (CSoundEventManager::Shutdown, claimed by A for NE4), the one caller that gives 00c26580 a second name. Text ready: src4/00c123b0.cpp (include libpk/CPooledResource.h with FABLE_RETAIL_CPOOLEDRESOURCE_DEACTIVATE, call `listener->Deactivate(this)` instead of the invented Detach); RELOCATION_MATCH; the include row 012116d7 compiles from it (171 bytes, equal).
Closes by OPEN.tsv: 00440180 0059266b 005955ab 00673c60 00673ca0 00673cf0 006b6560 (7).
To claim (no line of B yet): 006b6180 0059310d 006741e0 00674400 006b6b30, and the include rows 006b5b80 006b6590.

Rows (15):

- 00440180 `<plans>/src4/00440180.cpp`: RELOCATION_MATCH; test PASS; new self ??$uninitialized_fill_n@PAVCEnginePrimitiveHandle@@IV1@@std@@YIPAVCEnginePrimitiveHandle@@PAV1@IABV1@@Z
- 0059266b `<plans>/src4/0059266b.cpp`: MATCH; test PASS; new self ??$__copy@PAVCContextSensitiveItem@CTCInventory@@PAV12@H@std@@YIPAVCContextSensitiveItem@CTCInventory@@PAV12@00ABUrandom_access_iterator_tag@0@PAH@Z
- 00592d0a `<plans>/src4/00592d0a.cpp`: RELOCATION_MATCH; test PASS; new self ??$__copy_ptrs@PAVCContextSensitiveItem@CTCInventory@@PAV12@@std@@YIPAVCContextSensitiveItem@CTCInventory@@PAV12@00ABU__false_type@0@@Z
- 00673c60 `<plans>/src4/00673c60.cpp`: MATCH; test PASS; new self ??$__uninitialized_copy@PBU?$pair@KVCTextureMorph@CRandomAppearanceMorph@@@std@@PAU12@@std@@YIPAU?$pair@KVCTextureMorph@CRandomAppearanceMorph@@@0@PBU10@0PAU10@ABU__false_type@0@@Z
- 00673ca0 `<plans>/src4/00673ca0.cpp`: MATCH; test PASS; new self ??$__uninitialized_copy@PBU?$pair@JVCSkeletalMorph@CRandomAppearanceMorph@@@std@@PAU12@@std@@YIPAU?$pair@JVCSkeletalMorph@CRandomAppearanceMorph@@@0@PBU10@0PAU10@ABU__false_type@0@@Z
- 00673cf0 `<plans>/src4/00673cf0.cpp`: MATCH; test PASS; new self ??$__uninitialized_copy@PBU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@std@@PAU12@@std@@YIPAU?$pair@W4EExpressionType@@VCEntry@CExpressionSet@@@0@PBU10@0PAU10@ABU__false_type@0@@Z
- 006b6560 `<plans>/src4/006b6560.cpp`: RELOCATION_MATCH; test PASS; new self ??$fill@PAUCThemeChannel@CIDrawEnvironmentParams@@U12@@std@@YIXPAUCThemeChannel@CIDrawEnvironmentParams@@0ABU12@@Z
- 00963640 `<plans>/src4/00963640.cpp`: RELOCATION_MATCH; test PASS; self stays
- 006b6180 `<plans>/src4/006b6180.cpp`: RELOCATION_MATCH; test PASS; new self ??4CThemeChannel@CIDrawEnvironmentParams@@QAEAAU01@ABU01@@Z
- 00599d5c `<plans>/src4/00599d5c.cpp`: RELOCATION_MATCH; test PASS; self stays
- 00442350 `<plans>/src4/00442350.cpp`: RELOCATION_MATCH; test PASS; self stays
- 0059310d `<plans>/src4/0059310d.cpp`: RELOCATION_MATCH; test PASS; self stays
- 006741e0 `<plans>/src4/006741e0.cpp`: RELOCATION_MATCH; test PASS; self stays
- 00674400 `<plans>/src4/00674400.cpp`: RELOCATION_MATCH; test PASS; self stays
- 006b6b30 `<plans>/src4/006b6b30.cpp`: RELOCATION_MATCH; test PASS; self stays

Names that become equal to the original (10): 00440180 00442350 0059266b 00592d0a 005955ab 00673c60 00673ca0 00673cf0 006b6180 006b6560.

Lines table: `<plans>/K_LEFT_1_lines.tsv` (15 self, 15 source, 15 test, 6 call, 1 flags, 10 move, 6 stays_open). lmpre.sh: 0 new models, OK. closes.py: no name that is right today becomes split.
