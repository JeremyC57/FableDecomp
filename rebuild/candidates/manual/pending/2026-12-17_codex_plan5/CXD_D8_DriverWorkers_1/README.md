# CXD_D8_DriverWorkers_1

Base: e418378613351e2c54cee2ad86bd103e35be612e

## Pass 33 comparison

The earlier counts and evidence below describe the initial review. The current DECISIONS.tsv contains 17 proposed names. No earlier source patch is included.


**Changed proposals**

- 00c26de0. The current target differs from the previous CSOUNDEVENT_WINDOW leaf. The type or signature changed. The supporting evidence is listed below. Recheck all callers before implementation.

## Original review

Seventeen decisions and nineteen dependent unwinds. Pending check passed against 345 ledger lines. Kit reservation check passed. Of 40 scanned addresses, two wrappers are parked D4. Decisions only. No source edits, header claims, builds or measured moves.

## Evidence

CSoundEventManager at 00c11d00 constructs both 40h-byte helpers. Its destructor at 00c13470 destroys their queues. Each helper embeds a handler at +4 and a queue at +0ch and retains the manager at +3ch.

| Manager offset | Helper | Handler | Queue | Worker thread | PostRequest |
| --- | --- | --- | --- | --- | --- |
| +7b8h | 012b401c | 012b4018 | 00c26c10 | 012b4010 | 00c26a60 |
| +7b4h | 012b4030 | 012b402c | 00c27070 | 012b4024 | 00c26ec0 |

The first handler at 00c267e0 processes a CPooledResource. The second at 00c26de0 processes a CStreamBuffer through FinishLoading at 00c26090. The request flags at +76h and +16h and the distinct vector insertion helpers 00c14270 and 00c14080 distinguish the queues. The thread methods at 00c26b20 and 00c26f80 already bind the two PKC worker thread names. They consume the vectors under their locks, stop at a null request and invoke the corresponding handler slot otherwise. The queue names follow those two owners. No PDB / RTTI name found for these private methods. Insufficient naming evidence for proven spellings.

## Dependencies

- Wait for CX_C8_ThreadCompletion_1 before application. That kit owns 00c14560 and 00c14630 with eight unwinds as Join callers. It also owns the thread destructor binder 00c2a2d0. Recheck the live tracker and reservations after it lands. Coordinate PKCThread and parked D4 deleting wrappers 00c14720 and 00c14740. PKCThread carries the two worker thread vtables and destructor tail jumps.
- Link both manager overlays to the shared libpk/CSoundEventManager.h layout. The queue declarations follow the established PKCRequest and PKCStreamRequest vectors. Reconcile their handler interfaces with the CPooledResource and CStreamBuffer declarations before an actual port. Include TriggerRefs and the relanded 00c11950 for the prior CSOUNDEVENT_WINDOW hold at 00c26de0.
- Orders 243, 362, 363, 541, 1030 and 1031 were transferred for closure.

## Additional address references

- 00c14700  `??1CStreamLoadWorker@@QAE@XZ`  
  one-source:00c13470 and 00c26a30. Destroys only the +0ch queue via 00c14630. Manager destruction inlines this on the +7b8h helper.
- 00c14710  `??1CStreamBufferWorker@@QAE@XZ`  
  one-source:00c13470 and 00c26e90. Destroys only the +0ch queue via 00c14560. Manager destruction inlines this on the +7b4h helper.
- 00c26a30  `??0CStreamLoadWorker@@QAE@PAUCSoundEventManager@@@Z`  
  one-source:00c11d00 and 00c267e0. Manager passes itself. Builds the load handler at +4 and its queue at +0ch, then retains the manager at +3ch.
- 00c26cd0  `?Push@PKCWorkerQueue@@QAEXPAUPKCRequest@@@Z`  
  one-source:00c26a60 and 00c14270. Under the queue lock appends a PKCRequest pointer to +18h and releases the +28h semaphore.
- 00c26e90  `??0CStreamBufferWorker@@QAE@PAUCSoundEventManager@@@Z`  
  one-source:00c11d00 and 00c26de0. Manager passes itself. Builds the buffer handler at +4 and its queue at +0ch, then retains the manager at +3ch.
- 00c27130  `?Push@PKCStreamWorkerQueue@@QAEXPAUPKCStreamRequest@@@Z`  
  one-source:00c26ec0 and 00c14080. Under the queue lock appends a PKCStreamRequest pointer to +18h and releases the +28h semaphore.
