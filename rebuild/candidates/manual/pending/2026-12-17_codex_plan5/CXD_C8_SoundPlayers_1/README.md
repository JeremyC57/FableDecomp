# CXD_C8_SoundPlayers_1

Base: d41dcb676bec2a0757950e55c145ca6fff181f96

## Pass 33 comparison

The earlier counts and evidence below describe the initial review. The current DECISIONS.tsv contains 24 proposed names. No earlier source patch is included.

The following previous self names are excluded. Their prior evidence is retained here only to explain the hold. Do not apply them from these notes.

- 00c21f20 (g30). The earlier tracker split the self from 00c131c0. The port must cover that caller and all associated cleanups.

**Caller corrections only**

- 00c21c20. Keep the landed CSoundEvent::Initialise self. Resolve the stale fourth argument model in 00c12940 against its CSample pointer. The prior CSoundEvent implementation is already superseded.

**Changed proposals**

- 00c29d00. The current target differs from the previous g31 leaf. The method changes from ResetLevel to EventStop. The supporting evidence is listed below. Recheck all callers before implementation.
- 00c29d60. The current target differs from the previous g31 leaf. The method changes from SetPlaybackParameter to SetUserPitch. The supporting evidence is listed below. Recheck all callers before implementation.
- 00c29d90. The current target differs from the previous g31 leaf. The method changes from ResetPlaybackState to EventRelease. The supporting evidence is listed below. Recheck all callers before implementation.

## Original review

## Scope

The sound player, group, allocation handler and event paths cover 33 records. The pending check accepted 25 decisions against 201 ledger lines. They cover 18 split_unknown and seven standin records. The reservation check returned RESERVED_OK. Four additional standin rows inherit their parents as cleanups under RP-1. Four vector bodies remain in LEFT.tsv. No source, vtable guards or header changes.

## Player identity

The physical player at 00c271f0 has table 012b4034. The entries at slots 0, 1, 6 and 7 are 00c275e0, 00c27620, 00c27670 and 00c27550. This is the table installed by CCodaPlayback at 00c27af0 and described by libpk/CCodaPlayback.h. In particular, the leading members include the event at +4 and source at +0ch. The constructor, destructor and typed Get at 00c13700 agree on CCodaPlayback in EventPools.

Play calls 00c21e90 at 00c27425 with the same pointer and the manager's event set at +2ch. This adds the playback to the queue at set +228h. The playback pool at set +1f8h is manager +224h. The update loop uses this pool and calls 00c27540 at 00c12029. TracePlaybacks calls 00c27760 at 00c1282f. The update wrapper jumps unchanged to 00c271e0. The detach call is at 00c20b77.

The existing Play declaration at 00c271f0, the release caller at 00c20b50 and libpk/CSoundEventGroup.h use CPhysicalPlayer as a local view. Applying CCodaPlayback requires aligning these declarations, the caller at 00c12000 and the status call at 00c127c0. Keep one object and one vtable. The decision here leaves the already covered EventPools and Faders callers untouched.

## Event dispatch

The 12-byte CSoundEventGroup at 012b40a4 has 00c29fa0 followed by 00c29d00, 00c29d30, 00c29d60 and 00c29d90. The shared prefix in libpk/CSoundEventGroup.h identifies the stop, gain, pitch and release methods. The group walks First at +8 and preserves Next at event +34h before dispatch. The three ReturnAndClear methods use separate event, playback and group pools at set +30h, +1f8h and +318h. A VC71 declaration probe reproduced each template spelling.

The 012b37fc base table has 00c21dc0 and 00c21d90. Both pool construction and teardown store it. The allocation handler at 012b3850 replaces them with 00c22e30 and 00c22080. It is installed for the duration of AllocateHandle. The event lookup and position initializer must remain coordinated with the 00c2bb10 caller in EventScripts. IsActive keeps the landed const spelling shared with StartEvent, so the nonconst opt-in declaration needs reconciliation. Initialise instead keeps the explicit CSample pointer in its shared declaration.

## Pool cleanup and limits

The EH funclet at 012134ab of 00c287e0 adjusts ECX by 43ch and the E9 at 012134b4 reaches 00c29ca0. The CHandleInfo model in libpk/PKCHandleBasedMemoryPool.h is backed by the four-byte nested class operations, 00c29840 Ufill and 00c294b0 uninitialized fill. The alternative pointer view in that header models direct access to one union member. A VC71 probe reproduced the std::vector destructor with the CHandleInfo allocator. No other selected vector cleanup has a comparable link to its parent.

The RP-1 cleanups 012133f6, 012133fe and 01213406 inherit 00c27760. The cleanup 0121343b inherits 00c27a60.

## Additional address references

