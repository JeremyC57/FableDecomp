# NE3_SLOT_1: 45 unreferenced one-body rows take their researched names (class-table slots, CIntelligentPointer operator=, libpk list forwarders)

45 rows, 45 tracker moves: 12 standin -> agree_pdb, 33 standin -> agree_descriptive (17 with a descriptive line, 16 with a placement line).

**Problem.** Each row carried a stand-in spelling (`?Get@T@@`, `?Hook@T@@`, `??4CIntelligentPointer@@`, `?IsNewDestinationGoingToResetNavigation@CTCCreatureNavigation@@`)
that many addresses share. No landed row binds these addresses, so only the rows themselves change.

**Names.** From the reviewed research list NR3 (link_first/agents/NR/NR3/PROPOSALS.tsv).
- Class-table slots (12): the retail RTTI vftable of the class holds the row; Ego_r.pdb and FableWin.pdb list the method.
- CIntelligentPointer<T>::operator= (17): all instances are byte-identical and unreferenced. For 16 rows FableWin.pdb proves the name in the object of
  the retail neighbours, but not which copy: they get placement_guesses.tsv lines and count as descriptive. 0x006B2550 is in no PDB set (descriptive).
- libpk PKCTRList<T>::Remove / Find (14): the list table slot fixes the member, the landed forwarders of the same table fix the item type (descriptive, vendor rule).
  0x00C151E0 sits in table 0x012B2848, which the CEvent ruling of 2026-12-20 already calls the evidenced CEvent table; the contested destructor 0x00C2CD90 is not touched.
- DirectShow (2): renbase.h members at the header's slot (descriptive, SDK).

**Edit.** Shared headers throughout, no header changed. Classes without a shared header are declared over the shared base with the one member the row
defines (form of GEN_VSLOT_1): CTCActionUseKickChicken, CTCCarriedActionUseLamp / Food / Potion, CTCActionUseBuyOrSteal, CTCCreatureItemLevitationNymph,
CTCCameraPointScripted, CTCSimpleAppearanceMorph. 0x0055AD30 (CClickable::OnRightUnclicked) is left out: it shares its name with 0x00C102B0, both go in a
later kit.

**placement_guesses.tsv** has no kit table, so the file is staged whole in FILES.tsv (as P4B_R13A to R20B did): 16 lines appended, nothing else changed. If the
file moved before landing, append the same lines (stage copy) and refresh its FILES.tsv line.

**Tests.** Unchanged: they link nothing of the row.

