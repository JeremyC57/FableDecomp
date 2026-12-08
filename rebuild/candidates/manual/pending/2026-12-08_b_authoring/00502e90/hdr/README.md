# 00502E90 overlay (B12A run 10): five add-only opt-ins re-ported onto today's repo headers
Source of the text: pending/2026-11-20_p25_open/00502e90/p25S/hdr.diff (wfE10 / chunk 879 opt-ins), applied with `patch` onto copies of
the CURRENT repo headers (offsets only, CThingBuilding fuzz 2; diff = additions only, default branch token-identical). pin_asserts: 0 pinned.
- engine/CTCBuyableHouse.h  FABLE_RETAIL_CTCBUYABLEHOUSE_GETPDEF: inline GetPDef() (Ego_r / FableWin ?GetPDef@CTCBuyableHouse@@QBE?AV?$CDefPointer@$$CBVCBuyableHouseDef@@@@XZ; retail 0x005033F4).
- engine/CTCVillage.h       FABLE_RETAIL_CTCVILLAGE_GAYVILLAGERS: decl GetNumberOfGayVillagers() const (Ego_r ?GetNumberOfGayVillagers@CTCVillage@@QBEJXZ, 0x00658F41).
- engine/CThingAICreature.h FABLE_RETAIL_CTHINGAICREATURE_RELATIONS: inline Set/Get Home/Work/Father/Mother/Spouse (Ego_r / FableWin names; retail 0x005052AC + COMDATs 0x00512210..0x00512350).
- engine/CThingBuilding.h   FABLE_RETAIL_CTHINGBUILDING_RESIDENCY: decl GetIsAvailableForResidency() const (FableWin QBE spelling bound to 0x0082E0E0).
- engine/CThingCreatureDef.h FABLE_RETAIL_CTHINGCREATUREDEF_SEX_TYPED: Sex / CreatureType typed ESex / ECreatureType (Ego_r types; same offsets).
None of these five headers appears in rebuild/candidates/manual/COORDINATION_CLAIMS.tsv (grepped run 10) or DO_NOT_TOUCH.txt.
