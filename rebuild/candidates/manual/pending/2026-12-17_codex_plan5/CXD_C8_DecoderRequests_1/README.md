# CXD_C8_DecoderRequests_1

Base: 627fbf6284c706e9573b0fe13c09b03a2f2efc89

20 decisions, 13 dependent unwind records and two unresolved symbols. Decisions only. No changes to package 02, source edits, shared header claims, builds or measured moves. DECISIONS.tsv gives the evidence per name. The pending check passed for 20 decisions against 141 ledger lines including package 02, the stream instance decisions and AudioStorage. All 20 decisions passed the reservation check and demangle as intended. The wider scan covered 44 addresses and identified two unavailable binders.

## Decoder request path

The retail executable has one function pointer at 012b8034, followed at 012b8038 by the CASyncDecoder.cpp file string. That pointer is 00c47f10. Its switch and the matching request builders identify the operations. The retail accessors each return the address of a field in the 40h-byte record. The forwarder at 00c47f00 adds 18h to the receiver and jumps to 00c48960.

| Case | Request builder | Accessor | Field | Reply post |
| --- | --- | --- | --- | --- |
| 1 Open | 00c484b0 | 00c47eb0 | +04 | 00c48be0 |
| 2 Close | 00c48560 | 00c47ec0 | +20 | 00c48a00 |
| 3 Seek | 00c48300 | 00c47ed0 | +24 | 00c48aa0 |
| 4 Read | 00c483a0 | 00c47ee0 | +34 | 00c48b40 |
| 5 Exit | 00c48430 | 00c47ef0 | +3c | 00c48c80 |

Open uses PKCFileManager and PKCBufferedReaderParams from the shared libpk headers. The wide string assignment at 00c16970 and the CPKDecompressedStream constructor at 00c62920 agree. Read takes the frame pointer that 00c38d60 passes after the streamer's virtual call. The class tag follows libpk/CCodaFrameStreamer.h. The seek and read replies both return position and user data. The open reply supplies the channel count, rate and length. The channel count interpretation follows its use by the frame streamer even though libpk/IAudioStream.h labels slot 5 GetState. No PDB / RTTI name found for the private methods. Insufficient naming evidence for a proven name.

## Coordination and exclusions

- Apply after CX_D9_CASyncDecoder_1 from package 02. Its 00c47f10 binder already supplies the proposed CloseReply and ExitReply mailbox types. Keep its request mailbox spelling at 00c47f00. Its 00c48640 and 012159e1 depend on the decoder base. Its 01214b09 cleanup refers to 00c48290. No new decision for the thread constructor, outer decoder constructor, Run or any reply post.
- The existing 38h-byte base at 00c485e0 sets the only vptr. The outer constructor at 00c48640 calls it and creates the thread without replacing that vptr. 00c48220 restores the same table. A table emitted by a base that declares its own Run could create a conflicting symbol with package 02's CASyncDecoder::Run. Resolve the shared class model and vtable emission together before applying the base names. No table rename proposed.
- Coordinate 00c484b0 and 012159a8 with CX_C8_AudioStorage_1 and keep its PKCWideString assignment. Coordinate 00c38cd0 and 00c38d60 with CXD_C8_StreamInstance_1. The reply pointers name the decoder-side views of the channels at instance +ac, +40, +74, +d8 and +0c. Preserve the receive-side mailbox names from the landed InstanceMailboxes kit.
- P2 owns caller 00c38a20 of Exit. The deleting wrapper 00c48750 calling 00c62750 is parked D4. The pending checker refused 00c62790 because the truth-lane unwind at 01216430 repeats its current self. No Read decision for that stream routine. The queue pointer in 00c48800 stays opaque pending the template owner's type reconciliation. No new template argument or CScriptHost.h claim.

## Additional address references

- 00c48860  `?Take@CDecoderRequestMailbox@@QAE?AUSDecoderRequest@@XZ`  
  string:0x012B3054 "PKCMailbox.h". Line 63 assertion. Waits on the semaphore, locks, checks the count and returns the popped record through a hidden result pointer. 00c47f10 receives SDecoderRequest by value.
- 00c62780  `?GetPosition@CPKDecompressedStream@@QAEJXZ`  
  one-source:00c47f10. The +8 position is updated by 00c626a0 and 00c62790. Seek and read replies use it. Returns -1 with no decoder.
- 00c628c0  `?GetUserData@CPKDecompressedStream@@QAEJXZ`  
  one-source:00c47f10. The +0ch word set by Seek is returned with the position in seek and read replies. Returns zero without a decoder.
- 00c628f0  `?GetChannels@CPKDecompressedStream@@QAEJXZ`  
  one-source:00c47f10. Case 1 passes the decoder slot 5 value in the channel field of the open reply. 00c38a40 and 00c38d60 forward that value as the channel count at 00c49820.
