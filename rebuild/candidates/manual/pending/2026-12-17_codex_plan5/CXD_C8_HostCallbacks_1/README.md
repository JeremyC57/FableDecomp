# CXD_C8_HostCallbacks_1

Base: d3a0c2a2826f003c149fc59b2f8d170a1ca5abc2

Twenty-four proposals and two dependent unwind records across 14 split_unknown and 12 standin records. All 24 passed the pending check against 1074 ledger lines and kit reservation. The 90-address reference and evidence scan includes ten parked contacts. No source edits, header claims, builds or measured moves.

## Host list dispatch

The two keyed item lists share erased operations but use different getter specializations. Table 012b1d98 starts with 00c09d20, the existing PKCTRKeyedList comparator for getter byte offset 4. Table 012b1d50 starts with 00c0a010, for offset 0. Slots 1 through 3 agree with those respective template arguments. Slot 4 at 012b1da8 calls 00c098c0 through 00c0a4f0. Slot 4 at 012b1d60 calls 00c09b60 through 00c0a4b0. Both restore 012b1ab0. Retain BankLists concrete index names and its 01211370 and 01211378 cleanups.

The unkeyed 012b1de0 shares the CScriptHost visitor at 00c0a3b0 and transfer at 00c0a1b0 with 012b1c98. Its slot 4 wrapper 00c0a530 calls the front destructor 00c09db0, also the cleanup target of the concrete list constructor. Retain UnkeyedLists, PooledResources, DispatcherLists and AudioInterfaces. The visitor pair follows VisitorAdapters and the two PKCTRVisitors ForEach specializations. The load log list at 012b4cc0 follows BankReaders and the CLoadMessage visitor. The list destructor at 00c30e20 is distinct from the owning log drain at 00c30940.

## Event callbacks

FableWin 70ade and Ego_r 62bb2 both name LHA::CMusicSystem with the destructor at slot 0 and Play through SetDiskBackBufferCount at slots 1 through 12. The base at 012b2a40 has the deleting slot and twelve pure functions, immediately preceding the 012b2a74 concrete implementation from LHASystems. Retain StreamInstance 00c16050 and 00c16130.

The two fader notifications set bits in the same word used by the listener in HostAudio. Follow Mixer and libpk/CSoundEventManager.h. Preserve EventPools 00c13620 and SoundPlayers allocation handler 00c22060 for buffer eviction. The event's inline player at +78h uses 012b37dc with CVirtualPlayer method addresses. SoundPlayers 00c21e90 and 00c27a60 identify the paired insertion and removal through the event set.

## String callbacks

Keep both existing CString selves. The copy has binders in the named item constructors, bank record creation and event processing. Follow the DefaultAllocator destructor caller and reconcile the name copies with the record and item kits. At 00c2eba0 the retail jump targets 00c0ba40. The bank processor unwind helpers 01213c2c and 01213c3e both take the address of the temporary name in the reused argument slot before jumping there. DestroyEventName is descriptive. The ECX argument follows these two callers. The original C forwarder has an untyped declaration that requires proof before any edit. Preserve the overload family at 00c0dd40, 00c0dd60 and 00c0def0 through 00c0df20, including the signed format string used by both integer helpers.

## Coordination

The six shared T destructors require coordinated disposition of all 175 homes. Hold the shared C::Op pair for SoundPlayers. D4 holds 00c0a430, 00c0a450, 00c0a4b0, 00c0a4f0, 00c0a530, 00c15420, 00c162c0 and 00c30e70. D6 holds 00c0a410 and 00c15400. The reference scan follows landed binders and additional evidence only. Direct retail references to the retained CString selves are more numerous. Refresh tracker, bindings, reservations and pending checks before any source work. No PDB or RTTI names found for the private helpers. Insufficient naming evidence for proven private spellings.

## Additional address references

- 00c0a400  `??1?$PKCTRVisitorAdapter@VCScriptHost@@@@UAE@XZ`  
  one-source:00c0a3b0 and 012b1d44. The typed CScriptHost ForEach builds this adapter. The slot 1 deleting wrapper at 00c0a430 calls this body, which restores PKCTRVisitor.