- 00c20340  `?GetDistance@CSoundPosition@@QBEMABVC3DVector@@@Z`  
  one-source:00c34440 position use and 00c20390 constructor. The position record holds three floats and a listener-relative flag. Relative positions return the vector magnitude. Absolute positions subtract the listener before measuring distance. Keep the landed const receiver and vector reference.
- 00c20390  `??0CSoundPosition@@QAE@XZ`  
  one-source:libpk/LHAudioEventPosition.h and 00c11569 position setup. The position setter constructs the 10h-byte record before forwarding it to the voice. The same initialization is used by the event and emitter paths at 00c20a4f and 00c2bb77.
- 00c20840  `?IsActive@CSoundEvent@@QBEJXZ`  
  one-source:00c12940 StartEvent and the landed const state query. The body returns a full word for whether the event state at +ach is nonzero. The existing self and StartEvent binder agree on the const receiver and long result.
- 00c21c20  `?Initialise@CSoundEvent@@QAEXPAUCSoundEventManager@@JJJPAUCSample@@PAUCDriver@@JJJPBUSPKPlaybackRequest@@PBUSEventKey@@PBUSVoiceLevels@@_N666@Z`  
  one-source:libpk/CSoundEventGroup.h and 00c12940 StartEvent. StartEvent fills an event with manager, sample, driver and request fields. Keep the shared Initialise declaration, which identifies the fourth word after the manager as a CSample pointer.
- 00c21e20  `?FindInChildThenSelf@CSoundEventSet@@QAEPAVCSoundEvent@@J@Z`  
  one-source:libpk/LHAudioEventPosition.h and 00c1155a lookup. The position setter first looks up its event. The target passes the key address through slot 17 on set +d8h then on the set itself after a miss. Preserve the caller's event pointer result.
- 00c21f20  `?AllocateGroup@CSoundEventSet@@QAEPAVCSoundEventGroup@@XZ`  
  one-source:libpk/CSoundEventSet.h and 00c1325b group allocation. The caller takes a group for the event list. The target chooses the pool at set +318h and forwards to slot 1, the Take method for CSoundEventGroup.
- 00c21f30  `?ReturnEvent@CSoundEventSet@@QAEXPAVCSoundEvent@@@Z`  
  one-source:libpk/CSoundEventSet.h and 00c21f40 return path. The set adds 30h to the receiver, passes the address of the event argument and calls 00c22820. That pool is PKCFrallocStatic of CSoundEvent.
- 00c22060  `??0CSoundEventFailedAllocationHandler@@QAE@PAUCSoundEventManager@@J@Z`  
  one-source:00c22129 CSoundEventSet::AllocateHandle. The stack handler receives manager and key. It sets 012b3850 and is installed as the pool's temporary failure handler before allocation. The caller restores the default handler on exit.
- 00c22790  `??1CSoundEventFailedAllocationHandler@@UAE@XZ`  
  one-source:012b3850 slot 0 and 00c22100 AllocateHandle. The event handler's deleting wrapper at 00c22e30 calls the destructor. This restores the 012b37fc PKCFailedAllocationHandler table used by the pool.
- 00c22820  `?ReturnAndClear@?$PKCFrallocStatic@VCSoundEvent@@@@QAEXAAPAVCSoundEvent@@@Z`  
  one-source:00c21f30 and libpk/PKCFrallocStatic.h. The event pool at set +30h takes a reference to a pointer. This passes its value to virtual Return at slot 0 and then clears the supplied pointer at 00c2282c.
- 00c22a20  `?ReturnAndClear@?$PKCFrallocStatic@UCCodaPlayback@@@@QAEXAAPAUCCodaPlayback@@@Z`  
  one-source:00c22040 and libpk/CSoundEventSet.h. The playback pool at +1f8h receives a pointer reference at 00c22053. The target dispatches Return at slot 0 then clears the caller's pointer. The table 012b3a9c has Return at 00c22a40.
- 00c22b20  `?ReturnAndClear@?$PKCFrallocStatic@VCSoundEventGroup@@@@QAEXAAPAVCSoundEventGroup@@@Z`  
  one-source:00c222b0 group recycling and libpk/CSoundEventSet.h. The event group pool at +318h receives a pointer reference at 00c222c3. This passes the object to Return and clears the pointer. The table 012b3aa4 has Return at 00c22b40.
- 00c257e0  `??H@YI?AVC3DVector@@ABV0@0@Z`  
  one-source:00c458d0 ambient cube positioning and landed operator. The cube setter adds the centre vector to the relative corner offsets. The operator returns the three component sums and takes two const vector references. The caller and self agree on the fastcall spelling.
- 00c29ee0  `?RemoveEvent@CSoundEventGroup@@QAEXPAUCSoundEventManager@@PAVCSoundEvent@@@Z`  
  one-source:libpk/CSoundEventGroup.h and event removal at 00c21620. The routine unlinks an event, clears its Next and Group members and, for the final member, removes the group and returns it through 00c222b0 to the +318h group pool.
