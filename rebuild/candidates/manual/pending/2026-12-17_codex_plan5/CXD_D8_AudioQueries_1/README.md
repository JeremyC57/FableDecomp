# CXD_D8_AudioQueries_1

Base: 48e4c0771ecf15f3ddc9fa3602aafd1fa610593f

These 37 audio records cover orders 90–92, 166, 195–197, 540, 546, 633–637, 654, 903, 916, 967, 968, 1044, 1045, 1047 and 1049. The 26 proposals cover 16 split_unknown and 10 standin records. The pending check passed against 190 ledger lines. The lane check returned RESERVED_OK. This is a decisions-only handback because the declarations and local copies below span multiple coordinated kits. No stage or header claims.

## Mailbox identity

CInstance construction at 00c39130 and dispatch at 00c38d60 use the same five mailbox offsets. Each query acquires its protection instance, reads the queue at +18h and calls slot 2. That slot zeroes EAX and tests the occupancy field, returning count 0 or 1. Each caller tests all of EAX. The long result follows PKCMailbox::GetCount at 00c4be10 and the frame queue binding in 00c49610.

| Mailbox | Offset | Constructor | Dispatch call | Queue table | Count target |
|---|---|---|---|---|---|
| Final | 0c | 00c39290 | 00c390e1 | 012b5484 | 00c39ef0 |
| Format | 40 | 00c39450 | 00c38dac | 012b5494 | 00c3a0f0 |
| Frame | 74 | 00c39610 | 00c38fa2 | 012b54a4 | 00c3a2f0 |
| Start | ac | 00c397d0 | 00c38d9c | 012b54b4 | 00c3a500 |
| Stop | d8 | 00c39990 | 00c39074 | 012b54c4 | 00c3a6e0 |

The done-frame queue at streamer +1ch uses the same pattern. Both 00c49610 and 00c49620 use 00c49c30. Coordinate this row with CodaStreams and the other five with InstanceLifetime. The five standalone destructors in LEFT.tsv each destroy the semaphore and critical section. A direct call, branch and absolute pointer search gave no individual owner. The channel destructors 00c39ba0 through 00c39ce0 inline that cleanup at their own offsets.

RP-1 ties 012147b0 to 00c386a0, 012147d0 to 00c386f0, 012147f0 to 00c38740, 01214810 to 00c38790, 01214830 to 00c387e0 and 01214a10 to 00c39af0. The first five remain blocked on their respective parents.

## Sound controls and registry

At 00c266e0 the pool element installs 012b3fdc. The first nine slots agree with libpk/CPooledResource.h. The gain, pitch and pan stores match the corresponding CPKVoiceParams fields at +24h, +28h and +40h relative to resource +24h. Both EventStop and EventRelease call IsActive before Deactivate. Their distinct slots distinguish identical bodies. Slot 9 clears the output and returns float zero. The event and group declarations in libpk/CSoundEventGroup.h identify the position query followed by playback kind and playing status. Coordinate the virtual declarations with PooledResources.

The lookup at 00c2a340 follows the existing CGridCursorWorld declaration at 00c36ea0 and the provider access in 00c2a390. The +68h lookup is the same registry map used at 00c2a320. Keep the existing track and grid names for these method declarations and reconcile those local views with ResourceMaps before porting. The +38h registry list at 00c2a3d0 receives the 14h-byte sound resource through 00c37770 and increments its +10h reference count. Coordinate the CSharedEntry and CSharedEntryTable constructor models in both rows with CSoundResource and CResourceRegistry and the CSoundBank view at 00c44ce0. No additional base offsets are implied.

## Emitter timing

The call at 00c08c16 forwards its third argument from system +70h. The PKCDeferredBank declaration in libpk/CSoundSystemOwner.h gives this parameter as int. The bank constructor 00c14e40 passes a zero tick and this parameter through 00c14ec1 to its own +70h member. The next member starts at +78h. At 00c14f23 it passes itself to 00c2a8c0, which stores the bank at registry +0. The bank in turn stores the registry at +8.

The ambient event test at 00c44bf1 and the delay call at 00c61cc1 both follow the four offset-zero links before selecting +70h. The trigger test at 00c46fb0 and the second delay call at 00c62423 both follow offsets 0, 4 and 0, the latter through 00c623f0. Both event tests compare the first word as unsigned. PickDelay at 00c2d100 adds this word to its result and uses the second word as a floating period. The constructor copies the incoming int bits unchanged. Keep CEmitterDelay from EmitterIndex for the same receiver. Port the CDiceSeedPair declaration in 00c14e40 with the Atmos decisions and the CClock declarations at 00c44bd0 and 00c46f90 together. The existing EmitterIndex names need no changes.

