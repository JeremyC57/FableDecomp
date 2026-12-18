# CXD_D8_Atmos_1

Base: 5fc203b12f477b261d371ed4047b6007dff2ca87

## Pass 33 comparison

The earlier counts and evidence below describe the initial review. The current DECISIONS.tsv contains 11 proposed names. No earlier source patch is included.

The following previous self names are excluded. Their prior evidence is retained here only to explain the hold. Do not apply them from these notes.

- 00c08b80 (g17). The prior proof gained 1 reachable pick-any copy that differed. Resolve the emitting owners before a new port.

## Original review

Twelve decisions, six dependent unwind records and one retained destructor on LEFT. Decisions only. No source edits, header claims, builds or measured moves. The live tracker showed 13 stand-ins and six unresolved splits. All twelve decisions passed the pending check against 801 ledger lines and the kit passed reservation. The expanded reservation scan covered 41 rows including all constructor and destructor unwind records. Two wrappers are parked D4.

## Evidence

The concrete table at 012b29f8 matches the LHA::CAtmosSystem slot map in FableWin 70afa and Ego_r 62bce. The bank constructor 00c14e40 installs it. The 00c0a580 getter exposes the atmosphere interface. Keep the concrete PKCDeferredBank name and slot order used in CX_D8_LHASystems_1. FableWin 70ae4 and Ego_r 62bb8 encode void, unsigned int and float at slot 4. FableWin 70aed and Ego_r 62bc1 at slot 14 return pointers to LHA::CAtmos at 70aeb and 62bbf. DECISIONS.tsv records descriptive concrete names and evidence by address.

The 00c14c40 allocation matches the 0x44 byte CEventScript constructed at 00c2cbd0. The owner's +0x10 script registry agrees with libpk/CEventScript.h and the DispatcherLists tables. NewAtmos needs a shared declaration reconciling the public LHA::CAtmos pointer and the private script type. Preserve the CScriptOwner prefix and check its alignment against the bank constructor.

The stack visitor table 012b283c has Visit 00c14d70 followed by deleting wrapper 00c15110. Destruction at 00c15100 restores the pure callback and deleting slot at 012b2834. The registry traversal at 00c14d80 uses 00c15450, whose typed adapter is 012b28d0. The callback updates an individual script at 00c2cb80. The inner event walk uses the analogous CEventVisitor and CEventUpdateVisitor in ResourceVisitors. Consult EventObjects for the constructor and update spelling.

## Dependencies

- This reopens the three SoundSystem LEFT rows for 00c08b80 with its concrete constructor and the exact options ABI from libpk/CSoundSystemOwner.h. Keep the global lock and prove zero gained differing reachable copies before attempting a handback. The former g17 refusal still applies. Include constructor unwind 012119f7 through 01211a57. The prior SoundSystem open item 00c091f0 is a caller only.
- CX_C8_EventScripts_1 owns 00c148c0, 01211940, 00c14a50 and 00c2c750 as sources or binders. Wait for that landing, refresh the tracker and repeat the pending and reservation checks. Its internal 00c2a300 declaration uses integer words. Keep the independently proven public slot and verify both sides of that call.
- Retain the existing bank destructor 00c14f90 and eight unwind symbols 01211a6c through 01211ab9. The ledger rejected another decision for that same symbol under ONE_ADDRESS. Wait for coordinator disposition on the multi-home T destructor and parked D4 wrappers 00c15110 and 00c15a10. No parked row is claimed here.

## Additional address references

- 00c14dd0  `?Advance@PKCDeferredBank@@QAEXXZ`  
  one-source:CSoundSystem::Update 00c091f0. Preserve Advance on the +0x64 atmosphere object. Under the lock it traverses scripts at 00c14d80, advances the two registries at +8 and +0xc and increments the frame at +0x70.
- 00c15130  `??_GCScriptVisitor@@UAEPAXI@Z`  
  compiler. Slot 1 of 012b2834 restores the base table and conditionally frees the receiver. Compare CEventVisitor at 012b465c.
