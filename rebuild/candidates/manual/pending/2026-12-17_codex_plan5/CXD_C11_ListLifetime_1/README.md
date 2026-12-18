# CXD_C11_ListLifetime_1

Base: e418378613351e2c54cee2ad86bd103e35be612e

The pending checker accepted 38 decisions. Each target is open on this base. These are decisions for a shared STLport model port. No source edits or build claims are included.

## Integration

The insertion and lifetime decisions share caller rows. Apply both groups together with the existing STLport declarations. Coordinate the CTCVillage layout at 0065b400 and 0065b598 with the game class owner. Use the nested GUI types from the named list bindings. The sizes of the sentinel and its nodes do not identify the element type on their own.

Use the base constructor pattern at 00655b33, base destructor at 0066066d and base clear at 0065fe69. The SecuritySweep clear 0065fefc has a separate map decision and is omitted here. Coordinate that existing name when porting the destructor 00660656. For the five invalid-task calls, use the CTCVillage member template with the actual list passed by reference. The receiving remove_if specializations and typed erase bindings identify each list independently.

The push wrappers pass the sentinel to insert. In this representation the sentinel is end(). In particular, correct the old push_front proxy at 0064dae0 when porting 006567ec. FableWin confirms the operation and nested GUI element, and the older STLport signatures use const references.

## Evidence by address

- **00655125**  `?erase@?$list@VSDamageValue@CDrawDamage@NPlayerGui@@V?$allocator@VSDamageValue@CDrawDamage@NPlayerGui@@@std@@@std@@QAE?AU?$_List_iterator@VSDamageValue@CDrawDamage@NPlayerGui@@U?$_Nonconst_traits@VSDamageValue@CDrawDamage@NPlayerGui@@@std@@@2@U32@@Z`  
  The CDrawDamage push caller supplies SDamageValue as in the allocator at 00655b18. CDrawDamage caller 00644ce2 unlinks and frees the selected node and receives a successor iterator.
- **00655a86**  `?pop_front@?$list@VCStatUpdate@CMultiStatBar@NPlayerGui@@V?$allocator@VCStatUpdate@CMultiStatBar@NPlayerGui@@@std@@@std@@QAEXXZ`  
  CMultiStatBar::AddStatUpdate supplies CStatUpdate. Its list base destructor is 0043fd40. Remove the first item through 00646c44 to 00655a86 to 006553d0. one-PDB (fablewin 02105830).
- **00655aa4**  `?pop_front@?$list@VCAutoPickup@CAutoPickupBar@NPlayerGui@@V?$allocator@VCAutoPickup@CAutoPickupBar@NPlayerGui@@@std@@@std@@QAEXXZ`  
  CAutoPickupBar::AddObject supplies CAutoPickup. Its list base destructor is 0043fd80. Remove the first item through 00646dbd to 00655aa4 to 006553fd. one-PDB (fablewin 02105af6).
- **00655ad8**  `??0?$_List_base@V?$CIntelligentPointer@$$CBVCThing@@@@V?$allocator@V?$CIntelligentPointer@$$CBVCThing@@@@@std@@@std@@QAE@ABV?$allocator@V?$CIntelligentPointer@$$CBVCThing@@@@@1@@Z`  
  CDrawPerceivers constructor 0064ed06 creates the sentinel. Its destructor 00441c20 calls the typed CIntelligentPointer<const CThing> clear at 0043f230 and AddPerceivingThing at 0064a2db uses that same list element.
- **00655ba9**  `??0?$_List_base@VCStatUpdate@CMultiStatBar@NPlayerGui@@V?$allocator@VCStatUpdate@CMultiStatBar@NPlayerGui@@@std@@@std@@QAE@ABV?$allocator@VCStatUpdate@CMultiStatBar@NPlayerGui@@@1@@Z`  
  CMultiStatBar::AddStatUpdate supplies CStatUpdate. Its list base destructor is 0043fd40. The 006543af constructor initializes the sentinel at this address.
- **00655be9**  `??0?$_List_base@VCAutoPickup@CAutoPickupBar@NPlayerGui@@V?$allocator@VCAutoPickup@CAutoPickupBar@NPlayerGui@@@std@@@std@@QAE@ABV?$allocator@VCAutoPickup@CAutoPickupBar@NPlayerGui@@@1@@Z`  
  CAutoPickupBar::AddObject supplies CAutoPickup. Its list base destructor is 0043fd80. The 006543ff constructor initializes the sentinel at this address.
- **00655f36**  `?push_back@?$list@VCStatUpdate@CMultiStatBar@NPlayerGui@@V?$allocator@VCStatUpdate@CMultiStatBar@NPlayerGui@@@std@@@std@@QAEXABVCStatUpdate@CMultiStatBar@NPlayerGui@@@Z`  
  CMultiStatBar::AddStatUpdate supplies CStatUpdate. Its list base destructor is 0043fd40. The insert chain is 00647457 to 00655f36 to 00655b84 to 00655495. Pass the sentinel itself, which is end().