- 00c0a660  `??0CSoundSystemList@@QAE@PAUPKCTRAllocator@@@Z`  
  one-source:00c0a160 and 00c194f0. Installs 012b1c98, points the +4h list field at +8h and constructs the embedded PKCTRRedblackTree there with the incoming allocator.
- 00c0b900  `?FreeData@CString@@SIXPAUCStringData@@@Z`  
  one-source:00c0ba40. The last-reference path passes the CStringData header in ECX to this delete wrapper. Keep the caller's static fastcall signature.
- 00c0dab0  `??0CString@@QAE@ABV0@@Z`  
  one-source:00c2e8d0 and 00c3b670. Retain the copy constructor. The bank event name copy shares a reference-counted string or copies the text when the source is locked.
- 00c0ddb0  `?Append@CString@@QAEXJ@Z`  
  one-source:00c0df00. The long insertion operator calls this signed decimal formatter, which appends the buffer through 00c0dd40.
- 00c0de00  `?Append@CString@@QAEXK@Z`  
  one-source:00c0def0 and 00c0df10. Both unsigned insertion overloads dispatch here. The first declares Append(unsigned long) and the second passes an unsigned long directly. Preserve retail's signed decimal format.
- 00c0de50  `?Append@CString@@QAEXPBX@Z`  
  one-source:00c0df20 and 00c0dd60. The const void* insertion operator uses this formatter with percent-p at 012b21dc. Like Append(double), it formats to a 64-byte buffer and appends text.
- 00c11180  `?MarkGainDirty@CSoundEventManager@@QAEXXZ`  
  one-source:00c0af20 and 00c0b380. Gain ramp updates and the gain send setter notify the manager through CSoundSystem. Under the audio lock this sets bit 1 at manager +7c8h.
- 00c111c0  `?MarkPitchDirty@CSoundEventManager@@QAEXXZ`  
  one-source:00c0ab60. A changed pitch send fader triggers this locked update to bit 0 in the same manager word at +7c8h.
- 00c12270  `?RestartEventsForBuffer@CSoundEventManager@@QAEXPAUCStreamBuffer@@@Z`  
  one-source:00c22080 and 00c21700. Before buffer eviction the manager iterates its event pool at +5ch through 00c13620. Each event whose +a4h pointer matches the selected CStreamBuffer receives Restart(manager).
- 00c153f0  `??1?$PKCTRVisitorAdapter@UCEvent@@@@UAE@XZ`  
  one-source:00c153a0 and 012b28c8. The typed CEvent ForEach builds this adapter. The slot 1 deleting wrapper at 00c15420 calls this body, which restores PKCTRVisitor.
- 00c15a40  `??1CMusicSystem@LHA@@UAE@XZ`  
  one-source:00c16130, FableWin 70ade and Ego_r 62bb2. Both public declarations give slot 0 as the virtual destructor. This restores the abstract 13-slot music interface seen at the end of CSoundPlayer destruction.
- 00c15a50  `??_GCMusicSystem@LHA@@UAEPAXI@Z`  
  compiler. Deleting destructor at slot 0 of 012b2a40. Restores the music interface and tests the delete flag.
- 00c21ea0  `?RemovePlayback@CSoundEventSet@@QAEXPAUCCodaPlayback@@@Z`  
  one-source:00c27a60 and 00c21e90. CCodaPlayback::Detach removes this from the manager's event set before freeing its backing blocks. This path invokes slot 8 on set +228h, paired with AddPlayback slot 9.
- 012b1d44  `??_7?$PKCTRVisitorAdapter@VCScriptHost@@@@6B@`  
  one-source:00c0a3b0. The host list ForEach constructs this stack adapter. Slot 0 is 00c0a410 and slot 1 is 00c0a430.
- 012b28c8  `??_7?$PKCTRVisitorAdapter@UCEvent@@@@6B@`  
  one-source:00c153a0. The event list ForEach constructs this stack adapter. Slot 0 is 00c15400 and slot 1 is 00c15420.
