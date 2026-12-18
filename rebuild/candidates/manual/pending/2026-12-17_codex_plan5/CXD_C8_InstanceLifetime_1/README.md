# CXD_C8_InstanceLifetime_1

Base: 3fdab94f5526af1e5fe08b7206902af35131a240

Eighteen decisions, eighteen dependent unwind records and one blocked destructor. Decisions only. No source edits, header claims, builds or measured moves. The tracker confirmed 23 stand-ins and 14 unresolved splits. The pending check passed against 828 ledger lines. The kit passed reservation. The wider scan covered 62 addresses including P1 and P3 contacts and five parked wrappers.

## Channel proof

The assertion path at 012b542c identifies CInstance. The manager at 00c2d2f0 constructs two instances of size 0x180 at +0x18. The instance constructor sets up five single-message queues, each immediately followed by its mailbox. The first two slots in each retail table match the landed PKCOneShotQueue operations listed below. The Start message is a struct with Pop and Push. The other four use classes with Take and Put. The distinct slots identify both three-word payloads despite their identical sizes.

| Channel | Instance offset | Queue table | Slots 0 and 1 | Mailbox offset | Constructor | Receive |
| --- | --- | --- | --- | --- | --- | --- |
| Final | +00 | 012b5484 | 00c39d50, 00c39e20 | +0c | 00c39290 | 00c392f0 |
| Format | +2c | 012b5494 | 00c39f30, 00c3a010 | +40 | 00c39450 | 00c394b0 |
| Frame | +60 | 012b54a4 | 00c3a130, 00c3a210 | +74 | 00c39610 | 00c39670 |
| Start | +94 | 012b54b4 | 00c3a330, 00c3a420 | +ac | 00c397d0 | 00c39830 |
| Stop | +cc | 012b54c4 | 00c3a540, 00c3a610 | +d8 | 00c39990 | 00c399f0 |

Each mailbox constructor stores its queue at +0x18 and passes zero and the supplied capacity to PKCSemaphore at +0x1c. The owner passes one. Preserve the landed InstanceMailboxes declarations for Receive and channel teardown. This evidence supersedes the CodaApi LEFT entry at 00c3a110. Its table's first two functions explicitly specialize PKCOneShotQueue for CInstanceFrameMessage. The constructor of the final queue at 00c39d30 is still on the shared-name route and has no decision here.

## Lifetime and precedence

For the lifetime and channel types, apply these decisions before the related calls in CXD_C8_StreamInstance_1. Keep that kit's manager signatures and its instance operations. The current 00c2d2f0 declares a pointer-valued Bind on the same receiver as the instance constructor and destructor. Port that argument as the scale float together with the 00c38850 SetScale declaration and coordinate its other caller 00c2d1e0 with P1. The manager destructor at 00c2d3b0 also destroys both instances.

Current at 00c38ac0 returns the first word received from the frame mailbox and caches position and user data at +0x174 and +0x178. State 3 of 00c38d60 reads the returned frame's sample count at +8. Teardown at 00c38b20 clears that count before returning the frame. The matching layout is in libpk/CCodaFrameStreamer.h. Coordinate the shared 00c38d60 body with CodaStreams and P3. The ramp at +0x138 occupies 0x34 bytes, calls ApplyGainToFrame at 00c3a7d0 and uses the timing and wrapping fields declared in libpk/CFader.h.

The existing 00c2baf0 emitter binder points the CInstance destructor name at 00c37da0, the unrelated 0x60-byte emitter destructor identified in StreamInstance. ONE_ADDRESS blocks a new decision for 00c38b20. Resolve that emitter alias with EventScripts, EmitterObjects and parked D4 00c2bea0 first. The four constructor callers 00c3a700, 00c3a720, 00c3a760 and 00c3a780 are parked D6. Preserve the separate self at 00c3a740 while updating its two calls. Refresh reservations, tracker and pending decisions after coordination and before a build.

## Additional address references

- 00c39130  `??0CInstance@@QAE@XZ`  
  string:0x012B542C ".\CInstance.cpp". Manager 00c2d2f0 builds two 0x180-byte elements at +0x18. Initializes the five mailbox channels, asynchronous decoder and ramp. Clears state at +0xf8 and sets scale at +0x17c to 1.
- 00c39f10  `??0?$PKCOneShotQueue@VCInstanceFormatMessage@@@@QAE@XZ`  
  one-source:00c39130 and 012b5494 slots 0 and 1. Initializes the format queue at +0x2c of CInstance before mailbox constructor 00c39450. The queue holds 3 message words and a filled flag. Slots 00c39f30 and 00c3a010 identify the template argument.
- 00c3a310  `??0?$PKCOneShotQueue@USInstanceStartMessage@@@@QAE@XZ`  
  one-source:00c39130 and 012b54b4 slots 0 and 1. Initializes the start queue at +0x94 of CInstance before mailbox constructor 00c397d0. The queue holds 4 message words and a filled flag. Slots 00c3a330 and 00c3a420 identify the template argument.
- 00c3a520  `??0?$PKCOneShotQueue@VCInstanceStopMessage@@@@QAE@XZ`  
  one-source:00c39130 and 012b54c4 slots 0 and 1. Initializes the stop queue at +0xcc of CInstance before mailbox constructor 00c39990. The queue holds one message word and a filled flag. Slots 00c3a540 and 00c3a610 identify the template argument.
- 00c3a7a0  `??1CRampedParam@@QAE@XZ`  
  one-source:00c38b20 and libpk/CFader.h. Empty out-of-line destructor called for the 0x34-byte object at +0x138. The instance constructor initializes it with two zero floats and 00c38d60 invokes the same object's frame gain operation.
- 00c3a8f0  `?IsSettledAtZero@CRampedParam@@QBEJXZ`  
  one-source:libpk/CFader.h and 00c38d60. Keep the measured const long predicate. Compares the elapsed and duration floats at +0x14 and +0x18 before checking the possibly wrapped value against zero. The only caller tests AL.