- **00655f62**  `?push_back@?$list@VCAutoPickup@CAutoPickupBar@NPlayerGui@@V?$allocator@VCAutoPickup@CAutoPickupBar@NPlayerGui@@@std@@@std@@QAEXABVCAutoPickup@CAutoPickupBar@NPlayerGui@@@Z`  
  CAutoPickupBar::AddObject supplies CAutoPickup. Its list base destructor is 0043fd80. The insert chain is 00647511 to 00655f62 to 00655bc4 to 006554bd. Pass the sentinel itself, which is end().
- **0065602f**  `?_M_create_node@?$list@VCChangeText@CStatBar@NPlayerGui@@V?$allocator@VCChangeText@CStatBar@NPlayerGui@@@std@@@std@@IAEPAU?$_List_node@VCChangeText@CStatBar@NPlayerGui@@@2@ABVCChangeText@CStatBar@NPlayerGui@@@Z`  
  CStatBar::AddChangeText constructs the nested class. Ego_r at 006980ad confirms the type. The node is 0x2c bytes. The insert chain is 0064dae0 to 006567ec to 00656239 to 0065602f to 0065564b. Placement copy starts at +8.
- **006561c8**  `?push_back@?$list@VCEnginePrimitive2DText@@V?$allocator@VCEnginePrimitive2DText@@@std@@@std@@QAEXABVCEnginePrimitive2DText@@@Z`  
  CDraw2DText::AddText supplies CEnginePrimitive2DText. The create helper also names the type. The insert chain is 0064b6da to 006561c8 to 0065600a to 00655c86. Pass the sentinel itself, which is end(). one-PDB (fablewin 02104d47).
- **006567ec**  `?push_back@?$list@VCChangeText@CStatBar@NPlayerGui@@V?$allocator@VCChangeText@CStatBar@NPlayerGui@@@std@@@std@@QAEXABVCChangeText@CStatBar@NPlayerGui@@@Z`  
  CStatBar::AddChangeText constructs the nested class. Ego_r at 006980ad confirms the type. The node is 0x2c bytes. The insert chain is 0064dae0 to 006567ec to 00656239 to 0065602f to 0065564b. Pass the sentinel itself, which is end(). The old push_front proxy would require the extra begin() load. FableWin 021052c2 also uses push_back.
- **0065f1ad**  `??0?$_List_base@V?$CIntelligentPointer@VCThingBuilding@@@@V?$allocator@V?$CIntelligentPointer@VCThingBuilding@@@@@std@@@std@@QAE@ABV?$allocator@V?$CIntelligentPointer@VCThingBuilding@@@@@1@@Z`  
  CTCVillage +0x28 is the CThingBuilding list per 0065b400, 0065b598 and typed list insertion. Initialize the sentinel with the allocator reference as in 00655b33.
- **0065f1c8**  `??1?$_List_base@V?$CIntelligentPointer@VCThingBuilding@@@@V?$allocator@V?$CIntelligentPointer@VCThingBuilding@@@@@std@@@std@@QAE@XZ`  
  CTCVillage +0x28 is the CThingBuilding list per 0065b400, 0065b598 and typed list insertion. Clear and free the sentinel as in 0066066d.
- **0065f1df**  `??0?$_List_base@V?$CIntelligentPointer@VCThingObject@@@@V?$allocator@V?$CIntelligentPointer@VCThingObject@@@@@std@@@std@@QAE@ABV?$allocator@V?$CIntelligentPointer@VCThingObject@@@@@1@@Z`  
  CTCVillage +0x3c is the CThingObject list per 0065b400, 0065b598 and typed list insertion. Initialize the sentinel with the allocator reference as in 00655b33.
- **0065f1fa**  `??1?$_List_base@V?$CIntelligentPointer@VCThingObject@@@@V?$allocator@V?$CIntelligentPointer@VCThingObject@@@@@std@@@std@@QAE@XZ`  
  CTCVillage +0x3c is the CThingObject list per 0065b400, 0065b598 and typed list insertion. Clear and free the sentinel as in 0066066d.
- **0065f211**  `??0?$_List_base@V?$CIntelligentPointer@VCThingTrackNode@@@@V?$allocator@V?$CIntelligentPointer@VCThingTrackNode@@@@@std@@@std@@QAE@ABV?$allocator@V?$CIntelligentPointer@VCThingTrackNode@@@@@1@@Z`  
  CTCVillage +0x48 is the CThingTrackNode list per 0065b400, 0065b598 and typed list insertion. Initialize the sentinel with the allocator reference as in 00655b33.
