# 00502E90 overlay (B12A run 10): five add-only opt-ins re-ported onto today's repo headers
Source of the text: pending/2026-11-20_p25_open/00502e90/p25S/hdr.diff (wfE10 / chunk 879 opt-ins), applied with `patch` onto copies of
the CURRENT repo headers (offsets only, CThingBuilding fuzz 2; diff = additions only, default branch token-identical). pin_asserts: 0 pinned.
- engine/CTCBuyableHouse.h  FABLE_RETAIL_CTCBUYABLEHOUSE_GETPDEF: inline GetPDef() (Ego_r / FableWin ?GetPDef@CTCBuyableHouse@@QBE?AV?$CDefPointer@$$CBVCBuyableHouseDef@@@@XZ; retail 0x005033F4).
- engine/CTCVillage.h       FABLE_RETAIL_CTCVILLAGE_GAYVILLAGERS: decl GetNumberOfGayVillagers() const (Ego_r ?GetNumberOfGayVillagers@CTCVillage@@QBEJXZ, 0x00658F41).
- engine/CThingAICreature.h FABLE_RETAIL_CTHINGAICREATURE_RELATIONS: inline Set/Get Home/Work/Father/Mother/Spouse (Ego_r / FableWin names; retail 0x005052AC + COMDATs 0x00512210..0x00512350).
- engine/CThingBuilding.h   FABLE_RETAIL_CTHINGBUILDING_RESIDENCY: decl GetIsAvailableForResidency() const (FableWin QBE spelling bound to 0x0082E0E0).
- engine/CThingCreatureDef.h FABLE_RETAIL_CTHINGCREATUREDEF_SEX_TYPED: Sex / CreatureType typed ESex / ECreatureType (Ego_r types; same offsets).
None of these five headers appears in rebuild/candidates/manual/COORDINATION_CLAIMS.tsv (grepped run 10) or DO_NOT_TOUCH.txt.
- engine/CTCVillage.h       FABLE_RETAIL_CTCVILLAGE_PEEKVILLAGEBUILDINGS (run 11): inline const PeekVillageBuildings() (FableWin.pdb
  ?PeekVillageBuildings@CTCVillage@@QBEABV?$list@V?$CIntelligentPointer@VCThingBuilding@@@@...@std@@XZ, FableWin 0x01C9F6F0; called at
  FableWin +0xB19/+0xB36 of this row). Add-only beside the existing PEEKVILLAGEPEOPLE opt-in.
Run 12 (B12A) additions, both add-only on copies of the CURRENT repo headers; pin_asserts: 0 pinned each.
- engine/CTCDummyVillager.h FABLE_RETAIL_CTCDUMMYVILLAGER_STAT_INLINE: StatGetInterfaceType() { return TCI_DUMMY_VILLAGER; } in the class.
  Evidence: FableWin.pdb emits ?StatGetInterfaceType@CTCDummyVillager@@SI?AW4ETCInterfaceType@@XZ inside debug\world_map.obj (0x01CCD970,
  the caller's module = an inline member); retail folds 0xD6 into the GetTC<CTCDummyVillager> lookups of this row. Needed for FableWin's
  one-argument ret->GetTC(&ptc_dummy_villager) (FableWin +0x506D / +0x5D42).
- engine/CWorldMap.h        FABLE_RETAIL_CWORLDMAP_PEEKDEFINITIONMANAGER_INLINE (touches A-area header: engine/CWorldMap.h): the protected
  const PeekDefinitionManager() with its body { return Component.PeekDefinitionManager(); } (guarded off when the existing decl-only
  FABLE_RETAIL_CWORLDMAP_ISTHEMEDESTROYABLE is defined). Evidence: FableWin calls ?PeekDefinitionManager@CWorldMap@@IBEABVCGameDefinitionManager@@XZ
  at the row's three AddToRelevantBuilding sites (+0x446A/+0x44B3/+0x44FF); retail expands it there (mov ecx,[esi+0Ch] ; call 0x00415FBC,
  0x00505791 / 0x005057C2 / 0x005057E5); body = retail's out-of-line copy 0x004FB310 (mov ecx,[ecx+0Ch] ; jmp 0x00415FBC). Measured: fixes
  segment 15 (52 -> 50 hunks incl. the n / n*4 IV register swap).
Existing repo opt-ins newly used by the row source (no header change): FABLE_RETAIL_CTCVILLAGE_TCI, FABLE_RETAIL_IS_THING_ALIVE +
FABLE_RETAIL_ACTION_EVENT_SHOT_PASS30 (engine/ThingAlive.h), FABLE_RETAIL_CREATE_VILLAGER_PASS27 (shared CVillagePeopleDef.h),
FABLE_RETAIL_CTCWIFE + FABLE_RETAIL_CTCWIFE_MALEVOICE (CTCWife::MarriageEnabledMaleVoice 0x013BAB2C).
Pick-any copies (h12/h13; existing repo opt-ins, no header change): FABLE_RETAIL_STLP_TREE_ERASE_BODY, FABLE_RETAIL_STLP_TREE_POSTINC,
FABLE_RETAIL_STLP_TREE_INSERT_UNIQUE_HINT_BODY, FABLE_RETAIL_STLP_MAP_ORIGINAL_INSERT_BODY, FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27,
FABLE_RETAIL_STLP_RB_GLOBAL_DECREMENT_SIZE_BODY (copies 0x0051AF80 / 0x0051BF90 / 0x004292C0 now EQ).
