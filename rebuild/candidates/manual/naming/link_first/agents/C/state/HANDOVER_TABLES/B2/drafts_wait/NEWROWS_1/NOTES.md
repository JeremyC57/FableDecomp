# NEWROWS_1: drafts for five functions without a row, and two rows beside them

State: drafts, no kit. Base: FullDecomp-C 4bd67db06b. The bytes column of `NEW_ROWS.tsv` is not filled, and no file here holds bytes of the game. All sources are plain C++ on the shared headers, compiled with `/O2 /Oy`.

| Address | Function | Length | Row at the base | Source |
|---|---|---|---|---|
| 0x00778DE0 | `CTCDNavigationSeed::Create` | 94 | none | own file |
| 0x00778E40 | `CThing::GetTCDriver<CTCDNavigationSeed>` | 28 | none | thin row of 0x00778DE0 |
| 0x007E8980 | `CTCDCameraPoint::Create` | 94 | none | own file |
| 0x007E89E0 | `CThing::GetTCDriver<CTCDCameraPoint>` | 28 | none | thin row of 0x007E8980 |
| 0x0082CFD0 | `CThingBuilding::ConstructFromParams` | 36 | none | thin row of 0x0082D920 |
| 0x0082D920 | `CThingBuilding::Create` | 153 | yes | now also defines 0x0082CFD0 |
| 0x007E8870 | `CTCDCameraPoint::Construct` | 127 | yes | shared headers instead of five local classes |

## Names

| Address | Name | PDBs | Source line in FableWin.pdb |
|---|---|---|---|
| 0x00778DE0 | `?Create@CTCDNavigationSeed@@SIPAVCThing@@JABVC3DVector@@@Z` | Ego_r, FableWin, Ego_d | tcd_navigation_seed.cpp 16-40 |
| 0x00778E40 | `??$GetTCDriver@VCTCDNavigationSeed@@@CThing@@QAE_NPAPAVCTCDNavigationSeed@@@Z` | FableWin, Ego_d | thing.tpl 91-98 |
| 0x007E8980 | `?Create@CTCDCameraPoint@@SIPAVCThing@@JABVC3DVector@@@Z` | Ego_r, FableWin, Ego_d | tcd_camera_points.cpp 19-44 |
| 0x007E89E0 | `??$GetTCDriver@VCTCDCameraPoint@@@CThing@@QAE_NPAPAVCTCDCameraPoint@@@Z` | FableWin, Ego_d | thing.tpl 91-98 |
| 0x0082CFD0 | `?ConstructFromParams@CThingBuilding@@QAE_NJABVC3DVector@@JABVCCharString@@@Z` | Ego_r, FableWin, Ego_d | thing_building.cpp 43-45 |
| 0x0082D920 | `?Create@CThingBuilding@@SIPAV1@JABVC3DVector@@JABVCCharString@@@Z` | Ego_r, FableWin, Ego_d | thing_building.cpp 122-141 |
| 0x007E8870 | `?Construct@CTCDCameraPoint@@AAEXABVC3DVector@@@Z` | Ego_r, FableWin, Ego_d | tcd_camera_points.cpp 48-51 |

Why the names belong to these addresses:

- **0x00778DE0** stands behind `Construct` 0x00778D60, which it calls, and tests bit 88 of the components of the thing. Slot 21 (`GetInterfaceType`) of the class table 0x0123B944 of `CTCDNavigationSeed` returns 88.
- **0x007E8980** is the only caller of `Construct` 0x007E8870 and tests bit 62. Slot 21 of the class table 0x0123EC3C of `CTCDCameraPoint` returns 62.
- **0x00778E40 and 0x007E89E0** test the same two bits and hand out the driver at +0x5C. Each stands directly behind its `Create`.
- **0x0082CFD0** calls `CThingGameObject::ConstructFromParams` with the fixed arguments that `Create` 0x0082D920 passes in place. FableWin.pdb has it as function 1 of `thing_building.obj`; its first caller there is `Create`, function 7.

No call or jump in Fable.exe goes to one of the five functions without a row, and no word of the file holds one of their addresses.

## What is expanded where

- `Create` 0x0082D920 expands `ConstructFromParams`; both stand in one file. FableWin.pdb gives the function lines of a `.cpp` file, so its home is strong and the header only declares it. At the base `CThingBuilding.h` has the body in the class.
- Each of the two other `Create` functions expands its instance of `GetTCDriver`. The compiler writes the instance into the same object by itself, pick-any.
- `CThing::GetPCurrentThingManager` and `CThingManager::GetWorldMap` are expanded in both, as inline functions of the shared headers.

## Headers (`HEADERS.diff`)

- `CTCDNavigationSeed.h`: switch `FABLE_RETAIL_CTCDNAVIGATIONSEED_CREATE`, off by default, declares `Create`.
- `CTCDCameraPoint.h`: switch `FABLE_RETAIL_CTCDCAMERAPOINT_CONSTRUCT` declares `Construct`; switch `FABLE_RETAIL_CTCDCAMERAPOINT_CREATE` declares `Create` and has `StatGetInterfaceType` (FableWin.pdb and Ego_d.pdb) with its body. Both off by default.
- `CThingBuilding.h`: under the existing switch `FABLE_RETAIL_CTHINGBUILDING_CREATE`, `ConstructFromParams` loses its body.

## Checks on the trial objects

- All seven functions are equal to Fable.exe. Every function that the objects reach was compared by the addresses in its own code: 8 functions, none differs.
- Every name that the objects call is the one of its home.
- Access and virtual letters: 7 of 7 objects, 0 names with another letter than in the PDBs.
- Tests: seven, each on the row's own object; none links without it. All pass, also with every freed block filled with 0xDD.
- 15 deliberate errors, each in a copy of a source: all 15 tests failed.
- Not done yet: gate step 6b, readers of the changed headers, `home_change.py`.
