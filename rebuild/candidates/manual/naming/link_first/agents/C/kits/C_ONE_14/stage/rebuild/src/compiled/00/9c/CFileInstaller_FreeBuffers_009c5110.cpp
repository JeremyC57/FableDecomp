// CFileInstaller::ClearBuffers() -- under the installer's critical section: release the buffer-chunk array, then GlobalFree and clear the read and write buffers
// Leaf: ?ClearBuffers@CFileInstaller@@QAEXXZ
// NF539 (2026-11-30; item 5): the registered descriptive self ?FreeBuffers@CFileInstaller@@QAEXXZ respelled to Ego_r.pdb / FableWin.pdb
//   ?ClearBuffers@CFileInstaller@@QAEXXZ, which engine/CFileInstaller.h declares (public, no FreeBuffers). Second source: Ego_r
//   lib_file_installer.obj #34 (85 B = retail 85 B) between ProcessAlways #33 and InitBuffers #35, the retail neighbours 0x009C4F20 /
//   0x009C5310; InitBuffers (the caller 0x009C5310, respelled with it) clears the old buffers first.
// NF542 (2026-11-30; item 3, NF539-1 tie-break, call target): the agree_pdb InitBuffers 0x009C5310 calls this address; FableWin.exe's
//   ?InitBuffers@CFileInstaller@@IAEXKK@Z (0x030475E0) calls ?ClearBuffers@CFileInstaller@@QAEXXZ through its ILT thunk 0x0182A681, and
//   no CFileInstaller QAEXXZ member else; ResetTotalNumberOfBytesWritten (Ego_r 0x00B11850, 23 B) only zeroes the +0x8C count and
//   subtracts it from +0x90, a different body (Ego_r ClearBuffers 0x00B13ED0: the lock, DeallocateMemory, two GlobalFree, 85 B).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009C5110, length 85 bytes (+ int3 padding).
// Callees: CCriticalSectionLock::CCriticalSectionLock(RTL_CRITICAL_SECTION*, bool) @ 0x00A62920 and its destructor
// @ 0x00A629A0, CArray<CFileInstaller::CBufferChunk>::DeallocateMemory @ 0x009C76D0 (labelled for the CSymbolMap pair
// array, propagated), GlobalFree through the import slot 0x0143FDF8 (twice, the slot loaded once into edi).
// Evidence: called first by CFileInstaller::InitBuffers @ 0x009C5310 and by the CFileInstaller destructor body
// @ 0x009C5170 (vtable 0x0129B43C = CFileInstaller); the catalog label "~CPatchTesselationEdgeStrip" is propagated and
// the name is Ego_r.pdb / FableWin.pdb's CFileInstaller::ClearBuffers (NF539, ruling NF539-1).
// Layout: Ego_r.pdb CFileInstaller with the retail 12-byte CArray: CriticalSection +0x04, BufferChunks +0x1c,
// PReadBuffer +0x28, PWriteBuffer +0x2c. No engine header.
// Shape: an 8-byte stack lock (no EH frame: the module is built without exceptions), `push 0 ; push &cs`; the
// dllimport GlobalFree used twice is loaded into edi once (between the first test and its branch); each buffer is
// cleared inside its own `if`; the lock destructor runs last; `ret`.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCOMPRESSORZLIB
#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CARRAY_ORIGINAL_COMPLETE_DECLARATIONS_PASS22
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_CCRITICALSECTIONLOCK
#include "engine/Win32Types.h"
#include "engine/CCriticalSectionLock.h"
#include "engine/CFileInstaller.h"

extern "C" __declspec(dllimport) void* __stdcall GlobalFree(void* hMem);   // import slot 0x0143FDF8

void CFileInstaller::ClearBuffers()
{
    CCriticalSectionLock lock(CriticalSection, false);
    BufferChunks.DeallocateMemory();
    if (PReadBuffer) {
        GlobalFree(PReadBuffer);
        PReadBuffer = 0;
    }
    if (PWriteBuffer) {
        GlobalFree(PWriteBuffer);
        PWriteBuffer = 0;
    }
}