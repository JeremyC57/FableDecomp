# CXD_C8_ResourceMaps_1

Base: e418378613351e2c54cee2ad86bd103e35be612e

## Scope

The map, entry, allocation list, sequence callback and resource voice paths cover 34 records. The pending check accepted 17 decisions against 346 ledger lines on the original review and 266 on the typed-field recheck, covering 13 split_unknown and four standin records. The reservation check returned RESERVED_OK. Fifteen exception cleanups inherit the parent under RP-1. The two remaining split_unknown addresses have their existing names on their own unwind rows and remain in LEFT.tsv. No staged edits or header claims.

## Ownership evidence

The script call at 00c2ca96 passes the receiver and six words to 00c2a490. The latter rejects a repeated entry key through registry +68h and looks up a map at +8. The 50h-byte allocation passes the registry and map key into 00c372c0. The constructor sets 012b51f0 at +10h and inserts the same pointer at 00c3732e. The 168h-byte entry receives the map, script and entry key. The outer script declaration passes untyped words. The registry and entry signatures use the receiving fields. The entry key remains a long per the landed lookup. The registry parameter follows the struct tag of SetEntryValue, HasEntry, ReleaseOwnerEntries and ReleaseByKey. ReleaseEntry has a local class definition and takes a struct CResourceEntry pointer.

The entry stores 012b5180 at +14h. The three adds at 00c3654c, 00c36560 and 00c3656e link the entry to the map and both registry indices. ReleaseEntry at 00c2a5c0 destroys the entry, tests the map's list and deletes an empty map. Its CResourceEntry and CResourceMap spellings match this lifetime. The registry indices 012b42b0 and 012b42f8 and the map list 012b51f0 all use 00c2b0d0 for CResourceEntry traversal. The 17-slot map list differs from the two keyed 18-slot indices by the absence of slot 17. Its transfer at 00c374c0 and the allocation registry's transfer at 00c36980 follow the corresponding list decisions.

## Field types

The initial local constructor model treated three float bit patterns as long. The following retail consumers establish the parameter types. The map key passes through 00c2a503 to map +4. The map has the grid cursor layout, where libpk/CGridCursor.h declares +4 as float CellSize. At 00c3651d the entry reads that field and at 00c36524 passes it to CAmbientCube(float).

The remaining four parameters of AddEntry pass directly to the entry constructor at 00c2a554. At 00c36539 the first is stored at +160h and 00c44a9d multiplies by it with FMUL. The next constructs the distance pair at +44h with 1.0f via 00c36516 and is also stored at +164h. The last two are stored at +0ch and +10h. At 00c36f4f, 00c36f5d and 00c36f60 the cursor uses FADD, FLD and FSUB on these fields for height and span. These uses agree with HeightRange, DistanceRange, Cube and GainScale in libpk/CAmbientEvent.h. Its subsequent ClearEmitterCells and Restart declarations do not alter the offsets.

The script caller at 00c2ca40 and the existing SetEntryValue bit-copy path at 00c2a300 retain their own signatures. The typed inner storage does not establish a changed public ABI. Coordinate the local pointer and integer views with these float declarations when applying.

## Application boundary

The same map is traversed as CGridCursor through 012b4460 slot 10. The entry at +0 in ECX is also viewed as CResourceWorld at 00c36573, as CAmbientZone by its +14h emitter visits, and as CSequenceTrack by the grid's +0ch and +10h range and Finish call. The inline pair at +44h and cube at +4ch are consistent with the zone operations. These describe overlapping local views of the same receivers. The proposal preserves the landed receiver names for those operations and uses the typed delete's names for whole-object lifetimes. Reconcile those views in one header with the existing registry walkers before applying. Do not introduce extra base subobjects.

The voice methods use CSoundResource. The factory at 00c2a3d0 constructs it via 00c37770 and the release path passes it unchanged to 00c37930 when the +10h count reaches zero. CodaApi documents the corrected destructor name. The event and resource callers overlap EventScripts and EventObjects, and the list methods depend on UnkeyedLists. This package records decisions only to keep those callers and the shared headers coordinated.

## Inherited cleanups

The following cleanups follow their parent when applied under RP-1.

| Parent | Cleanups |
| --- | --- |
| 00c2a490 | 01213555, 01213560 |
| 00c363e0 | 0121445b |
| 00c364a0 | 0121446d, 01214475 |
| 00c36590 | 0121448a, 01214495 |
| 00c36ab0 | 012144d0 |
| 00c36b00 | 012144f0 |
| 00c37130 | 01214599, 012145a4 |
| 00c372c0 | 012145b6, 012145be |
| 00c37470 | 012145e0 |
| 00c37720 | 01214640 |

## Additional address references

- 00c36290  `?FreeAllocation@CResourceWorld@@QAEXPAX@Z`  
  one-source:00c2a5a0 CReleaseEmitterVisitor and 00c36590 destruction. The release visitor passes the same receiver as its allocation sibling. Slot 17 on the +14h allocation registry detaches by owner. This destroys the matching emitter through 00c44f80 and frees it.
- 00c36490  `?Finish@CSequenceTrack@@QAEXK@Z`  
  one-source:libpk/CGridCursorOwners.h and 00c36ea0 UpdateCell. The flagged rebuild path calls Finish on the track with the current unsigned cell index. Retail E9 reaches 00c363e0 without adjusting ECX or the stack argument.
- 00c36690  `??1CAllocateVisitor@@UAE@XZ`  
  one-source:00c362f0 CAllocateVisitor, table 012b50cc slot 1. The allocation walk sets 012b50cc, whose first slot forwards to AllocateFor. Its deleting wrapper 00c366a0 calls this body at +3. This restores the CEventVisitor table 012b465c.
- 00c377e0  `?GetEventManager@CSoundResource@@QAEPAUCSoundEventManager@@XZ`  
  one-source:00c37770 resource construction and 00c377f0 voice handling. The voice check passes the resource unchanged. This follows owner offsets 0, 0, 4 and returns the manager at +38h. Its caller immediately invokes manager slot 28 on the result.
- 00c377f0  `?DropFinishedVoice@CSoundResource@@QAEXXZ`  
  one-source:00c37840 resource update and 00c37930 release. The update checks the voice on the same 14h-byte object that stores the peak at +0ch. This skips -1, queries manager slot 28 and conditionally resets +4 to the constructor sentinel.