- **0065f22c**  `??1?$_List_base@V?$CIntelligentPointer@VCThingTrackNode@@@@V?$allocator@V?$CIntelligentPointer@VCThingTrackNode@@@@@std@@@std@@QAE@XZ`  
  CTCVillage +0x48 is the CThingTrackNode list per 0065b400, 0065b598 and typed list insertion. Clear and free the sentinel as in 0066066d.
- **0065f243**  `??0?$_List_base@V?$CCountedPointer@VCVillageTaskTorch@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskTorch@@@@@std@@@std@@QAE@ABV?$allocator@V?$CCountedPointer@VCVillageTaskTorch@@@@@1@@Z`  
  CTCVillage +0x4c is the CVillageTaskTorch list per 0065b400, 0065b598 and typed list insertion. Initialize the sentinel with the allocator reference as in 00655b33.
- **0065f25e**  `??0?$_List_base@V?$CCountedPointer@VCVillageTaskHorn@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskHorn@@@@@std@@@std@@QAE@ABV?$allocator@V?$CCountedPointer@VCVillageTaskHorn@@@@@1@@Z`  
  CTCVillage +0x50 is the CVillageTaskHorn list per 0065b400, 0065b598 and typed list insertion. Initialize the sentinel with the allocator reference as in 00655b33.
- **0065f279**  `??0?$_List_base@V?$CCountedPointer@VCVillageTaskPatrol@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskPatrol@@@@@std@@@std@@QAE@ABV?$allocator@V?$CCountedPointer@VCVillageTaskPatrol@@@@@1@@Z`  
  CTCVillage +0x54 is the CVillageTaskPatrol list per 0065b400, 0065b598 and typed list insertion. Initialize the sentinel with the allocator reference as in 00655b33.
- **0065f294**  `??0?$_List_base@V?$CCountedPointer@VCVillageTaskPickCrops@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskPickCrops@@@@@std@@@std@@QAE@ABV?$allocator@V?$CCountedPointer@VCVillageTaskPickCrops@@@@@1@@Z`  
  CTCVillage +0x58 is the CVillageTaskPickCrops list per 0065b400, 0065b598 and typed list insertion. Initialize the sentinel with the allocator reference as in 00655b33.
- **0065f2af**  `??0?$_List_base@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@@std@@@std@@QAE@ABV?$allocator@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@@1@@Z`  
  CTCVillage +0x5c is the CVillageTaskSecuritySweep list per 0065b400, 0065b598 and typed list insertion. Initialize the sentinel with the allocator reference as in 00655b33.
- **0065f2ca**  `??0?$_List_base@V?$CCountedPointer@VCVillageTaskCarryCrate@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskCarryCrate@@@@@std@@@std@@QAE@ABV?$allocator@V?$CCountedPointer@VCVillageTaskCarryCrate@@@@@1@@Z`  
  CTCVillage +0x60 is the CVillageTaskCarryCrate list per 0065b400, 0065b598 and typed list insertion. Initialize the sentinel with the allocator reference as in 00655b33.
- **0065f2e5**  `??0?$_List_base@V?$CIntelligentPointer@VCThingMarker@@@@V?$allocator@V?$CIntelligentPointer@VCThingMarker@@@@@std@@@std@@QAE@ABV?$allocator@V?$CIntelligentPointer@VCThingMarker@@@@@1@@Z`  
  CTCVillage +0x70 is the CThingMarker list per 0065b400, 0065b598 and typed list insertion. Initialize the sentinel with the allocator reference as in 00655b33.
- **0065f300**  `??1?$_List_base@V?$CIntelligentPointer@VCThingMarker@@@@V?$allocator@V?$CIntelligentPointer@VCThingMarker@@@@@std@@@std@@QAE@XZ`  
  CTCVillage +0x70 is the CThingMarker list per 0065b400, 0065b598 and typed list insertion. Clear and free the sentinel as in 0066066d.
- **0065fe38**  `?clear@?$_List_base@V?$CCountedPointer@VCVillageTaskTorch@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskTorch@@@@@std@@@std@@QAEXXZ`  
  CTCVillage +0x4c is the CVillageTaskTorch list per 0065b400, 0065b598 and typed list insertion. The destructor calls 006605fa to 0065fe38. Destroy counted values and reset both sentinel links as in 0065fe69.
- **0065fe9a**  `?clear@?$_List_base@V?$CCountedPointer@VCVillageTaskPatrol@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskPatrol@@@@@std@@@std@@QAEXXZ`  
  CTCVillage +0x54 is the CVillageTaskPatrol list per 0065b400, 0065b598 and typed list insertion. The destructor calls 00660628 to 0065fe9a. Destroy counted values and reset both sentinel links as in 0065fe69.
