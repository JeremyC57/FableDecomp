# CXD_C8_PKCThread_1

Base: e418378613351e2c54cee2ad86bd103e35be612e

Eight decisions following DriverWorkers. Pending check passed against 345 ledger lines. Kit reservation check passed. Thirteen addresses scanned, including parked D4 00c2a2e0, 00c26a80 and 00c26ee0. No source edits, header claims, builds or measured moves.

## Evidence

The existing PKCThread::Join at 00c2a2a0 consumes a completion semaphore at +4 and a thread handle at +0ch. The constructor installs 012b4148, builds the semaphore with counts 0 and 1 and stores the stack size at +8. StartThread forwards this word to CreateThread at IAT 0143fe68 and stores the handle at +0ch. The unsigned long signature follows the Win32 stack size declaration on this target. Both queue constructors install their respective concrete worker tables before calling StartThread.

AsyncThreadProc at 00c2a210 invokes slot 1 and signals completion at 00c36170. The two-slot base table places the deleting destructor 00c2a2e0 before 00c2a260. The deleting destructor and both worker tails at 00c26aa0 and 00c26f00 reach 00c2a2d0. It restores the same table and destroys the semaphore via 00c36140. No PDB / RTTI name found for these private methods. Insufficient naming evidence for proven spellings.

## Dependencies

CX_C8_ThreadCompletion_1 owns 00c2a2d0 as the binder of the CSemaphore destructor. Apply only after that dependency lands and a fresh tracker and reservation check confirm availability. Keep its Join naming. Include the DriverWorkers queue constructors and both tail jumps when porting. The second tail is visible at 00c26f00 even though the relocation table lists only the first. Coordinate all three parked wrappers. Orders 1063, 1065, 259, 226, 227 and the three destructor addresses in 148 were transferred here.

The queue constructor at 00c26c10 installs the 012b4010 table. Its first slot 00c26a80 calls 00c26aa0, its second slot 00c26b20 processes the next PKCRequest. The parallel stream queue constructor at 00c27070 installs 012b4024. Its first slot 00c26ee0 calls 00c26f00 and its second slot 00c26f80 processes the next PKCStreamRequest. The worker class names are the landed ProcessNextRequest owners.

## Additional address references

- 00c2a230  `??0PKCThread@@QAE@K@Z`  
  one-source:00c2a2a0 and 00c2a270. Installs 012b4148, constructs the completion semaphore at +4 and stores the unsigned stack size at +8 for CreateThread.
- 00c2a270  `?StartThread@PKCThread@@QAEXXZ`  
  one-source:00c26c10 and 00c27070. Both worker queues start their thread here. Launches 00c2a210 and saves the handle that PKCThread::Join closes at +0ch.
