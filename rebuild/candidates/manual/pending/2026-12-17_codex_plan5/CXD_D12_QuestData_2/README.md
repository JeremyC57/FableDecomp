# CXD_D12_QuestData_2

Base: 2b7d5c4d69d6b49373c2856480e080ddb9114359

15 proposals across 26 records, 11 unresolved. Tracker reads 25 standin and one split_fixable. The later auto_split tracker gives the same statuses. All proposals demangle. Pending checks passed against 1,566 ledger lines and kit reservations passed. Reference scan covered 56 addresses. No source edits, header claims, builds or measured moves.

## Augmentation records

Supersedes only 00765d00 on LEFT in CXD_D12_GameAndEngineRecords_1. That review correctly excluded CObjectAugmentationSoundSet, whose Played byte comes first. The additional evidence is the full base and derived record sequence. An eight-byte interpretation of the two constructed strings misses the untouched scalar IDs. BasicParticleAndEndPoints.h and Ego_r put StartPoint and EndPoint at +0/+4 and two particle IDs at +8/+12, matching the first four members copied at 007696a0. The source headers derive ParticleAndEndPoints and AttackParticleAndEndPoints from that base.

There are two matched constructor and destructor pairs with exactly those two string calls in 00763000 through 0076feff. The first follows 00765cc0 CObjectAugmentationSoundSet before 00765d50 GetFreeSlot. The second directly precedes the Attack constructor and its established destructor 00768bf0. FableWin places the two derived pairs consecutively at 025ef2b0, 025ef2d0, 025ef2f0 and 025ef360. The additional base pair is named at 025ef400 and 025ef470. The landed Attack copy and typed 20-byte periodic and 24-byte attack loops establish the field distinction. Base-first retail placement and the derived quartet support this proposal. Both two-string pairs remain placement inferences because no typed incoming call survives. A third destructor-shaped routine at parked 007699e0 has no adjacent matching constructor and receives no proposal.

The sound-set tree at 00769650 and 00769980 supplies the distinct 16-byte pair at 00769270. Its final handle is four bytes. Ego_r profiling data instead ends in an eight-byte double. Coordinate the two string binders, sound tree and attack copy with P3.

## Container and gameplay contacts

P1 0075b8d0 types 00764e90. P3 0076ff90 types the weapon trail list copy, where the const input is inherited from the existing source and needs caller confirmation. P2 0076fb00 and P3 00770bb0 supply both halves of 00770cd0. The fire point insertion and copy constructor are also P3. Preserve P1 00798d90 AddNewCustomer as distinct from the private setter at 00798d50.

00787c62 retains the normalized tracker self key. The hash is local to a translation unit. The current binders in 00788555 and 007888b4 still use pointer arguments and a global spelling. Coordinate a file-local binding solution for both before changing the split. The repeated PerCreatureInfo wrappers remain unresolved, consistent with the 00793c00 finding in CXD_D12_GameAndEngineTypes_1. Refresh pending and reservation checks and the tracker before attempting proof.

## Additional address references

- 00765d20  `??1BasicParticleAndEndPoints@@QAE@XZ`  
  one-pdb:FableWin. FableWin 025ef470. The companion to 00765d00 destroys EndPoint then StartPoint at +4 and +0. BasicParticleAndEndPoints.h leaves only two trivial long IDs after those strings, also visible in 007696a0.
- 00768b80  `??0ParticleAndEndPoints@@QAE@XZ`  
  one-pdb:FableWin. FableWin 025ef2b0. Starts the four-function ParticleAndEndPoints and AttackParticleAndEndPoints sequence ending at the established 00768bf0 destructor. The periodic variant adds only a scalar after the inherited strings and IDs, consistent with 007697c0.
- 00768ba0  `??1ParticleAndEndPoints@@QAE@XZ`  
  one-pdb:FableWin. FableWin 025ef2d0. Reverse string destruction at +4/+0 immediately after the periodic record constructor. Unlike 00768bf0, the member at +0x10 is the scalar PeriodicFrames and needs no release.
- 00768bc0  `??0AttackParticleAndEndPoints@@QAE@XZ`  
  one-pdb:FableWin. FableWin 025ef2f0. Constructs StartPoint and EndPoint then the CThing smart pointer at +0x10. 00768bf0 tears down precisely those members and 00769040 is the typed copy constructor.
- 00770230  `??$__copy@PBV?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@std@@PAV12@H@std@@YIPAV?$list@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@V?$allocator@VCWeaponTrailEntry@CEnginePrimitiveWeaponTrail@@@std@@@0@PBV10@0PAV10@ABUrandom_access_iterator_tag@0@PAH@Z`  
  std. Each four-byte list handle is assigned through typed 0076ff90 list<CEnginePrimitiveWeaponTrail::CWeaponTrailEntry>::operator=. Preserve const source and integer distance from the existing source signature pending a typed caller.
- 00781d30  `?push_back@?$vector@VCFirePoint@NFire@@V?$allocator@VCFirePoint@NFire@@@std@@@std@@QAEXABVCFirePoint@NFire@@@Z`  
  std. 007813d0 constructs NFire::CFirePoint in the available slot and 00781a80 grows that same vector through _M_insert_overflow.
- 00789111  `??$GetTC@VCTCHitLocations@@@CThing@@QAE_NPAPAVCTCHitLocations@@@Z`  
  one-pdb:FableWin. FableWin 024eb510. CTCHitLocations.h identifies TCI_HIT_LOCATIONS as 127. The retail CThing interface test and map lookup use key 0x7f and store the component through the output parameter.
- 0079c680  `?GetBulletTimeRemainingPercentage@CTCBulletTime@@QBEMXZ`  
  pdb. Ego_r 007a2090 and FableWin 026a7a70. The body divides BulletTimeRemainingTicks by the rounded up frame count for m_fDuration, matching the const manager query.
