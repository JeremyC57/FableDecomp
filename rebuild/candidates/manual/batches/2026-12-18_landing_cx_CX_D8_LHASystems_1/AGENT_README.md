# CX_D8_LHASystems_1

Base: 07968540337efc1fb4d0a764f26c6f97eca74f24

## Scope and evidence

The retail function pointers in the two concrete tables line up with the CAtmosSystem and CMusicSystem slots in FableWin and Ego_r. CSoundSystemOwner.h and the getters at 00c0a580 and 00c0a570 link the existing implementation names to those interfaces. The concrete names remain descriptive. The eight unwind records retain their parent symbols.

| Address | Name | Basis | Evidence |
| --- | --- | --- | --- |
| 00c14820 | `PKCDeferredBank::SetMapBlendTime` | `one-source:LHA::CAtmosSystem::SetMapBlendTime, FableWin TPI 70afa and Ego_r 62bce, slot 7` | Slot 7 at 012b29f8 matches the LHA::CAtmosSystem declaration. Sets the registry blend time at +0xc8. 00c14e40 installs the table. CSoundSystemOwner.h associates PKCDeferredBank with the atmosphere options. The getter 00c0a580 returns LHA::CAtmosSystem*. The concrete class name is descriptive. |
| 00c14860 | `PKCDeferredBank::SetSFXDampingDistance` | `one-source:LHA::CAtmosSystem::SetSFXDampingDistance, FableWin TPI 70afa and Ego_r 62bce, slot 8` | Slot 8 at 012b29f8 matches the LHA::CAtmosSystem declaration. Stores the distance at +0x9c, the first damping field. 00c14e40 installs the table. CSoundSystemOwner.h associates PKCDeferredBank with the atmosphere options. The getter 00c0a580 returns LHA::CAtmosSystem*. The concrete class name is descriptive. |
| 00c14890 | `PKCDeferredBank::SetSFXDampingWeight` | `one-source:LHA::CAtmosSystem::SetSFXDampingWeight, FableWin TPI 70afa and Ego_r 62bce, slot 9` | Slot 9 at 012b29f8 matches the LHA::CAtmosSystem declaration. Stores the weight at +0xa0, directly after the distance. 00c14e40 installs the table. CSoundSystemOwner.h associates PKCDeferredBank with the atmosphere options. The getter 00c0a580 returns LHA::CAtmosSystem*. The concrete class name is descriptive. |
| 00c14930 | `PKCDeferredBank::SetMapSFXRangeOverrides` | `one-source:LHA::CAtmosSystem::SetMapSFXRangeOverrides, FableWin TPI 70afa and Ego_r 62bce, slot 3` | Slot 3 at 012b29f8 matches the LHA::CAtmosSystem declaration. Updates the range override flag at registry +0xce, following the mute and freeze flags. 00c14e40 installs the table. CSoundSystemOwner.h associates PKCDeferredBank with the atmosphere options. The getter 00c0a580 returns LHA::CAtmosSystem*. The concrete class name is descriptive. |
| 00c14970 | `PKCDeferredBank::IsMapHandleActive` | `one-source:LHA::CAtmosSystem::IsMapHandleActive, FableWin TPI 70afa and Ego_r 62bce, slot 5` | Slot 5 at 012b29f8. Passes the handle to 00c2a320 on the map registry at +8 and returns its boolean result. 00c14e40 installs the table. CSoundSystemOwner.h associates PKCDeferredBank with the atmosphere options. The getter 00c0a580 returns LHA::CAtmosSystem*. The concrete class name is descriptive. |
| 00c149e0 | `PKCDeferredBank::RemoveMapHandle` | `one-source:LHA::CAtmosSystem::RemoveMapHandle, FableWin TPI 70afa and Ego_r 62bce, slot 6` | Slot 6 at 012b29f8. Passes the handle to 00c2a6d0 on the registry at +8 to release the entry. 00c14e40 installs the table. CSoundSystemOwner.h associates PKCDeferredBank with the atmosphere options. The getter 00c0a580 returns LHA::CAtmosSystem*. The concrete class name is descriptive. |
| 00c14b20 | `PKCDeferredBank::UpdateMaps` | `one-source:LHA::CAtmosSystem::UpdateMaps, FableWin TPI 70afa and Ego_r 62bce, slot 0` | Slot 0 at 012b29f8 matches the LHA::CAtmosSystem declaration. Marks the registry at +8 dirty through its +4 byte. 00c14e40 installs the table. CSoundSystemOwner.h associates PKCDeferredBank with the atmosphere options. The getter 00c0a580 returns LHA::CAtmosSystem*. The concrete class name is descriptive. |
| 00c14ca0 | `PKCDeferredBank::GetAtmosCount` | `one-source:LHA::CAtmosSystem::GetAtmosCount, FableWin TPI 70afa and Ego_r 62bce, slot 15` | Slot 15 at 012b29f8 matches the LHA::CAtmosSystem declaration. Reads the list at +0x10 through count slot 15. 00c14e40 installs the table. CSoundSystemOwner.h associates PKCDeferredBank with the atmosphere options. The getter 00c0a580 returns LHA::CAtmosSystem*. The concrete class name is descriptive. |
| 00c14d00 | `PKCDeferredBank::GetAtmos` | `one-source:LHA::CAtmosSystem::GetAtmos, FableWin TPI 70afa and Ego_r 62bce, slot 16` | Slot 16 at 012b29f8 matches the LHA::CAtmosSystem declaration. Calls the indexed retrieval slot 13 of the same list at +0x10. 00c14e40 installs the table. CSoundSystemOwner.h associates PKCDeferredBank with the atmosphere options. The getter 00c0a580 returns LHA::CAtmosSystem*. The concrete class name is descriptive. |
| 00c15cd0 | `CSoundPlayer::Stop` | `one-source:LHA::CMusicSystem::Stop, FableWin TPI 70ade and Ego_r 62bb2, slot 2` | Slot 2 at 012b2a74 matches the LHA::CMusicSystem declaration. Fades the voices through CInstanceManager::FadeOutAll at 00c2d210. 00c16050 installs the table. CSoundSystemOwner.h associates CSoundPlayer with the music options. The getter 00c0a570 returns LHA::CMusicSystem*. The concrete class name is descriptive. |
| 00c15d50 | `CSoundPlayer::GetEngineStatus` | `one-source:LHA::CMusicSystem::GetEngineStatus, FableWin TPI 70ade and Ego_r 62bb2, slot 6` | Slot 6 at 012b2a74 matches the LHA::CMusicSystem declaration. Query at 00c2d420 leads to stopped, priming and playing values 0, 1 and 2, matching the PDB enum. Playing reports the position fraction. 00c16050 installs the table. CSoundSystemOwner.h associates CSoundPlayer with the music options. The getter 00c0a570 returns LHA::CMusicSystem*. The concrete class name is descriptive. |
| 00c15e30 | `CSoundPlayer::SetGlobalGain` | `one-source:LHA::CMusicSystem::SetGlobalGain, FableWin TPI 70ade and Ego_r 62bb2, slot 3` | Slot 3 at 012b2a74. Stores the gain at +0x10 under the audio lock, then updates the playing voices through 00c15b90. 00c16050 installs the table. CSoundSystemOwner.h associates CSoundPlayer with the music options. The getter 00c0a570 returns LHA::CMusicSystem*. The concrete class name is descriptive. |
| 00c15ea0 | `CSoundPlayer::SetGlobalPitch` | `one-source:LHA::CMusicSystem::SetGlobalPitch, FableWin TPI 70ade and Ego_r 62bb2, slot 4` | Slot 4 at 012b2a74. Stores the pitch at +0x14 under the same lock, then calls 00c15c00. That function binds the pitch computation at 00c0b130. 00c16050 installs the table. CSoundSystemOwner.h associates CSoundPlayer with the music options. The getter 00c0a570 returns LHA::CMusicSystem*. The concrete class name is descriptive. |
| 00c15f10 | `CSoundPlayer::SetGlobalPan` | `one-source:LHA::CMusicSystem::SetGlobalPan, FableWin TPI 70ade and Ego_r 62bb2, slot 5` | Slot 5 at 012b2a74 matches the LHA::CMusicSystem declaration. The implementation takes and releases the audio lock without using the pan argument. 00c16050 installs the table. CSoundSystemOwner.h associates CSoundPlayer with the music options. The getter 00c0a570 returns LHA::CMusicSystem*. The concrete class name is descriptive. |
| 00c15f30 | `CSoundPlayer::SetOutputPCMBufferCount` | `one-source:LHA::CMusicSystem::SetOutputPCMBufferCount, FableWin TPI 70ade and Ego_r 62bb2, slot 7` | Slot 7 at 012b2a74 matches the LHA::CMusicSystem declaration. Stores the output buffer count at record +0x0c. 00c16050 installs the table. CSoundSystemOwner.h associates CSoundPlayer with the music options. The getter 00c0a570 returns LHA::CMusicSystem*. The concrete class name is descriptive. |
| 00c15f60 | `CSoundPlayer::SetOutputPCMBufferSampleSize` | `one-source:LHA::CMusicSystem::SetOutputPCMBufferSampleSize, FableWin TPI 70ade and Ego_r 62bb2, slot 8` | Slot 8 at 012b2a74 matches the LHA::CMusicSystem declaration. Stores the output buffer size at record +0x10. 00c16050 installs the table. CSoundSystemOwner.h associates CSoundPlayer with the music options. The getter 00c0a570 returns LHA::CMusicSystem*. The concrete class name is descriptive. |
| 00c15f90 | `CSoundPlayer::SetOutputPCMPreloadBufferCount` | `one-source:LHA::CMusicSystem::SetOutputPCMPreloadBufferCount, FableWin TPI 70ade and Ego_r 62bb2, slot 9` | Slot 9 at 012b2a74 matches the LHA::CMusicSystem declaration. Stores the preload count at record +0x14. 00c16050 installs the table. CSoundSystemOwner.h associates CSoundPlayer with the music options. The getter 00c0a570 returns LHA::CMusicSystem*. The concrete class name is descriptive. |
| 00c15fc0 | `CSoundPlayer::SetDiskByteGranularity` | `one-source:LHA::CMusicSystem::SetDiskByteGranularity, FableWin TPI 70ade and Ego_r 62bb2, slot 10` | Slot 10 at 012b2a74 matches the LHA::CMusicSystem declaration. Updates the first word of the record at +8. 00c16050 installs the table. CSoundSystemOwner.h associates CSoundPlayer with the music options. The getter 00c0a570 returns LHA::CMusicSystem*. The concrete class name is descriptive. |
| 00c15ff0 | `CSoundPlayer::SetDiskFrontBufferCount` | `one-source:LHA::CMusicSystem::SetDiskFrontBufferCount, FableWin TPI 70ade and Ego_r 62bb2, slot 11` | Slot 11 at 012b2a74 matches the LHA::CMusicSystem declaration. Writes the front buffer count at record +8. 00c16050 installs the table. CSoundSystemOwner.h associates CSoundPlayer with the music options. The getter 00c0a570 returns LHA::CMusicSystem*. The concrete class name is descriptive. |
| 00c16020 | `CSoundPlayer::SetDiskBackBufferCount` | `one-source:LHA::CMusicSystem::SetDiskBackBufferCount, FableWin TPI 70ade and Ego_r 62bb2, slot 12` | Slot 12 at 012b2a74 matches the LHA::CMusicSystem declaration. Writes the back buffer count at record +4. 00c16050 installs the table. CSoundSystemOwner.h associates CSoundPlayer with the music options. The getter 00c0a570 returns LHA::CMusicSystem*. The concrete class name is descriptive. |

