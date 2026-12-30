// PKCBufferedReader::~PKCBufferedReader() -- EH-framed destructor of libpk's buffered stream reader: its vtable (0x012B8458), every outstanding buffer handed back (ReturnAllBuffers 0x00C4B010; EH state 1), the buffer states (+4) and the buffer memory (+0x1c) freed, then the members: the mailbox (+0x48: its semaphore 0x00C29FB0, state 2, then its critical section 0x00C1C820, state 0) and the request queue (+0x34, 0x00C4BB00)
// Name: the member at +0x48 is PKCMailbox (libpk/PKCMailbox.h); the clean-up code calls its destructor 0x00C4BAB0.
// Leaf: ??1PKCBufferedReader@@QAE@XZ
// Vendor naming V2 (plan phase 1, header-first): PKCSemaphore comes from the shared libpk/PKCSemaphore.h (was a local copy).
// Vendor naming V2 (plan phase 1, header-first): PKCProtectionInstance / PKCCriticalSection come from the shared libpk/PKCProtectionInstance.h (was a local copy).
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C4B270, 137 bytes, thiscall, plain `ret`.
// Identity (sweep1, 2026-10-25; FINDINGS chunk 445 "0xC4B270 CTeleportDataOwner dtor = ~CStreamReader"):
//   - the constructor 0x00C4B300 stores the same vtable 0x012B8458 and builds the same members (the request queue
//     PKCStaticQueue<unsigned long>(count) 0x00C4BE80 at +0x34, the mailbox 0x00C4BC20(&queue, count) at +0x48, zeroes +4,
//     +0x1c and +0x68); its "buffer count" error message names the source file `.\PKCBufferedReader.cpp` (0x012B8200), as
//     the landed seek 0x00C4AA40 does; agent445 called the class CStreamReader, the file string gives libpk's name;
//   - the callers are COggVorbisStream's destructor 0x00C885C0 (the reader member at +4, renamed this pass) and the
//     landed 0x00C3A9D0 (tail jump); ReturnAllBuffers 0x00C4B010 loops ReturnBuffer(0) 0x00C4AC70 while +0x68 is set;
//   - +0x48 is a critical section (InitializeCriticalSection 0x00C1C810 / DeleteCriticalSection 0x00C1C820) with the
//     queue pointer at +0x18 and a PKCSemaphore at +0x1c (CreateSemaphoreA 0x00C29FC0 with `.\PKCSemaphore.cpp`, CloseHandle
//     0x00C29FB0).
//   The landed unattributed CTeleportDataOwner (`_Dest_val<...TeleportData>`) is a propagated label. PKCMailbox and
//   PKCCriticalSection are descriptive (no PDB/RTTI for libpk).
// Shape: the destructor is not virtual (slot 0 of 0x012B8458 is 0x00C4AB90, an EH-framed member taking a byte flag, not a
//   deleting destructor); the mailbox's implicit destructor is inlined.
#define FABLE_RETAIL_PKCBUFFEREDREADER_POLL_PASS23
#define FABLE_RETAIL_PKCBUFFEREDREADER_MEMBERS
#include "libpk/PKCBufferedReader.h"

PKCBufferedReader::~PKCBufferedReader()
{
    ReturnAllBuffers();
    delete m_pBufferStates;
    delete m_pBufferMemory;
}