## Proven (12)
| address | name | evidence |
|---|---|---|
| 0x004DAC5E | `?IsToActuallyUseActionUseAsIntendedGoddammitWeReallyHaveGotOurselvesInAMess@CTCActionUseKickChicken@@UBE_NXZ` | RTTI class table 0x0123f80c slot 31; same class table in Ego_r.pdb gives this method, aligned on the nearest landed PDB-named slots |
| 0x004DACAA | `?IsUsableWhileThingPerformingAction@CTCCarriedActionUseLamp@@UBE_NXZ` | RTTI class table 0x0123f91c slot 30; same class table in Ego_r.pdb gives this method, aligned on the nearest landed PDB-named slots |
| 0x004DADCA | `?IsUsableWhileThingPerformingAction@CTCCarriedActionUseFood@@UBE_NXZ` | RTTI class table 0x0123fcd4 slot 30; same class table in Ego_r.pdb gives this method, aligned on the nearest landed PDB-named slots |
| 0x004DAE1D | `?IsUsableWhileThingPerformingAction@CTCCarriedActionUsePotion@@UBE_NXZ` | RTTI class table 0x0123fde4 slot 30; same class table in Ego_r.pdb gives this method, aligned on the nearest landed PDB-named slots |
| 0x004DE73E | `?GetMaxNumItems@CTCCreatureItemLevitationNymph@@MBEJXZ` | RTTI class table 0x012415f4 slot 30; same class table in Ego_r.pdb gives this method, aligned on the nearest landed PDB-named slots |
| 0x00554130 | `?ChangeGraphic@CMorphingSprite@NUISystem@@MAEXKM@Z` | RTTI class table 0x0124a49c slot 151; same class table in Ego_r.pdb gives this method, aligned on the nearest landed PDB-named slots |
| 0x00554140 | `?UpdateMorph@CMorphingSprite@NUISystem@@MAEXM@Z` | RTTI class table 0x0124a49c slot 150; same class table in Ego_r.pdb gives this method, aligned on the nearest landed PDB-named slots |
| 0x00555100 | `?SetGraphicIndex@CMorphingSprite@NUISystem@@UAEXK@Z` | RTTI class table 0x0124a49c slot 145; same class table in Ego_r.pdb gives this method, aligned on the nearest landed PDB-named slots |
| 0x00555110 | `?GetGRaphicIndices@CMorphingSprite@NUISystem@@UAEAAV?$map@KKU?$less@K@std@@V?$allocator@U?$pair@$$CBKK@std@@@2@@std@@XZ` | RTTI class table 0x0124a49c slot 149; same class table in Ego_r.pdb gives this method, aligned on the nearest landed PDB-named slots |
| 0x007275B0 | `?GetMeshTextureMorphs@CTCSimpleAppearanceMorph@@UBEPAVCMeshMorphSet@CTCAppearanceMorphBase@@XZ` | RTTI class table 0x012664a4 slot 29; same class table in Ego_r.pdb gives this method, aligned on the nearest landed PDB-named slots |
| 0x0072A610 | `?OnActionUse@CTCActionUseBuyOrSteal@@UAEXAAVCThing@@@Z` | RTTI class table 0x0126679c slot 28; same class table in Ego_r.pdb gives this method, aligned on the nearest landed PDB-named slots |
| 0x0075EDF0 | `?GetCameraPointType@CTCCameraPointScripted@@UBE?AW4ECameraPointType@@XZ` | RTTI class table 0x01269c84 slot 28; same class table in Ego_r.pdb gives this method, aligned on the nearest landed PDB-named slots |

