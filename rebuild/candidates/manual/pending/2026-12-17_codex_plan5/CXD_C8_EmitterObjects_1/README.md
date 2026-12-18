# CXD_C8_EmitterObjects_1

Base: e418378613351e2c54cee2ad86bd103e35be612e

## Scope

The emitter, its key, source list and visitors account for 24 records. The pending check accepted 17 decisions against 37 ledger lines, covering thirteen split_unknown and four standin addresses. The reservation check returned RESERVED_OK. Seven cleanups inherit their parent spellings under RP-1. LEFT.tsv names two external compatibility dependencies already in EventScripts. No staged changes or header claims.

## Emitter identity

Package 03 proved the traversal spelling at 00c2c0d0 as ?ForEach@?$PKCTRList@VCSoundEmitter@@@@UAEXPAX@Z. That method occupies slot 10 of 012b4510 at CInstanceRegistry +34h. The emitter index at 00c2c250 reads the key at +8 as CEmitterKey. The following retail evidence connects those names to the factory, constructor and destructor.

1. At 00c2bb3b the factory constructs the two-word lookup key through 00c38330. Lookup at 00c2bb53 uses +34h slot 17. The factory calls 00c2baf0 at 00c2bb5d to replace an existing match and destroys the temporary key via 00c38350 at 00c2bb6e.
2. The factory allocates 60h bytes and calls 00c37c90 at 00c2bbd1. The constructor installs 012b5370 at 00c37cbe and stores the registry at +4. It constructs the embedded key at +8 through 00c38330 at 00c37cc7. It installs the separate source list 012b5328 at +28h.
3. The unadjusted ESI pointer is pushed at 00c37d36, 00c37d65 and 00c37d71. Calls at 00c37d4b, 00c37d66 and 00c37d72 insert that same pointer into registry +4, the external list at +104h and registry +34h. There is no adjustment to a second object or subobject.
4. The call at 00c2bafb passes the same pointer to 00c37da0, which restores 012b5370 at 00c37dc0. Removal calls at 00c37dff, 00c37e1a and 00c37e26 reverse the three registrations. The member key is destroyed at 00c37e51.

## Source entries

The caller at 00c2c8b8 passes a CEvent to 00c2bcf0. Slot 0 at 012b44b8 compares the script at event +4 with emitter +8 and forwards the event at 00c2bac3 to 00c37990. This constructs CAmbientSource via 00c47340 with the emitter and event. The sister operation at 00c2bad0 reaches 00c37b90 and the source destructor 00c473f0. The event traversal through 00c37bd0 and 00c379f0 uses the same creation path. The emitter's source list at +28h uses 00c38070 and 00c38130 from package 03. The visitor at 012b5284 reaches CAmbientSource::Update through 00c37970.

## Application boundary

Coordinate 00c2baf0 and 00c2bb10 with EventScripts, the 00c37da0 exclusion in StreamInstance, parked 00c2bea0 and the 00c47340 declaration in AmbientSourceVisitors. The existing DestroyInstance binder has a CInstance pointer and the factory has local key and constructor projections. Replace those consistently with CSoundEmitter and CEmitterKey. Keep CInstance for the stream class. An isolated VC71 declaration probe confirmed the proposed emitter and key constructor spellings.

Carry 01214660 with 00c37990, 01214687 with 00c37c40, 01214699, 012146a4 and 012146ac with 00c37c90, 01214710 with 00c38260 and 01214730 with 00c382b0.

## Cleanup dependencies

- 01214699 follows 00c37c90 under the assignment ledger. Carry it with the parent and check its existing unwind association.
- 012146a4 follows 00c37c90 under the assignment ledger. Carry it with the parent and check its existing unwind association.
- 012146ac follows 00c37c90 under the assignment ledger. Carry it with the parent and check its existing unwind association.

Apply the 00c37c90 proposal after CX_C8_EmitterIndex_2. Its constructor and cleanup rows are also binders in that kit. Preserve the SyncVoice3D call at 00c37ad0 and refresh the proof on the landed parent source.

These cleanup entries have no independent decision or verified move.

## Additional address references

- 00c37ec0  `??1CAmbientSourceUpdateVisitor@@UAE@XZ`  
  one-source:00c37c90 emitter registration and 00c2c0d0 typed traversal. Slot 1 of 012b5284 calls this via 00c37ed0. Restores 012b527c. Slot 0 at 00c37970 forwards each source to 00c47300.
- 00c37ef0  `??_GCAmbientSourceVisitor@@UAEPAXI@Z`  
  compiler. Slot 1 of 012b527c restores that same table before the optional deallocation. Slot 0 is pure and 00c37ec0 returns to this table.
- 00c37f10  `??1CCreateEntryVisitor@@UAE@XZ`  
  one-source:00c37c90 emitter registration and 00c2c0d0 typed traversal. Slot 1 of 012b528c points to 00c37f20. Its call at +3 reaches this destructor. Cleanup 01214687 uses it after 00c37c40 traverses the script events. The table store is 012b465c, the event visitor base.
- 012b527c  `??_7CAmbientSourceVisitor@@6B@`  
  one-source:00c37c90 emitter registration and 00c2c0d0 typed traversal. The abstract source visitor starts with a pure slot followed by 00c37ef0. Destructor 00c37ec0 installs this table after visiting the emitter's +28h list.
- 012b528c  `??_7CCreateEntryVisitor@@6B@`  
  one-source:00c37c90 emitter registration and 00c2c0d0 typed traversal. Installed by 00c37bd0 for the traversal at 00c37c40. Slot 0 is 00c379f0 and tail jumps to CreateEntry. Slot 1 is the deleting wrapper at 00c37f20.
