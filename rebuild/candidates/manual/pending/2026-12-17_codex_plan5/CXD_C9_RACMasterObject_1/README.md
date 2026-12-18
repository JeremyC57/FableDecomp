# CXD_C9_RACMasterObject_1

Base: 67c34f06e3dfe764490be0eeed65a07e0d44a3ee

10 decisions for 33 assigned records, including 23 related unwind records. No staged source, no verified moves.

## Coordination

The two RAC decision folders describe one read path. Both were checked together. Fifteen names passed against 35 pending ledger lines. The reservation scan of 44 physical rows reported exactly two parked D4 callers, 00c4ceb0 and 00c62df0. Neither receives a decision. The two wrappers share a deleting-destructor spelling. Resolve their bindings with the coordinator before applying the class changes.

The retail string at 012b8634 names PKRACMasterObject.cpp. The remote-read caller at 00c3bf30 supplies the callback, flags, reader, sizes and destinations. Its block reads distinguish the padded local-slave path from the direct slave path. The offset +8 increments on a failed submission or failed completion. This explains the change from Reset to RecordFailure and the success test in Complete. The callback at 00c62c30 already binds PKRACMasterObject::ReceiveObject. Keep 0139ca38 with its data owner.

## Evidence per name

These are descriptive names. A VC7.1 declaration probe checked decorated spellings. Neither the probe nor the executable file strings establish original parameter type names. Verify the signatures, callers, tests and object equality when applying.

- 00c4c2f0 `??0PKRACMasterObject@@QAE@PAUIUserCallback@@K@Z`  00c4cc90 constructs 0x30 bytes with the callback at +0x0c and the flags at +0x2c. The three initial stores clear the sent, received and failure counts. Complete uses all five fields.

- 00c4c330 `?RecordFailure@PKRACMasterObject@@QAEXXZ`  The failed submission branches of both load routines increment +8 under the lock at +0x10. Complete passes success only when this count is zero.

- 00c4c370 `??1PKRACMasterObject@@QAE@XZ`  Line 8 diagnoses destruction before finalisation. It destroys the lock at +0x10. Finalize calls this body on its empty path.

- 00c4c440 `?Complete@PKRACMasterObject@@QAEXXZ`  Lines 29 to 32 diagnose zero sends, outstanding objects, a missing callback and an unfinished dependency list. Then callback slot 0 receives the result and context.

- 00c4c6c0 `?SendObject@PKRACMasterObject@@QAEXXZ`  Line 71 rejects a finalised dependency. On a successful submission both load paths call this method to increment the sent count at +0 under the lock.

- 00c4c7a0 `?ReceiveObject@PKRACMasterObject@@QAEX_N@Z`  Line 79 checks the count. The existing 00c62c30 call supplies the success flag. A failed receive increments +8. The last receive after finalisation calls Complete.

- 00c4c8b0 `?LoadLocalSlave@PKRACMasterObject@@QAEXPAUCAsyncFileReader@@KKKPAEK@Z`  Lines 98 and 105. ReadRemote at 00c3bf30 supplies reader, start block, block count, padding, destination and byte count. The method allocates the local slave at 00c62c70 for the padded read.

- 00c4cab0 `?LoadSlave@PKRACMasterObject@@QAEXPAUCAsyncFileReader@@KKPAE@Z`  Lines 124 and 129. ReadRemote submits aligned blocks with this path. It constructs the base slave at 00c62e20 and reads directly into the destination.

- 00c4cc90 `?CreateRACMasterObject@@YIPAVPKRACMasterObject@@PAUIUserCallback@@K@Z`  Line 146 reports allocation failure. ReadRemote passes callback and flags in ECX and EDX. The new 0x30-byte object goes to the two submit paths and Finalize.

- 00c4cd80 `?Finalize@PKRACMasterObject@@QAE_NXZ`  Line 41 guards a second finalisation. Sets +0x28, destroys an empty request or calls Complete when received equals sent. ReadRemote consumes its boolean result.
