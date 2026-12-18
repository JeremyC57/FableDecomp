# CXD_D8_PooledResources_1

Base: facaa7c9690491b1b445ba6164a25c54ad4b69f7

All 24 decisions passed the pending checker. The tracker showed these addresses and associated unwind 01210ce0 as open. This decision set needs coordinated edits to shared libpk event, voice and list models. It contains no local source changes or gate claim.

## Integration

- Use CPooledResource.h for the pool object and CSoundEventGroup.h for event groups. Resolve the group lifetime in the event pool rows 00c24050 and 00c24240. The position setter is slot 5 in the retail table. The method previously called SetRecord54 copies the position at +0x54, confirmed by CPooledResource and CPKVoiceParams.
- Use CSoundPosition.h for the gain and position methods. Its CQuadHolder declares the concrete manager pointer and integer result types. Keep the CPKVoiceParams load declaration and reconcile the LHA option callers.
- CSoundSystemOwner.h places the typed registry at sound system +4. Coordinate 00c09380, 00c094a0, 00c0a160, the deleting thunk 00c0a470 and unwind records 01210b86 and 01210ce0. The unwind at 01210ce0 inherits the destructor name. Apply the two registry names after the sound system class port.
- The driver and sample map comparators at slot 3 each occur in both the intermediate and final tables. The typed owner choices follow the transfer methods at 00c3aeb0 and 00c3b440. Use the PKCTRList comparator signature and cast the arguments internally to the corresponding key and node types.

## Decisions

| Retail | Name | Evidence |
| --- | --- | --- |
| 00c0a160 | `??1CSoundSystemList@@UAE@XZ` | The deleting thunk at 00c0a470 calls this destructor. The list embeds a tree and owns the script host registry at sound system +4. Slot 16 is CSoundSystemList::TransferAllFrom at 00c0a1b0. |
| 00c147d0 | `??1CFlagOverride@@UAE@XZ` | Keep the registered virtual destructor and reconcile deleting thunk 00c2c6e0 and the associated EH cleanup callers. |
| 00c1bd20 | `??0CFloatPair@@QAE@MM@Z` | Retain both float arguments and reconcile the proxies in 00c34320 and 00c364a0. |
| 00c1bd50 | `?GetY@CFloatPair@@QBEMXZ` | Retain the const Y getter called by 00c34530. Reconcile 00c457e0. |
| 00c20440 | `?SetLoopCount@CSoundPlayParameterOverride@@QAEXH@Z` | Keep the registered loop count method used in Load. Replace the filter proxy in 00c37840 and inspect 00c621b0. |
| 00c26550 | `??1CPooledResource@@QAE@XZ` | Keep the nonvirtual destructor called by 00c267e0. The freeing wrapper at 00c13600 needs the same symbol. |
| 00c26580 | `?Deactivate@CPooledResource@@QAEXPAUCSoundEventManager@@@Z` | Keep Deactivate with the sound event manager argument. Reconcile 00c12140, 00c123b0, 00c265e0 and 00c26630 with the typed caller 00c12460. |
| 00c265a0 | `?IsActive@CPooledResource@@QAEJXZ` | The active check reads state at +0x74. Use the signed long signature from 00c265b0 for 00c265e0 and 00c26630. |
| 00c265b0 | `?Release@CPooledResource@@QAEXPAUCSoundEventManager@@@Z` | Retain the manager pointer in Release from 00c12e50. Reconcile the proxy in stream handler 00c267e0. |
| 00c26650 | `?Set3DPosition@CPooledResource@@UAEXPAUCSoundEventManager@@ABUCSoundPosition@@@Z` | Slot 5 at 012b3fdc copies 16 bytes at +0x54, the position member at voice parameters +0x30 within the resource at +0x24. The shared declaration takes the manager and a const CSoundPosition reference. |
| 00c27c10 | `?Load@CPKVoiceParams@@QAEXABVCEventPlayOptions@LHA@@@Z` | Keep the registered load from LHA::CEventPlayOptions. Reconcile the two Bind proxies in 00c12d50 and 00c13310. |
| 00c29eb0 | `??1CSoundEventGroup@@QAE@XZ` | Keep the group destructor in the cleanup paths for the event group pool at 00c24050 and 00c24240. |
| 00c29ec0 | `?AddMember@CSoundEventGroup@@QAEXPAUCSoundEvent@@@Z` | Keep the event pointer accepted by the member insertion used in 00c29f70 and reconcile 00c131c0. |
| 00c29f50 | `??0CSoundEventGroup@@QAE@XZ` | Retain the default group constructor in the 00c24050 event group pool. |
| 00c29f70 | `?Initialise@CSoundEventGroup@@QAEXPAUCSoundEventManager@@JPAUCSoundEvent@@@Z` | Keep the manager, identifier and initial event arguments. Update the group proxy at 00c131c0. |
| 00c2d9b0 | `??1SSegment@@QAE@XZ` | The deleting thunk at 00c2dca0 uses a landscape proxy. Keep the established segment cleanup self. |
| 00c34440 | `?GetGain@CQuadHolder@@QBEMPBUCSoundEventManager@@@Z` | The const gain method receives the manager pointer from 00c20cb0. Replace the local context alias on self. |
| 00c344d0 | `?SetUserPitch@CQuadHolder@@QAEHM@Z` | Keep the integer return and float user pitch argument. Correct the proxy with long return in 00c20c50. |
| 00c34500 | `?SetUserGain@CQuadHolder@@QAEHM@Z` | Keep the integer return and float user gain argument. Reconcile the proxy at 00c20c80. |
| 00c34580 | `?Set2DPosition@CQuadHolder@@QAEHM@Z` | Use the float argument and integer result of the shared two-dimensional setter. Update 00c20eb0. |
| 00c345b0 | `?Set3DPosition@CQuadHolder@@QAEHABUCSoundPosition@@@Z` | Keep the const position reference and integer result of the shared three-dimensional setter. Update 00c20e50. |
| 00c3afb0 | `?IsKeyLess@CDriverIndexList@@UBEHPBX0@Z` | Slot 3 at 012b5530 and 012b5578 compares a probe with the driver node key through 00c3ab20. CBankProcessor 00c2e0c0 constructs the driver index at +0x0c. Use the CDriverIndexList comparator shared by both tables. |
| 00c3b540 | `?IsKeyLess@CSampleIndexMap@@UBEHPBX0@Z` | Slot 3 at 012b5608 and 012b5650 compares a probe with the sample node key through 00c3b0b0. CBankProcessor 00c2e0c0 constructs the sample map at +0x3c. Use the shared sample map declaration. |
| 012b1c98 | `??_7CSoundSystemList@@6B@` | Use the concrete list table installed at sound system +4. The constructor at 00c0edf0 registers the host here. Slots 4 and 16 are 00c0a470 and 00c0a1b0. |

Preserve the existing descriptive registry entries. The following spellings require their own descriptive lines using the supplied evidence.

00c0a160, 00c1bd50, 00c26580, 00c265a0, 00c26650, 00c34440, 00c3afb0, 00c3b540, 012b1c98.

No PDB or RTTI name was found. No selected record was left unresolved.
