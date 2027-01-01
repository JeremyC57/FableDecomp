// PKCMailbox<SFileRequest>::Send(const SFileRequest* item) -- under the lock: a full queue 1; else the semaphore counts on, then the item goes in, 0
// Leaf: ?Send@?$PKCMailbox@USFileRequest@@@@QAEJPBUSFileRequest@@@Z
// Flags: /EHsc /Ob1
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1B130, 155 bytes.
// Name: class as in Receive 0x00C1B030; method and item descriptive. Called by QueueRead and by the destructor of the manager.
// Option S thin row: the function stands in the unit of PKCDefaultFileManager.cpp, in the row 0x00C1AC40 included below; no code of its own.
#include "../src/compiled/00/c1/PKCDefaultFileManager_PKCDefaultFileManager_00c1ac40.cpp"