- **0065fecb**  `?clear@?$_List_base@V?$CCountedPointer@VCVillageTaskPickCrops@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskPickCrops@@@@@std@@@std@@QAEXXZ`  
  CTCVillage +0x58 is the CVillageTaskPickCrops list per 0065b400, 0065b598 and typed list insertion. The destructor calls 0066063f to 0065fecb. Destroy counted values and reset both sentinel links as in 0065fe69.
- **006605fa**  `??1?$_List_base@V?$CCountedPointer@VCVillageTaskTorch@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskTorch@@@@@std@@@std@@QAE@XZ`  
  CTCVillage +0x4c is the CVillageTaskTorch list per 0065b400, 0065b598 and typed list insertion. Clear and free the sentinel as in 0066066d.
- **00660611**  `??1?$_List_base@V?$CCountedPointer@VCVillageTaskHorn@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskHorn@@@@@std@@@std@@QAE@XZ`  
  CTCVillage +0x50 is the CVillageTaskHorn list per 0065b400, 0065b598 and typed list insertion. Clear and free the sentinel as in 0066066d.
- **00660628**  `??1?$_List_base@V?$CCountedPointer@VCVillageTaskPatrol@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskPatrol@@@@@std@@@std@@QAE@XZ`  
  CTCVillage +0x54 is the CVillageTaskPatrol list per 0065b400, 0065b598 and typed list insertion. Clear and free the sentinel as in 0066066d.
- **0066063f**  `??1?$_List_base@V?$CCountedPointer@VCVillageTaskPickCrops@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskPickCrops@@@@@std@@@std@@QAE@XZ`  
  CTCVillage +0x58 is the CVillageTaskPickCrops list per 0065b400, 0065b598 and typed list insertion. Clear and free the sentinel as in 0066066d.
- **00660656**  `??1?$_List_base@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@@std@@@std@@QAE@XZ`  
  CTCVillage +0x5c is the CVillageTaskSecuritySweep list per 0065b400, 0065b598 and typed list insertion. Clear and free the sentinel as in 0066066d.
- **0066106d**  `??$ClearOutInvalidTasks@VCVillageTaskTorch@@@CTCVillage@@ABEXAAV?$list@V?$CCountedPointer@VCVillageTaskTorch@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskTorch@@@@@std@@@std@@@Z`  
  CTCVillage +0x4c is the CVillageTaskTorch list per 0065b400, 0065b598 and typed list insertion. The invalid-task helper passes the list to its typed remove_if with an empty CIsNotValid predicate. Calls 0065be32 to 0066106d to 006603a0. one-PDB (fablewin 02175450).
- **0066107f**  `??$ClearOutInvalidTasks@VCVillageTaskHorn@@@CTCVillage@@ABEXAAV?$list@V?$CCountedPointer@VCVillageTaskHorn@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskHorn@@@@@std@@@std@@@Z`  
  CTCVillage +0x50 is the CVillageTaskHorn list per 0065b400, 0065b598 and typed list insertion. The invalid-task helper passes the list to its typed remove_if with an empty CIsNotValid predicate. Calls 0065be32 to 0066107f to 006603dd. one-PDB (fablewin 0217546c).
- **00661091**  `??$ClearOutInvalidTasks@VCVillageTaskPatrol@@@CTCVillage@@ABEXAAV?$list@V?$CCountedPointer@VCVillageTaskPatrol@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskPatrol@@@@@std@@@std@@@Z`  
  CTCVillage +0x54 is the CVillageTaskPatrol list per 0065b400, 0065b598 and typed list insertion. The invalid-task helper passes the list to its typed remove_if with an empty CIsNotValid predicate. Calls 0065be32 to 00661091 to 0066041a. one-PDB (fablewin 02175488).
- **006610a3**  `??$ClearOutInvalidTasks@VCVillageTaskPickCrops@@@CTCVillage@@ABEXAAV?$list@V?$CCountedPointer@VCVillageTaskPickCrops@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskPickCrops@@@@@std@@@std@@@Z`  
  CTCVillage +0x58 is the CVillageTaskPickCrops list per 0065b400, 0065b598 and typed list insertion. The invalid-task helper passes the list to its typed remove_if with an empty CIsNotValid predicate. Calls 0065be32 to 006610a3 to 00660457. one-PDB (fablewin 021754a4).
- **006610b5**  `??$ClearOutInvalidTasks@VCVillageTaskSecuritySweep@@@CTCVillage@@ABEXAAV?$list@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@V?$allocator@V?$CCountedPointer@VCVillageTaskSecuritySweep@@@@@std@@@std@@@Z`  
  CTCVillage +0x5c is the CVillageTaskSecuritySweep list per 0065b400, 0065b598 and typed list insertion. The invalid-task helper passes the list to its typed remove_if with an empty CIsNotValid predicate. Calls 0065be32 to 006610b5 to 00660494. one-PDB (fablewin 021754c0).

## LEFT

None.
