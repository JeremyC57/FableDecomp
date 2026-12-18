# CXD_D8_DriverGroups_1

Base: facaa7c9690491b1b445ba6164a25c54ad4b69f7

## Pass 33 comparison

The earlier counts and evidence below describe the initial review. The current DECISIONS.tsv contains 10 proposed names. No earlier source patch is included.

The following previous self names are excluded. Their prior evidence is retained here only to explain the hold. Do not apply them from these notes.

- 00c1e280 (g12). The prior proof gained 1 reachable pick-any copy that differed. Resolve the emitting owners before a new port.
- 00c1e300 (g12). The prior proof gained 1 reachable pick-any copy that differed. Resolve the emitting owners before a new port.
- 00c1e4d0 (g28). The prior unit lacked a descriptive record at 0143bb14. Check its evidence and the complete caller set together.
- 00c1e500 (g14). The prior proof gained 1 reachable pick-any copy that differed. Resolve the emitting owners before a new port.
- 00c1e570 (g28). The prior unit lacked a descriptive record at 0143bb14. Check its evidence and the complete caller set together.

## Original review

Fifteen decisions and ten dependent unwind records. Pending check passed against 300 ledger lines. Kit reservation check passed. Of 34 scanned addresses, 009a6610 belongs to P2 and two deleting wrappers are parked. No source edits, header claims, builds or measured moves.

## Evidence

The five virtual methods in engine/LHA_CCustomDrivers.h are independently present in FableWin TPI 70c90 field list 70c8f and Ego_r TPI 62d64 field list 62d63. The slots in order return int, int, int, int and float. SyncLoad16BitData takes a void pointer and two unsigned int references (70c85 and 62d59). The private implementation in libpk/CCustomDriver.h has the same slot order at 012b33f0, with PCM size, decode, channel count, sample rate and duration behavior. The concrete names remain descriptive. No PDB / RTTI name found for these private methods. Insufficient naming evidence for proven spellings.

CStreamLoadHandler at 00c267e0 finds the sample or calls 00c0e7e0 with format, key, header size and encoding flag. The 2ch-byte result calls CSample constructor 00c1eaa0 then installs 012b33c0. Its slots 4 through 6 read the three dwords at +20h, +24h and +28h in reverse argument order. Slot 3 returns zero. DriverSamples covers that vtable and the base sample methods.

The group factory 00c0e8e0 and processor 00c2e5a0 agree on a 20h-byte CDriverGroup linked at host +74h. The driver array at +8 holds drivers with loop count -1, the other at +14h those with finite counts. The selector at 00c1ba90 matches SoundPlayParameters. Group lookup at 00c2c7e0 is passed into 00c38570 as the +8 target. The emitter at 00c44eb0 reads its definition's +8 target, queries the +1ch count and sizes the red-black node pool. This supports the descriptive GetFiniteDriverCount.

## Dependencies

- Keep the existing CSoundManagerLH constructor at 00a3ef00, identified by RTTI and the base signature. This unrelated address shares order 2089 with FindGroup. AudioStorage owns the constructor as a caller. Coordinate only its binder at 009a6610 with P2.
- Coordinate CScriptHost.h with EventScripts, 00c0e8e0 with its existing CreateGroup signature, 00c1e260 and CSample with DriverSamples and the load path with CodaApi. The wrappers 00c0ef10 and 00c1e230 are parked.
- The prior g12 and g14 respells at 00c1e280, 00c1e300 and 00c1e500 gained non-equivalent reachable copies. The g28 failures at 00c1e4d0 and 00c1e570 concern 0143bb14. This kit records the shared virtual signatures only. Resolve those blockers before attempting proof.

## Additional address references

- 00c0e950  `?FindGroup@CScriptHost@@QAEPAUCDriverGroup@@K@Z`  
  one-source:00c0e8e0 and 00c2e5a0. Searches +74h by group number. The same receiver creates the missing group and the processor adds its driver.
- 00c1e110  `??0CBufferedSample@@QAE@PAVCScriptHost@@JJJABUCAudioFormat@@@Z`  
  one-source:00c0e7e0 and libpk/CCustomDriver.h. Calls CSample constructor 00c1eaa0, installs 012b33c0, stores key, header size and encoding flag then registers with host +38h.
- 00c1e180  `??1CBufferedSample@@UAE@XZ`  
  one-source:012b33c0 slot 0. Wrapper 00c1e230 calls this destructor. Unregisters from host +38h and destroys CSample at 00c1eb10.
- 00c1e6d0  `??0CDriverGroup@@QAE@PAVCScriptHost@@K@Z`  
  one-source:00c0e8e0 and 00c2e5a0. CreateGroup binds the constructor of the 20h-byte group. Saves the host and group id, initializes two arrays and adds to host +74h.
- 00c1e750  `?GetFiniteDriverCount@CDriverGroup@@QAEKXZ`  
  one-source:00c1e780 and 00c44eb0. Reads +1ch, count of the +14h array for loop counts other than -1. Emitter construction uses it to size the event node pool.
- 00c1e780  `?AddDriver@CDriverGroup@@QAEXPAUCDriver@@@Z`  
  one-source:00c2e5a0 and 00c1ba90. AddDriverToGroup binds this exact method. The loop count selects the array at +8 or +14h, then the new driver is appended.
- 00c1e800  `?RemoveAllDrivers@CDriverGroup@@QAEXXZ`  
  one-source:00c1e850 and 00c1e7d0. Drains the group's two arrays by repeated removal of their last driver before the arrays are freed.
- 00c1e850  `??1CDriverGroup@@QAE@XZ`  
  one-source:00c1e6d0 and 00c0eb20. Drops every driver, removes this group from the host registry at +74h and destroys the two array members.
