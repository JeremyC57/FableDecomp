# CXD_C8_TimerThreads_1

Base: 558f7006b66e698e5b2750574379bd428774f5a6

Five descriptive decisions and five dependent cleanup records. The pending check passed for all five against 162 ledger lines, including ThreadCompletion and package 02. The reservation check passed on the decisions. The scan of 16 addresses found one parked D4 caller at 00c259c0. Decisions only, with no stage, header claims, builds or measured moves.

## Evidence

The retail store at 00c25a31 installs 012b3fa0. Its sole slot points to 00c259e0, the landed PKCTimerManager::ThreadMain. The next bytes at 012b3fa4 are the shutdown message, followed by the file name at 012b3fc4. The 14h-byte timer stores a shutdown byte, the Tick receiver, the rate and one more word. The 18h-byte CTimerHost owns that timer and the thread pointer at +14h. The shared libpk/CSoundEventManager.h and the constructor at 00c11d00 identify the owner.

The file string at 012b5090 and failure assertion at 00c355e0 identify PKCThreadManager. The thread entry 00c35510 treats its first word as a PKCThreadTarget pointer and signals its semaphore at +8. The handle is at +4. This 12-byte manager is separate from the polymorphic PKCThread with Join at 00c2a2a0 and handle at +0ch. DECISIONS.tsv gives the evidence per name. No PDB / RTTI name found for these private methods. Insufficient naming evidence for proven spellings.

## Dependencies

- Coordinate with ThreadCompletion at 00c355e0 and its cleanup records. Keep PKCThreadManagerProc and the 00c35510 PKCThreadManager and PKCThreadTarget types. The two optional parameters are thread stack size and priority.
- Apply after CX_D9_CASyncDecoder_1 and coordinate 00c48290 with CXD_C8_DecoderRequests_1. Both 00c25b10 and 00c48640 create this worker. Both 00c25c20 and 00c48290 destroy it. The 00c25c20 caller is present in source even though the assignment omits it. The parked deleting wrapper at 00c259c0 still needs the same destructor binding.
- Change the timer constructor and its table together, and verify that the one-slot table still reaches 00c259e0. Preserve the established signatures of the timer target and ThreadMain. The unwind records must regrade with their parent.

## Additional address references

- 00c25a20  `??0PKCTimerManager@@QAE@MJPAUPKCTimerTarget@@@Z`  
  string:0x012B3FC4 ".\PKCTimerManager.cpp". The constructor at 00c25b10 initializes its first 14h bytes through this member. Stores the target at +8 and the float tick rate at +0ch, clears the shutdown flag and installs 012b3fa0.
- 00c354a0  `??1PKCThreadManager@@QAE@XZ`  
  one-source:00c355e0 and 00c35510. Waits for the semaphore at +8 signaled by PKCThreadManagerProc, sleeps 20 ms and closes the thread handle at +4. Both 00c48290 and 00c25c20 destroy this 12-byte object.