## Placed (16)
| address | name | evidence |
|---|---|---|
| 0x00668C70 | `??4?$CIntelligentPointer@$$CBVCThingCreatureBase@@@@QAEAAV0@ABV0@@Z` | FableWin.pdb thing_creature_base.obj, the object of the retail neighbours, lists this name; 2 copies listed there (CThingCreatureBase landed 0x00668b80), 1 unplaced |
| 0x0066C110 | `??4?$CIntelligentPointer@VCThingSoundEmitter@@@@QAEAAV0@ABV0@@Z` | FableWin.pdb tc_sound_player.obj, the object of the retail neighbours, lists this name; 1 copy listed there, 1 unplaced |
| 0x006892C0 | `??4?$CIntelligentPointer@$$CBVCThingPlayerCreature@@@@QAEAAV0@ABV0@@Z` | FableWin.pdb input_process_control_spirit.obj, the object of the retail neighbours, lists this name; 1 copy listed there, 1 unplaced |
| 0x0069C480 | `??4?$CIntelligentPointer@$$CBVCThingGameObject@@@@QAEAAV0@ABV0@@Z` | FableWin.pdb game_camera_manager.obj, the object of the retail neighbours, lists this name; 1 copy listed there, 1 unplaced |
| 0x006A6AD0 | `??4?$CIntelligentPointer@VCThingPhysical@@@@QAEAAV0@ABV0@@Z` | FableWin.pdb thing_physical.obj, the object of the retail neighbours, lists this name; 1 copy listed there, 1 unplaced |
| 0x00718890 | `??4?$CIntelligentPointer@VCScriptGameResourceObjectScriptedThing@@@@QAEAAV0@ABV0@@Z` | FableWin.pdb tc_scripted_control.obj, the object of the retail neighbours, lists this name; 1 copy listed there, 1 unplaced |
| 0x00861800 | `??4?$CIntelligentPointer@$$CBVCThingTrackNode@@@@QAEAAV0@ABV0@@Z` | FableWin.pdb village_tasks.obj, the object of the retail neighbours, lists this name; 1 copy listed there, 1 unplaced |
| 0x00918FB0 | `??4?$CIntelligentPointer@VCThingGameObject@@@@QAEAAV0@ABV0@@Z` | FableWin.pdb ai_state_group_gaze_out_of_window.obj, the object of the retail neighbours, lists this name; 1 copy listed there, 1 unplaced |
| 0x00936770 | `??4?$CIntelligentPointer@VCThingDeadCreature@@@@QAEAAV0@ABV0@@Z` | FableWin.pdb ai_state_group_minion_react_to_corpse.obj, the object of the retail neighbours, lists this name; 1 copy listed there, 1 unplaced |
| 0x0093E830 | `??4?$CIntelligentPointer@VCVillageTaskTorch@@@@QAEAAV0@ABV0@@Z` | FableWin.pdb ai_state_group_vt_torch.obj, the object of the retail neighbours, lists this name; 1 copy listed there, 1 unplaced |
| 0x0093ED60 | `??4?$CIntelligentPointer@VCVillageTaskPatrol@@@@QAEAAV0@ABV0@@Z` | FableWin.pdb ai_state_group_vt_patrol.obj, the object of the retail neighbours, lists this name; 1 copy listed there, 1 unplaced |
| 0x0093FA50 | `??4?$CIntelligentPointer@VCVillageTaskSecuritySweep@@@@QAEAAV0@ABV0@@Z` | FableWin.pdb ai_state_group_vt_security_sweep.obj, the object of the retail neighbours, lists this name; 1 copy listed there, 1 unplaced |
| 0x00940550 | `??4?$CIntelligentPointer@VCVillageTaskPickCrops@@@@QAEAAV0@ABV0@@Z` | FableWin.pdb ai_state_group_vt_pick_crops.obj, the object of the retail neighbours, lists this name; 1 copy listed there, 1 unplaced |
| 0x009407A0 | `??4?$CIntelligentPointer@VCVillageTaskHorn@@@@QAEAAV0@ABV0@@Z` | FableWin.pdb ai_state_group_vt_horn.obj, the object of the retail neighbours, lists this name; 1 copy listed there, 1 unplaced |
| 0x00943A60 | `??4?$CIntelligentPointer@VCVillageTaskCarryCrate@@@@QAEAAV0@ABV0@@Z` | FableWin.pdb ai_state_group_work_in_warehouse.obj, the object of the retail neighbours, lists this name; 1 copy listed there, 1 unplaced |
| 0x00945D80 | `??4?$CIntelligentPointer@$$CBVCThingBuilding@@@@QAEAAV0@ABV0@@Z` | FableWin.pdb ai_state_group_sit_for_meal.obj, the object of the retail neighbours, lists this name; 1 copy listed there, 1 unplaced |

