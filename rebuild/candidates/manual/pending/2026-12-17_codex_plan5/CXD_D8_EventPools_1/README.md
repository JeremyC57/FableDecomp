# CXD_D8_EventPools_1

Base: facaa7c9690491b1b445ba6164a25c54ad4b69f7

## Pass 33 comparison

The earlier counts and evidence below describe the initial review. The current DECISIONS.tsv contains 7 proposed names. No earlier source patch is included.

The following previous self names are excluded. Their prior evidence is retained here only to explain the hold. Do not apply them from these notes.

- 00c22a40 (g13). The prior proof gained 1 reachable pick-any copy that differed. Resolve the emitting owners before a new port.
- 00c22b40 (g13). The prior proof gained 1 reachable pick-any copy that differed. Resolve the emitting owners before a new port.
- 00c239b0 (CSOUNDEVENT_LANDED). The CSoundEvent landing superseded the old change. Reconcile this pool with the current class definition and its binders.
- 00c23ba0 (g26). The earlier tracker split the self from 00c22520. The port must cover that caller and all associated cleanups.
- 00c23e00 (g13). The prior proof gained 1 reachable pick-any copy that differed. Resolve the emitting owners before a new port.
- 00c23fe0 (g26). The earlier tracker split the self from 00c22520. The port must cover that caller and all associated cleanups.
- 00c24050 (g13). The prior proof gained 1 reachable pick-any copy that differed. Resolve the emitting owners before a new port.
- 00c24240 (g26). The earlier tracker split the self from 00c22520. The port must cover that caller and all associated cleanups.

## Original review

Fifteen decisions, ten dependent unwinds and three blocked self names. Pending check passed against 315 ledger lines. Reservation checks passed for 45 scanned addresses and for the kit. No source edits, header claims, builds or measured moves.

## Evidence

The retail warning at 012b26fc names PKCFrallocStatic.h. Each constructor uses the literal and builds its own typed array. The vector element callbacks, array strides and the two-slot tables agree with the event set layout in libpk/CSoundEventSet.h and the ring layout in libpk/PKCFrallocStatic.h.

| Event set offset | Type | Stride | Constructor and destructor of element | Return and Take | Vtable |
| --- | --- | --- | --- | --- | --- |
| 30h | class CSoundEvent | b4h | 00c21ba0 and 00c207f0 | 00c22840 and 00c23be0 | 012b3a94 |
| 1f8h | struct CCodaPlayback | 2ch | 00c27af0 and 00c271d0 | 00c22a40 and 00c24020 | 012b3a9c |
| 318h | class CSoundEventGroup | ch | 00c29f50 and 00c29eb0 | 00c22b40 and 00c24280 | 012b3aa4 |

The event accessor follows 00c120a0 and the class declaration in CSoundEventGroup.h. The playback accessor uses the element type from the array constructor and CCodaPlayback.h. The UpdatePlaybacks loop at 00c11f50 reaches the same +1f8h pool in the CPlaybackSlot overlay and calls CCodaPlayback::Update. The type alias must be resolved across that loop and all other accessors in a port. No PDB / RTTI name found for these private methods. Insufficient naming evidence for proven spellings.

## Dependencies

- Preserve the existing CSoundEvent Return, PKCTRRedblackNode pool constructor and CCodaPlayback Update. Truth-owned unwind rows block those self decisions as recorded in LEFT.tsv. No alternate names proposed.
- Resolve g13 reachable-copy failures for 00c22a40, 00c22b40, 00c23c10, 00c23e00 and 00c24050 before building. Include 00c22520 and its unwind binders with all three pool destructors to avoid repeating the g26 splits. Use the relanded 00c239b0 and its CSoundEvent calls.
- Coordinate 00c222d0 with TriggerRefs, 00c44eb0 with DriverGroups, 00c12000 with Faders and the group elements with order 1393. Orders 1015, 1052 through 1054, 1060, 2469 and 2517 were transferred for closure.

## Additional address references

- 00c13620  `?Get@?$PKCFrallocStatic@VCSoundEvent@@@@QAEPAVCSoundEvent@@K@Z`  
  string:0x012B26FC "d:\dev\audio\ver_fable_1.5_b\libpk\PKCFrallocStatic.h". Checks index then addresses a b4h-byte CSoundEvent. Existing 00c120a0 class-tagged caller agrees with 00c22840 and CSoundEventGroup.h.
- 00c13700  `?Get@?$PKCFrallocStatic@UCCodaPlayback@@@@QAEPAUCCodaPlayback@@K@Z`  
  string:0x012B26FC "d:\dev\audio\ver_fable_1.5_b\libpk\PKCFrallocStatic.h". 2ch stride. At 00c11f50 event set +1f8h provides the pool and its result receives CCodaPlayback::Update. The pool constructs 00c27af0.
- 00c23ba0  `??1?$PKCFrallocStatic@VCSoundEvent@@@@QAE@XZ`  
  one-source:00c239b0 and 00c22520. Restores 012b3a94 and destroys b4h-byte events with 00c207f0, matching the pool constructor.
- 00c23fe0  `??1?$PKCFrallocStatic@UCCodaPlayback@@@@QAE@XZ`  
  one-source:00c23e00 and 00c22520. Restores 012b3a9c and destroys 2ch-byte playback objects with 00c271d0.
- 00c24240  `??1?$PKCFrallocStatic@VCSoundEventGroup@@@@QAE@XZ`  
  one-source:00c24050 and 00c22520. Restores 012b3aa4 and destroys 0ch-byte groups with 00c29eb0.
