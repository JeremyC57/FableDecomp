// PKCMailbox<SFileRequest>::Receive() -- waits for the semaphore, then takes an item under the lock; an empty queue at that point traces line 63 and breaks
// Leaf: ?Receive@?$PKCMailbox@USFileRequest@@@@QAE?AUSFileRequest@@XZ
// Flags: /EHsc /Ob1
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1B030, 241 bytes.
// Name: class from its own trace "libpk\PKCMailbox.h"; method and item descriptive. Called by AsyncReadThread 0x00C1A9C0.
// Option S thin row: the function stands in the unit of PKCDefaultFileManager.cpp, in the row 0x00C1AC40 included below; no code of its own.
#include "../src/compiled/00/c1/PKCDefaultFileManager_PKCDefaultFileManager_00c1ac40.cpp"