## Typed callbacks and index keys

The abstract visitor tables each contain purecall and their own deleting wrapper. The three installations at 00c2efb0, 00c2efe0 and 00c2f010 agree with the resets by the three CRecordTransferVisitor destructors in BankTransfer. These are the typed callback bases. The separate stack adapters perform the dereference before dispatch. The PKCTRItemVisitor declaration in libpk/PKCTRList.h currently declares only slot 0. The coordinator must reconcile the virtual destructor and the shared T spellings at 00c2f3b0, 00c2f3e0 and 00c2f410 before a header port.

The driver and sample value/key comparators call the same +4 getter within each family. Port all four local copies together at 00c3af40, 00c3af70, 00c3af90, 00c3afb0 and their counterparts 00c3b4d0, 00c3b500, 00c3b520, 00c3b540. The node types follow the BankIndexes constructor decisions and the existing sample node declaration.

## Vendor checks

GameCODA 2.10 CODAApi.lib CodaSource section 67 and Coda2DSource section 26 both match all eight bytes of IsCreated. Coda2DSource section 35 matches all 39 bytes of SetPan. The 00c35f20 CodaApi wrapper must use the float signature in place of its current Boolean stand-in. A VC7.1 probe confirmed both delay symbols, Acquire, the pooled position signature and all six visitor table and deleting wrapper spellings.

LEFT.tsv includes five dependent cleanup records. The unresolved mailbox destructors at 00c386a0 through 00c387e0 remain their parents.

## Additional address references

- 00c265e0  `?EventStop@CPooledResource@@UAEXPAUCSoundEventManager@@@Z`  
  one-source:012b3fdc slot 1 and libpk/CPooledResource.h. An active resource tail-calls Deactivate at 00c265e9. The declared stop slot precedes both gain and pitch.
- 00c26600  `?SetUserGain@CPooledResource@@UAEXPAUCSoundEventManager@@M@Z`  
  one-source:012b3fdc slot 2 and libpk/CPooledResource.h. Stores the second argument at +48, the gain member in the embedded voice parameters at +24. The declared slot determines the float type.
- 00c26620  `?SetUserPitch@CPooledResource@@UAEXPAUCSoundEventManager@@M@Z`  
  one-source:012b3fdc slot 3 and libpk/CPooledResource.h. Stores the second argument at +4c, immediately after gain. This is the declared float pitch slot.
- 00c26630  `?EventRelease@CPooledResource@@UAEXPAUCSoundEventManager@@@Z`  
  one-source:012b3fdc slot 4 and libpk/CPooledResource.h. This tests IsActive and jumps to Deactivate at 00c26639. The release slot lies between pitch and position.
- 00c266a0  `?ApplyPan@CPooledResource@@UAEXPAUCSoundEventManager@@M@Z`  
  one-source:012b3fdc slot 7 and libpk/CPooledResource.h. Writes the float argument at +64 after the position record. The declared pan slot is between position parameters and the position flag.
- 00c266b0  `?GetPosition@CPooledResource@@UAEMPAUCSoundEventManager@@PAJ@Z`  
  one-source:012b3fdc slot 9 and libpk/CSoundEventGroup.h. After the shared nine-slot sound interface, slot 9 returns float zero and clears the second argument through a long pointer. Both sound event and group declare this position query before playback kind and playing status.
- 00c2d0c0  `??0CEmitterDelay@@QAE@KH@Z`  
  one-source:00c14ec1 and libpk/CSoundSystemOwner.h. PKCDeferredBank initializes its delay object at +70 with zero and the int parameter passed through by 00c08c16. The first word is read as an unsigned timestamp by 00c44bd0. PickDelay at 00c2d100 uses both words.
- 00c2d0f0  `?GetTime@CEmitterDelay@@QBEKXZ`  
  one-source:00c44bf1 and 00c46fb0. Two unsigned event comparisons read this first word, at +70 in the owner. The same chains reach the delay picker via 00c61cc1 and 00c62423. Both landed callers use the const unsigned long getter.
- 00c2f440  `??_G?$PKCTRItemVisitor@USSampleHeader@@@@UAEPAXI@Z`  
  compiler. Slot 1 of 012b4964 resets the abstract SSampleHeader visitor table, conditionally deletes the object and returns this. The transfer visitor at 012b497c restores that same base via 00c2f3b0.
- 00c2f460  `??_G?$PKCTRItemVisitor@USDriverRecord@@@@UAEPAXI@Z`  
  compiler. Slot 1 of 012b496c resets the abstract SDriverRecord visitor table, conditionally deletes the object and returns this. The transfer visitor at 012b4984 restores that same base via 00c2f3e0.
