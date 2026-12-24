`*` row of this kit, `+` landed row outside that has the new name already, `!` landed row outside with another name, `at .. ?` call site in a function that is not landed.

| Function | Name at HEAD | New name | Ego_r.pdb | FableWin.pdb | Call sites in Fable.exe |
|---|---|---|---|---|---|
| 0x00619050 | `?resize@CRetailVector_elem28@@QAEXKABUSElement28@@@Z` | `?resize@?$vector@VCUIMiniMapMarker@CTCInventoryMap@@V?$allocator@VCUIMiniMapMarker@CTCInventoryMap@@@std@@@std@@QAEXIABVCUIMiniMapMarker@CTCInventoryMap@@@Z` | none | none | 0x006193B0*, at 0x00619272? |
| 0x00619220 | none | `?resize@?$vector@VCUIMiniMapMarker@CTCInventoryMap@@V?$allocator@VCUIMiniMapMarker@CTCInventoryMap@@@std@@@std@@QAEXI@Z` | 0x00669020 | 0x020D1FB0 | 0x006194A0! |
| 0x006193B0 | `?Resize@CPersistContext_TransferableVector@@UAEXJ@Z` | `?Resize@?$CPersistContext_TransferableVector@VCUIMiniMapMarker@CTCInventoryMap@@@@EAEXJ@Z` | 0x00669340 | 0x020C4D30 | data 0x01257168 |
| 0x00915890 | `?FetchGoods@CAIStateGroup_MoveGoodsBase@@QAE_NV?$CIntelligentPointer@VCThing@@@@MUCLongVector@@PAUCAIFilterBase@@PAVCThing@@@Z` | `?FetchGoods@CAIStateGroup_MoveGoodsBase@@IAE_NV?$CIntelligentPointer@VCThing@@@@MV?$vector@PBVCCharString@@V?$allocator@PBVCCharString@@@std@@@std@@ABVCAIFilterBase@CAIStateGroupBase@@PBVCThing@@@Z` | 0x009393E0 | 0x02BA4820 | 0x00917130*, 0x00943CF0+ |
| 0x00916590 | `??0CCreatureAction_PickUpGoods@@QAE@PAVCThingCreatureBase@@PAVCThing@@ABVCCharString@@@Z` | `??0CCreatureAction_PickUpGoods@@QAE@AAVCThingCreatureBase@@AAVCThing@@ABVCCharString@@@Z` | 0x0093A290 | 0x02BA5340 | 0x00915890* |