| Unwind | Parent |
| --- | --- |
| 01211952 | 00c14970 |
| 01211964 | 00c149e0 |
| 012119af | 00c14ca0 |
| 012119c1 | 00c14d00 |
| 01211c2a | 00c15cd0 |
| 01211c3c | 00c15d50 |
| 01211c4e | 00c15e30 |
| 01211c60 | 00c15ea0 |

## Ownership and headers

The shared rows are 00c14820, 00c14930, 00c15e30 and 00c15f10. Pending kit file and owner lists, the decision ledger and the last twenty commits show no competing claim. Header claims: none. Unlisted rows: none.

## Checks

The stock landing gate ended in `KIT_CX_D8_LHASYSTEMS_1_GATES_PASS` on the base above.

- All 20 naming decisions passed the pending ledger and reservation checks. All 28 owners passed behavior tests, with 0 MATCH and 28 RELOCATION_MATCH grades. Every row used strict leaf grading. 28 rows used strict headers and 0 retained the header policy at HEAD.
- The gate verified 9 whole objects under the rename map and 19 leaf comparisons. PROOF.tsv records the per-row results.
- The include, assembly policy and placeholder checks passed. No new header warning appeared. No header changed, so header equivalence was unnecessary.
- The pick-any census recorded 0 equal copies, 32 entries without mapped addresses and zero gained differing copies. No owner object defined a vtable. The before and after vtable reports were identical.
- The residual binder and orphan checks passed. The gate found no strong-definition clash or new duplicate at link time. The relocation table has no changes and no new multi-target symbol.
- The tracker reproduced all 28 expected changes, 20 from standin to agree_descriptive, 8 from standin to agree_std. No record entered a split status.

VC7.1 adds an undefined __fltused marker on conversion to floating-point signatures. These leaves were checked directly for identical bytes and relocations. The same comparison covers exception handlers with renumbered local labels.

LEFT: none.

## Landing

Queue subject: `land: Name the libpk atmosphere and music implementations (Codex kit CX_D8_LHASystems_1)`

Body: Apply nine atmosphere and eleven music slot names from the two LHA interfaces. Retain the existing concrete class names and update the eight related unwind symbols. All 28 rows pass the landing gate. The kit leaves shared headers and relocation bindings unchanged.
