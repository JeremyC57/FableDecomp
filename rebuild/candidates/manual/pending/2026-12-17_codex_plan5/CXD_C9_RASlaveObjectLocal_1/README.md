# CXD_C9_RASlaveObjectLocal_1

Base: 67c34f06e3dfe764490be0eeed65a07e0d44a3ee

5 decisions for 9 assigned records, including 4 related unwind records. No staged source, no verified moves.

## Coordination

The two RAC decision folders describe one read path. Both were checked together. Fifteen names passed against 35 pending ledger lines. The reservation scan of 44 physical rows reported exactly two parked D4 callers, 00c4ceb0 and 00c62df0. Neither receives a decision. The two wrappers share a deleting-destructor spelling. Resolve their bindings with the coordinator before applying the class changes.

The retail string at 012b93b8 names PKRASlaveObject_Local.cpp. Vtable 012b938c has only two slots before the diagnostic text, 00c62df0 and 00c62c30. Keep that shape when reconciling the existing constructor, destructor and callback models. The master at 00c4c8b0 constructs this local slave. Use its declaration and the callback together to validate length, padding and destination.

## Evidence per name

These are descriptive names. A VC7.1 declaration probe checked decorated spellings. Neither the probe nor the executable file strings establish original parameter type names. Verify the signatures, callers, tests and object equality when applying.

- 00c62bb0 `??1PKRASlaveObject_Local@@UAE@XZ`  The destructor reinstalls 012b938c, releases the buffer at +0x14 and destroys the slave base at 00c62e10. Slot zero calls it via the deleting wrapper at 00c62df0.

- 00c62c20 `?GetBuffer@PKRASlaveObject_Local@@QAEPAXXZ`  Returns +0x14, the buffer allocated at 00c62c70. The read at 00c4c8b0 uses this address as the destination for a padded block run.

- 00c62c30 `?OnComplete@PKRASlaveObject_Local@@UAEX_NJ@Z`  Slot 1 of 012b938c. On success it copies the requested byte range, then reports success or failure to ReceiveObject on the master at +4 and deletes the slave.

- 00c62c70 `??0PKRASlaveObject_Local@@QAE@PAVPKRACMasterObject@@KKKPAE@Z`  Lines 15 and 17. Constructs the slave base, installs table 012b938c and allocates the buffer. The padded call at 00c4c8b0 supplies owner, buffer length, copy length, offset and destination.

- 012b938c `??_7PKRASlaveObject_Local@@6B@`  The constructor and destructor both write this table. Its two retail words point to deleting wrapper 00c62df0 and OnComplete 00c62c30 immediately before the diagnostic text.