- 00c2f480  `??_G?$PKCTRItemVisitor@UCEventRecord@@@@UAEPAXI@Z`  
  compiler. Slot 1 of 012b4974 resets the abstract CEventRecord visitor table, conditionally deletes the object and returns this. The transfer visitor at 012b498c restores that same base via 00c2f410.
- 00c393f0  `?GetCount@CInstanceFinalMailbox@@QAEJXZ`  
  one-source:00c39130 construction and 00c390e1 state query. The final mailbox at CInstance +0x0c locks itself and calls queue slot 2 at 00c39422. Its target 00c39ef0 returns the full register count 0 or 1 from queue +0x08. The caller tests EAX. The signed long follows PKCMailbox::GetCount at 00c4be10.
- 00c395b0  `?GetCount@CInstanceFormatMailbox@@QAEJXZ`  
  one-source:00c39130 construction and 00c38dac state query. The format mailbox at CInstance +0x40 locks itself and calls queue slot 2 at 00c395e2. Its target 00c3a0f0 returns the full register count 0 or 1 from queue +0x10. The caller tests EAX. The signed long follows PKCMailbox::GetCount at 00c4be10.
- 00c39770  `?GetCount@CInstanceFrameMailbox@@QAEJXZ`  
  one-source:00c39130 construction and 00c38fa2 state query. The frame mailbox at CInstance +0x74 locks itself and calls queue slot 2 at 00c397a2. Its target 00c3a2f0 returns the full register count 0 or 1 from queue +0x10. The caller tests EAX. The signed long follows PKCMailbox::GetCount at 00c4be10.
- 00c39930  `?GetCount@CInstanceStartMailbox@@QAEJXZ`  
  one-source:00c39130 construction and 00c38d9c state query. The start mailbox at CInstance +0xac locks itself and calls queue slot 2 at 00c39962. Its target 00c3a500 returns the full register count 0 or 1 from queue +0x14. The caller tests EAX. The signed long follows PKCMailbox::GetCount at 00c4be10.
- 00c3ab20  `?GetKey@SDriverIndexNode@@QBEABKXZ`  
  one-source:012b5578 slots 0–3 and 00c3ab30. The driver node stores its unsigned long index at +4. All four comparator bodies read it through this address. Slot 3 at 00c3afb0 calls the const getter by member pointer for an unsigned comparison.
- 00c3b0b0  `?GetKey@SSampleIndexNode@@QBEABKXZ`  
  one-source:012b5650 slots 0–3 and 00c3b0c0. The eight-byte sample node in libpk stores its unsigned long index at +4. All four comparators read this reference. Slot 3 at 00c3b540 uses the const getter in its typed member pointer.
- 00c3cfb0  `?IsCreated@CCodaSource@@UBE_NXZ`  
  sdk:vendor signature. GameCODA 2.10 CodaSource section 67 and Coda2DSource section 26 match all eight bytes. Slot 2 of 012b5a88, 012b5ab0 and 012b7b88 inherits the same test of the source index at +0c against -1.
- 00c445c0  `?SetPan@CCoda2DSource@@QAEXM@Z`  
  sdk:vendor signature. GameCODA 2.10 Coda2DSource section 35 matches all 39 bytes. CODA_2DSourceSetPan at 00c35f20 calls it at 00c35f3b. The FPU compares the float at +fc and changes to it set dirty bit 0x200 at +14.
- 012b4964  `??_7?$PKCTRItemVisitor@USSampleHeader@@@@6B@`  
  one-source:00c2efb0 installation and 00c2f3b0 transfer visitor teardown. The abstract typed visitor takes SSampleHeader through slot 0 of 012b497c. Its base stores purecall followed by deleting wrapper 00c2f440. The typed callback is declared in libpk/PKCTRList.h.
- 012b496c  `??_7?$PKCTRItemVisitor@USDriverRecord@@@@6B@`  
  one-source:00c2efe0 installation and 00c2f3e0 transfer visitor teardown. The abstract typed visitor takes SDriverRecord through slot 0 of 012b4984. Its base stores purecall followed by deleting wrapper 00c2f460. The typed callback is declared in libpk/PKCTRList.h.
- 012b4974  `??_7?$PKCTRItemVisitor@UCEventRecord@@@@6B@`  
  one-source:00c2f010 installation and 00c2f410 transfer visitor teardown. The abstract typed visitor takes CEventRecord through slot 0 of 012b498c. Its base stores purecall followed by deleting wrapper 00c2f480. The typed callback is declared in libpk/PKCTRList.h.
