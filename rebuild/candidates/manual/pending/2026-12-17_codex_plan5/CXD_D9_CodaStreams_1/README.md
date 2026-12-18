# CXD_D9_CodaStreams_1

Base: 89c90e5202fe00ef316fb6e54ac95f1e064ee93b

Ten names passed the pending check against 30 ledger entries. This return has no source changes or verified moves. The 27 rows in LEFT include 17 existing unwind records. Keep each cleanup with its parent.

## Ownership

The checked scope includes 30 physical rows. The reservation check identified three parked callers. The D4 deleting destructors at 00c49ac0 and 00c4a170 use the same temporary T::VecDel spelling. D6 owns 00c49640, which calls the mailbox through a placeholder fastcall declaration. Coordinate their bindings before changing the parent classes. No parked address receives a decision.

## Evidence

The retail table at 012b8138 contains these entries in order.

| Slot | Retail address |
|---:|---|
| 0 | 00c49470 |
| 1 | 00c49610 |
| 2 | 00c49620 |
| 3 | 00c49640 |
| 4 | 00c49410 |
| 5 | 00c49420 |
| 6 | 00c4a170 |

Use the class declarations in libpk/CCodaFrameStreamer.h. The existing callback definition already uses the class key. A fresh VC7.1 comparison must check the calling convention and each EH relocation. The code at 01215bad adds 0x1c to the receiver and tail-calls 00c49a70. The code at 01215ba2 adds 8 and tail-calls 00c49af0, a separate PKCStaticQueue specialization. Coordinate that unit before moving the frame queue.

| Address | Evidence for the decision |
|---|---|
| 00c49420 | Slot 5 of the streamer table. The owner stores the source at +4 and calls CODA_SetSourceVolume with the incoming float under g_soundLock. |
| 00c49610 | Slot 1 of the streamer table. Calls GetCount at 00c49c30 on the mailbox at offset 0x1c. |
| 00c49650 | The deleting destructor in slot 6 calls this destructor. It releases the source and drains the frames. CCodaFrameStreamer.cpp line 84 in the null-frame assertion. |
| 00c497e0 | The landed static callback takes a class pointer. Constructor 00c49820 registers it with the streamer itself as context. |
| 00c49820 | Constructor installs 012b8138. The trace names CCodaFrameStreamer.cpp lines 105 and 111. Update at 00c38d60 supplies channels, rate, frames, samples and scale. |
| 012b8138 | The same seven-slot table is installed by 00c49820 and 00c49650. Slot 0 binds the existing SubmitFrame method and slot 6 binds the deleting destructor. |
| 00c49a70 | Member at streamer +0x1c. Cleanup 01215bad targets this semaphore and critical section destructor, paired with the queue constructor at 00c49b30. |
| 00c49b30 | 00c49820 already binds this type. The constructor keeps the pointer at +0x18 and uses the count to initialize the semaphore at +0x1c. |
| 00c49ff0 | The 00c49650 receiver is streamer +0x1c. Wait on the semaphore, take the section and call queue slot zero. The caller destroys the returned frame. |
| 00c491b0 | Deletes the PCM array at +0x10 and clears the pointer. 00c49650 calls it on frames returned from the mailbox and 00c49ac0 uses it before deallocation. |