## Descriptive (17)
| address | name | evidence |
|---|---|---|
| 0x006B2550 | `??4?$CIntelligentPointer@VCThingMarker@@@@QAEAAV0@ABV0@@Z` | predecessor 0x006b2500 is the constructor taking CThingMarker*; CAtmosProcess::PRainPlayer has the type |
| 0x00A3BCE0 | `?OnReceiveFirstSample@CBaseRenderer@@UAEXPAUIMediaSample@@@Z` | DirectShow base classes (strmbase) renbase.h: empty inline body with one argument |
| 0x00A3BCF0 | `?PrepareRender@CBaseRenderer@@UAEXXZ` | DirectShow base classes (strmbase) renbase.h: empty inline body |
| 0x00C0F400 | `?Remove@?$PKCTRList@UCDriverGroup@@@@UAEXPAUCDriverGroup@@@Z` | libpk list table 0x012b2308 slot 8; the slot is Remove in the landed rows 0x00c09be0 / 0x00c09c00 and in PKCTRList.h |
| 0x00C151E0 | `?Remove@?$PKCTRList@UCEvent@@@@UAEXPAUCEvent@@@Z` | libpk list table 0x012b2848 slot 8; the slot is Remove in the landed rows 0x00c09be0 / 0x00c09c00 and in PKCTRList.h |
| 0x00C236A0 | `?Remove@?$PKCTRList@VCSoundControl@@@@UAEXPAVCSoundControl@@@Z` | libpk list table 0x012b3978 slot 8; the slot is Remove in the landed rows 0x00c09be0 / 0x00c09c00 and in PKCTRList.h |
| 0x00C238C0 | `?Remove@?$PKCTRList@UCSoundEventEntry@@@@UAEXPAUCSoundEventEntry@@@Z` | libpk list table 0x012b39f8 slot 8; the slot is Remove in the landed rows 0x00c09be0 / 0x00c09c00 and in PKCTRList.h |
| 0x00C2AD60 | `?Remove@?$PKCTRList@UCSoundResource@@@@UAEXPAUCSoundResource@@@Z` | libpk list table 0x012b4190 slot 8; the slot is Remove in the landed rows 0x00c09be0 / 0x00c09c00 and in PKCTRList.h |
| 0x00C2AE70 | `?Remove@?$PKCTRList@UCResourceEntry@@@@UAEXPAUCResourceEntry@@@Z` | libpk list table 0x012b41d0 slot 8; the slot is Remove in the landed rows 0x00c09be0 / 0x00c09c00 and in PKCTRList.h |
| 0x00C2AF60 | `?Find@?$PKCTRList@UCGridCursor@@@@UAEPAUCGridCursor@@PBU2@@Z` | libpk list table 0x012b4210 slot 7; the slot is Find in the landed rows 0x00c09be0 / 0x00c09c00 and in PKCTRList.h |
| 0x00C2C010 | `?Remove@?$PKCTRList@VCSoundEmitter@@@@UAEXPAVCSoundEmitter@@@Z` | libpk list table 0x012b44c8 slot 8; the slot is Remove in the landed rows 0x00c09be0 / 0x00c09c00 and in PKCTRList.h |
| 0x00C2DD10 | `?Find@?$PKCTRList@UCSegment@@@@UAEPAUCSegment@@PBU2@@Z` | libpk list table 0x012b4740 slot 7; the slot is Find in the landed rows 0x00c09be0 / 0x00c09c00 and in PKCTRList.h |
| 0x00C36800 | `?Remove@?$PKCTRList@VCAmbientEmitter@@@@UAEXPAVCAmbientEmitter@@@Z` | libpk list table 0x012b50f0 slot 8; the slot is Remove in the landed rows 0x00c09be0 / 0x00c09c00 and in PKCTRList.h |
| 0x00C37F90 | `?Find@?$PKCTRList@VCAmbientSource@@@@UAEPAVCAmbientSource@@PBV2@@Z` | libpk list table 0x012b5298 slot 7; the slot is Find in the landed rows 0x00c09be0 / 0x00c09c00 and in PKCTRList.h |
| 0x00C37FB0 | `?Remove@?$PKCTRList@VCAmbientSource@@@@UAEXPAVCAmbientSource@@@Z` | libpk list table 0x012b5298 slot 8; the slot is Remove in the landed rows 0x00c09be0 / 0x00c09c00 and in PKCTRList.h |
| 0x00C45160 | `?Remove@?$PKCTRList@VCAmbientEvent@@@@UAEXPAVCAmbientEvent@@@Z` | libpk list table 0x012b7bc8 slot 8; the slot is Remove in the landed rows 0x00c09be0 / 0x00c09c00 and in PKCTRList.h |
| 0x00C46A30 | `?Remove@?$PKCTRList@USRegionNode@@@@UAEXPAUSRegionNode@@@Z` | libpk list table 0x012b7d68 slot 8; the slot is Remove in the landed rows 0x00c09be0 / 0x00c09c00 and in PKCTRList.h |

## Landing
- Queue subject: `land: 45 unreferenced class-table, CIntelligentPointer and libpk list rows take their researched names, 45 tracker moves (kit NE3_SLOT_1)`
- Body: `12 class-table methods take their PDB names; 16 CIntelligentPointer operator= copies take FableWin.pdb names as recorded placement guesses; 14 libpk list forwarders, 2 DirectShow hooks and one operator= take descriptive names. No other row binds these addresses.`
