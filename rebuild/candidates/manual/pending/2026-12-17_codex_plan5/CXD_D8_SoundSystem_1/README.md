# CXD_D8_SoundSystem_1

Base: 7aa33cdb17841824cd2ef4383dda9f340d77b3a5

Fourteen decisions across 47 records, including 28 dependent unwind records and five unresolved parents. The final pending check passed against 133 ledger lines. Kit reservation check passed. Scanning all 51 addresses also found the parked callers 00c09b20 and 00c14c30. No staged files, header claims, builds or measured moves.

## Evidence

The constructor at 00c094a0 and destructor at 00c09380 establish the concrete CSoundSystem layout in libpk/CSoundSystemOwner.h. The retail table 012b1e24 matches FableWin CSystem TPI 70b63 and field list 70b62 in engine/LHA_CSystem.h. Slots 0, 2, 4 and 10 give Process at 00c09270, EnableAtmosSystem at 00c08b80, EnableMusicSystem at 00c08c50 and LoadBank at 00c08d40. These four are LEFT only. The earlier g17 and g14 pick-any failures require a new object proof with all emitters. No unchanged refused rename is submitted. BankMetadata covers slot 1 at 00c09110 separately. The 012b1e24 table itself is parked.

Slot 0 of the bank interface in engine/LHA_CBank.h is DeleteMe. Its implementation 00c0e970 passes the concrete CScriptHost pointer to 00c08940. PKCTRList.h identifies ForEach and GetFirst at slots 10 and 11. This identifies the visitor sweep and teardown of the bank tree at +4. The paired lists at +3ch are also present at +0ch on the bank. The shared libpk/CItem.h layout identifies CItemDispatcher. GetScope at 00c19680 returns either of these exact offsets to 00c196a0, which calls CItemDispatcher::FindItem at 00c10140. Coordinate that model with the constructor 00c0a6d0 and destructor 00c10320. The current CLockPair and CSteeringList spellings differ across the headers and callers. The member names are descriptive. No PDB / RTTI name found for the private implementations. Insufficient naming evidence for proven concrete spellings.

## Dependencies

- The proposed bank visitor has table 012b1b70 with callback 00c088c0 and parked D4 wrapper 00c09b20. Its base table 012b1aa8 is restored by 00c09b10. Coordinate the shared T destructor with other units. The D6 caller at 00c14c30 and the shared 00c09380 destructor both call 00c088d0.
- Keep the landed CSoundSystem::Update spelling. Its truth-owned unwind 01210b48 blocks a decision for 00c091f0. Coordinate the calls at 00c09270 and 00c092d0 when that record is resolved.
- Keep the CScriptHost spelling used by EventScripts, PKCDeferredBank used by the LHA slot work and CSoundPlayer used by StreamInstance. The timer target is the CAudioResources::Tick declaration in libpk/CAudioResources.h. Faders uses this resource model too. No changes to any of these kits.

## Later evidence in this run

The counts above describe the original screening. The following LEFT entries have newer evidence. Use the listed folder for each current disposition.

- 00c08d40  CXD_C8_BankFactory_1 (withheld after the Pass 33 comparison).
- 01210a94, 01210a9f, 01210aad, 01210ab8, 01210ac3, 01210ace, 01210af0  CXD_C8_BankFactory_1 (still blocked).
- 00c08b80  CXD_D8_Atmos_1 (withheld after the Pass 33 comparison).
- 01210a5a, 01210a62  CXD_D8_Atmos_1 (still blocked).

## Additional address references

- 00c08a00  `?ReleaseAllBanks@CSoundSystem@@QAEXXZ`  
  one-source:00c09380 and libpk/PKCTRList.h. Repeats slot 11 GetFirst on the embedded bank tree at +4 and releases the bank through 00c08940 until the tree is empty.
- 00c08a80  `?StopMusic@CSoundSystem@@QAEXXZ`  
  one-source:libpk/CSoundSystemOwner.h and 00c15aa0. Called by the destructor under the sound lock. If the player at +60h exists, calls its StopAll entry as identified in StreamInstance.
- 00c091a0  `?PurgeUnreferencedBankSamples@CSoundSystem@@QAEXXZ`  
  one-source:00c088c0 and 00c0ec90. Passes the visitor at 012b1b70 to ForEach on the bank tree at +4. Its slot 0 calls CScriptHost::PurgeUnreferencedOwners, which tests CSample::IsUnreferenced.
- 00c09b40  `??_GCBankVisitor@@UAEPAXI@Z`  
  compiler. Second slot of 012b1aa8 resets the base table and frees storage according to the deletion flag.
- 00c104f0  `?ReleaseBankItems@CItemDispatcher@@QAEXPAVCScriptHost@@@Z`  
  one-source:libpk/CItem.h and 00c196a0. The manager owner at +3ch and bank at +0ch provide the dispatcher to 00c196a0. The two passes collect matching unclaimed items, then call Detach and the deleting destructor through slots 7 and 8.
- 00c12140  `?ReleaseBank@CSoundEventManager@@QAEXPAVCScriptHost@@@Z`  
  one-source:00c08940 and libpk/CSoundSystemOwner.h. Called on EventManager at +38h during bank deletion. Visits matching events, detaches pooled entries and removes the bank from the event set.
- 00c14ad0  `?ReleaseBank@PKCDeferredBank@@QAEXPAVCScriptHost@@@Z`  
  one-source:00c08940 and 00c14e40. Called on the optional atmosphere object at +64h. Repeatedly looks up entries in its +40h registry by the bank pointer and removes them from their owning lists.
- 00c1c110  `?Tick@CAudioResources@@UAEXXZ`  
  one-source:libpk/CAudioResources.h and 012b3290. The only virtual slot in the resource table. Flushes under the first lock and dispatches UpdatePlaybacks at 00c11f50 and 00c092d0 through the manager and its owner.
