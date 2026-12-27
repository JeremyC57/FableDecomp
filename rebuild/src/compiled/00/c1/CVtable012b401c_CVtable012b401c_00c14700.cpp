// CStreamLoadQueue::~CStreamLoadQueue() -- implicit destructor of the sound-event manager's +0x7B8 worker part: destroys its +0xC worker queue
// Leaf: ??1CStreamLoadQueue@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C14700, 8 bytes: `add ecx,0Ch ; jmp 0x00C14630` (thiscall tail call, no vptr store).
// Identity: the class is the landed CStreamLoadQueue (vtable 0x012B401C, one slot PostRequest 0x00C26A60; constructor 0x00C26A30
//   ??0CStreamLoadQueue@@QAE@PAUCSoundEventManager@@@Z, bound by the landed CSoundEventManager::CSoundEventManager 0x00C11D00, which stores it at
//   +0x7B8). CSoundEventManager::~CSoundEventManager 0x00C13470 deletes that +0x7B8 part with this destructor inlined (`lea ecx,[edi+0Ch] ;
//   call 0x00C14630`); the worker's destructor is CRequestWorker::~CRequestWorker. Its only other caller is
//   the deleting destructor 0x00C14720, to which nothing refers.
// Shape: a compiler-generated destructor. A written `~C() { }` stores the class table first; Fable.exe does not.
// Naming (kit C_PKTABLES_4, 2026-12-25): the self was ??1CVtable_012b401c@@QAE@XZ. The class is that of libpk/CStreamQueues.h; the queue destructor is ~CRequestWorker.
// Thin row: the function stands in the file of ~CSoundEventManager 0x00C13470, which deletes the queue; the compiler writes it there.
// Flags: /O2 /Oy /W3 /EHsc
#include "../src/compiled/00/c1/CSoundEventManager_CSoundEventManager_00c13470.cpp"
