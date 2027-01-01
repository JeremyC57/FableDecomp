// PKCDefaultFileManager::QueueRead(unsigned long key, unsigned long offset, void* size, void* buffer, void* context, void* callback) -- under the lock: unknown file false; else the request (handle, key, offset, size, buffer, context, callback) goes into the queue and the file counts one more; a full queue takes the count back
// Leaf: ?QueueRead@PKCDefaultFileManager@@QAE_NKKPAX000@Z
// Flags: /EHsc /Ob1
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C1A110, 283 bytes.
// Name: method name descriptive (libpk has no PDB and no RTTI); the class by its members. Called by CDefaultAudioFile::Read 0x00C32F60, whose untyped arguments it takes.
// Option S thin row: the function stands in the unit of PKCDefaultFileManager.cpp, in the row 0x00C1AC40 included below; no code of its own.
#include "../src/compiled/00/c1/PKCDefaultFileManager_PKCDefaultFileManager_00c1ac40.cpp"
