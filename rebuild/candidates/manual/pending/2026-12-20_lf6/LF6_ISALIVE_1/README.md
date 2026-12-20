# LF6_ISALIVE_1: Five CThingSearchTools callers spell CThing::IsIncludedInThingScans as retail does, so their pick-any copies equal the retail homes

LF6 link-first hand kit (group 2, wrong bindings). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF6_ISALIVE_1.tsv`, `logs/edits.patch`). Built at 70572202b1. Gated at 70572202b1: `KIT_LF6_ISALIVE_1_GATES_PASS` (`logs/land_check.log`).

**Rows (6).** 0x0048CB50 `??$GetPBestLeafThing@V?$binder2nd@V?$const_mem_fun1_ref_t@_NVCThing@@W4ETCInterfaceType@@@std@@@std@@VCThingCompare_Nearest@@VCThingVillage@@@CThingSearchTools@@QBE_NABV?$binder2nd@V?$const_mem_fun1_ref_t@_NVCThing@@W4ETCInterfaceType@@@std@@@std@@ABVCThingCompare_Nearest@@PAPAVCThingVillage@@@Z` (was `?`), 0x0048CBD0 `??$GetPBestLeafThing@V?$binder2nd@V?$const_mem_fun1_ref_t@_NVCThing@@W4ETCInterfaceType@@@std@@@std@@VCThingCompare_Nearest@@$$CBVCThingVillage@@@CThingSearchTools@@QBE_NABV?$binder2nd@V?$const_mem_fun1_ref_t@_NVCThing@@W4ETCInterfaceType@@@std@@@std@@ABVCThingCompare_Nearest@@PAPBVCThingVillage@@@Z` (was `?`), 0x007461C0 `??$GetPBestLeafThing@V?$CFilter_Bind2@VCThingFilter_NoiseCameFromThing@@VCThingFilter_NoiseCanBeHeardFromPosition@@@@VCThingCompare_GetMostRecentlyCreatedThing@@VCThingNoise@@@CThingSearchTools@@QBE_NABV?$CFilter_Bind2@VCThingFilter_NoiseCameFromThing@@VCThingFilter_NoiseCanBeHeardFromPosition@@@@ABVCThingCompare_GetMostRecentlyCreatedThing@@PAPAVCThingNoise@@@Z` (was `?`), 0x008ABDF0 `??$GetPFirstThing@V?$CFilter_Bind2@VCThingFilter_HasScriptName@@VCThingFilter_InMap@@@@VCThingGameObject@@@CThingSearchTools@@QBE_NABV?$CFilter_Bind2@VCThingFilter_HasScriptName@@VCThingFilter_InMap@@@@PAPAVCThingGameObject@@@Z` (was `?`), 0x00982450 `??$GetPBestLeafThing@V?$CFilter_Bind2@V?$unary_negate@VCThingFilter_HasScriptedControl@@@std@@VCThingFilter_AICreatureHasProperty@@@@VCThingCompare_Nearest@@VCThingAICreature@@@CThingSearchTools@@QBE_NABV?$CFilter_Bind2@V?$unary_negate@VCThingFilter_HasScriptedControl@@@std@@VCThingFilter_AICreatureHasProperty@@@@ABVCThingCompare_Nearest@@PAPAVCThingAICreature@@@Z` (was `?`), 0x0048BC40 `?IsIncludedInThingScans@CThing@@QBE_NXZ` (was `?`).

**Headers.** None changed. The five callers define the existing opt-in FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE (engine/CThing.h: IsIncludedInThingScans tests Dead through IsAlive(), `mov cl,al ; not cl ; test cl,1`) after FABLE_RETAIL_CTHING.

**Identical-copy caller edits** (the CPCALL_2 form, coordinator 2026-12-20). Each caller keeps a same-TU noinline CThingSearchTools body for its own codegen (EXTRA_RULES chunk 422: the caller matches only with the body visible), so the R4b declaration form does not apply. Its copy of that template differed from retail only in the inlined IsIncludedInThingScans test: ours `test al,21h`, retail `mov cl,al ; not cl ; test cl,1` then `test al,20h` (out-of-line copy 0x0048BC40, expanded alike in 0x0048CB50). The header already carries retail's spelling as FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE (wfA1, row 0x006D0830); each caller now opts in.
**Caller edits** (caller: copy -> home; HEAD copy size v retail size, new copy reloc-masked equal to retail):
  - 0x00488620 CPlayer::GetPNearestTCVillage: GetPBestLeafThing<binder2nd<...>, CThingCompare_Nearest, CThingVillage> -> 0x0048CB50 (109 v 118); IsIncludedInThingScans -> 0x0048BC40 (27 v 36).
  - 0x004886F0 CPlayer::GetPNearestTCVillage const: GetPBestLeafThing<..., const CThingVillage> -> 0x0048CBD0 (109 v 118); IsIncludedInThingScans -> 0x0048BC40.
  - 0x00744FB0 CTCPerceiveThing::UpdateHearing: GetPBestLeafThing<CFilter_Bind2<NoiseCameFromThing, NoiseCanBeHeardFromPosition>, GetMostRecentlyCreatedThing, CThingNoise> -> 0x007461C0 (145 v 154); IsIncludedInThingScans -> 0x0048BC40.
  - 0x008930F0 CGameScriptInterface::GetThingWithScriptName: GetPFirstThing<CFilter_Bind2<HasScriptName, InMap>, CThingGameObject> -> 0x008ABDF0 (119 v 128); IsIncludedInThingScans -> 0x0048BC40.
  - 0x0097FEA0 CAIStateGroupBase::AIActionFindAGuardAndYellForHelp: GetPBestLeafThing<CFilter_Bind2<unary_negate<HasScriptedControl>, AICreatureHasProperty>, Nearest, CThingAICreature> -> 0x00982450 (126 v 135); IsIncludedInThingScans -> 0x0048BC40.
**Helper each caller now emits** (pick-any, selection 2): ?IsAlive@CThing@@QBE_NXZ, 14 bytes, no retail address (FableWin.pdb only), referenced by nothing in the object.
**Proof** (respell_batch --icopy, private patch handed back): the template copies' census reference target = home; the IsIncludedInThingScans copies (no census pair: only the copies name them) take the `retail` kind, the new copy equal to Fable.exe at 0x0048BC40 with relocation fields masked; the leaf leafeq-equal; decl_check.rest_equal with only the copies changed and the IsAlive helper gained.
**Tests.** The rows keep their HEAD tests.
**Gate numbers.** step 5 pk_all NEQ 0 gained (EQ 47, NOADDR 224); step 6b 5 row objects, 0 clashes, 1 HEAD debt, 0 new selves, 0 objects outside the kit define them, 0 of those copies identical; step 7d LEAFEQ PASS on 0x00488620, 0x004886F0, 0x00744FB0, 0x008930F0, 0x0097FEA0; step 7b owner link 0 LNK2005 gained; step 8 moves 0 expected 0.

**Link items cleared (6).** group 2 wrong bindings 0x0048CB50, 0x0048CBD0, 0x007461C0, 0x008ABDF0, 0x00982450 and 0x0048BC40 (W_nonrow_copy_pickany: the link kept these callers' differing copies); the copies now equal the retail homes.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (0).** .

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: Five CThingSearchTools callers spell CThing::IsIncludedInThingScans as retail does, so their pick-any copies equal the retail homes, 6 rows, 0 tracker moves (LF6 kit LF6_ISALIVE_1)`
- Body: `Link-first group 2: five callers that keep a same-TU CThingSearchTools scan body emitted pick-any copies of it (and of CThing::IsIncludedInThingScans) that differed from retail in the scan-inclusion test. They now define the header's existing FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE opt-in, so each copy equals the retail home byte for byte; the leaves are unchanged. Built at 70572202b1: 0 moves expected (none).`
