// PKCHandleBasedMemoryPool::PartialDefragment(long size) -- make room for `size` bytes without a full defragment: first grow the largest free area by moving its movable neighbours away; then walk the free lists from the largest area's bucket down, trying (at most MaxBlocksToTryOnPartialDefrag) small free areas not tried before: grow each until it fits, remembering the ones that would not grow; 1 when a free area of `size` exists
// Leaf: ?PartialDefragment@PKCHandleBasedMemoryPool@@QAEHJ@Z
// Link-first (strong-copy rows, 2026-12-22): TestIfAreaIsGrowable 0x00C28120 is declared only; the row's strong second body is gone.
// Flags: /EHsc /Gr /MD
// Toolset: rtm-vs2003 (the genuine VS .NET 2003 Vc7/include set, SHA-1 tools/decomp_pipeline/libsig/vs2003_include.sha1), as the landed
//   libpk rows 0x00C28DC0 and 0x00C28E50.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C28870, 522 bytes, thiscall `ret 4`, EH-framed (state 0: the vector of tried areas).
//   Callers: Allocate 0x00C28C20 (twice; it binds this spelling). The libpk build of the engine's
//   CHandleBasedMemoryPool::PartialDefragment (Ego_r.pdb `?PartialDefragment@CHandleBasedMemoryPool@@QAE_NJ@Z`, engine copy
//   0x00A02DF0) on this library's pool (vtable 0x012B4098, owner decision 2026-10-31); this build returns int and has no
//   critical section.
// Callees: FindLargestFreeArea @ 0x00C28050 (same-TU body: VC7.1 then knows it keeps ecx, so TestIfAreaIsGrowable and the
//   first GrowFreeArea run on the ecx it left), TestIfAreaIsGrowable(CHeader*, long) @ 0x00C28120, GrowFreeArea(CHeader*&)
//   @ 0x00C286F0 (landed under the catalog's "PartialDefragment" file name), UpdateLargestFreeArea @ 0x00C28080,
//   std::vector<CHeader*>::push_back @ 0x00C29B30 (genuine <vector>), operator delete 0x00BFE9BC (the vector's _Tidy).
// Layout: this library's pool (landed Allocate 0x00C28C20 / MoveArea 0x00C28580): MaxBlocksToTryOnPartialDefrag at +0x2c,
//   free lists at +0x3c; modelled locally.
// Shape: one `result` for both halves (1 when the largest free area already fits, else the free-list walk's verdict), returned
//   once at the end: VC7.1 duplicates the early return as its own epilogue (`mov eax,1`) and keeps `result` in esi outside the
//   inner loop (reloaded at the bucket step, `test esi,esi` at the top), which leaves edi to the phase-one zero and then to the
//   vector's _Myfirst (`_Myfirst = 0` coalesces them; the remaining zero stores take a scratch `xor ecx,ecx`). The tried-area
//   vector is Dinkumware's 16-byte {_Alval, _Myfirst, _Mylast, _Myend} at esp+0x24, built with `_Buy(0)`; size() is
//   `_Myfirst == 0 ? 0 : _Mylast - _Myfirst` compared signed; `area == tried[i]` (area first) orders the compare; the area
//   being grown lives in the dead `size` argument slot (size stays in ebp) because GrowFreeArea takes it by reference and the
//   same-TU bodies show VC7.1 that nothing else writes it; the clamp `cap < 0xff ? cap : 0xff` puts the 0xff arm out of line;
//   `blocksTried` is declared before the vector (its zero store comes first).
// One unit: Ego_r.pdb lists this function's engine twin with InsertFreeArea, UpdateLargestFreeArea and GrowFreeArea in one object
//   (lib_handle_based_memory_pool.obj, functions 4, 9, 37, 38), and Fable.exe has the libpk versions in the same order (0x00C27EF0, 0x00C28080,
//   0x00C286F0, 0x00C28870). The rows of the three others include this file; their only bodies are here.
#include <vector>

struct CHeader {                                // PKCHandleBasedMemoryPool::CHeader, 32 bytes in front of every area
    void*          Resource;                    // +0x00
    long           Handle;                      // +0x04
    long           Size;                        // +0x08
    short          Padding;                     // +0x0c
    unsigned char  Status;                      // +0x0e ('N' free, 'T' taken)
    unsigned char  Locked;                      // +0x0f
    CHeader**      RefAvailable;                // +0x10
    CHeader*       NextAvailable;               // +0x14
    CHeader*       PrevContiguous;              // +0x18
    CHeader*       NextContiguous;              // +0x1c
};

class PKCHandleBasedMemoryPool { public:                 // this library's pool variant (see Layout)
    virtual void MoveResource(void* resource, long handle, void* from, void* to, unsigned long size);   // slot 0
    virtual int  CanMoveResource(void* resource, long handle);                                        // slot 1
    virtual void ValidateResource(void* resource);                                                    // slot 2
    void*                 Buffer;               // +0x04
    void*                 UnalignedBuffer;      // +0x08
    long                  PoolSize;             // +0x0c
    long                  AllocatedSize;        // +0x10
    long                  NumAllocations;       // +0x14
    long                  LockCount;            // +0x18
    long                  LargestFreeArea;      // +0x1c
    long                  MaxFreeSizeBeforeDefrag;        // +0x20
    long                  MaxFreeSizeBeforeFailure;       // +0x24
    long                  EnableFullDefragIfPartialFails; // +0x28
    long                  MaxBlocksToTryOnPartialDefrag;  // +0x2c
    long                  m_30;                 // +0x30
    void*                 m_defaultHandler;     // +0x34 embedded default handler (one vptr)
    void*                 FailureHandler;       // +0x38
    CHeader*              FreeLists[256];       // +0x3c
    std::vector<CHeader*> Handles;              // +0x43c
    long                  FirstUnusedHandle;    // +0x44c

    CHeader* FindLargestFreeArea();                          // 0x00C28050 (same-TU body below)
    int  TestIfAreaIsGrowable(CHeader* area, long required);   // 0x00C28120 (same-TU body below)
    int  GrowFreeArea(CHeader*& area);                      // 0x00C286F0 (same-TU body below)
    void UpdateLargestFreeArea();                           // 0x00C28080 (same-TU body below)
    void RemoveFreeArea(CHeader* area);                     // 0x00C27F50
    CHeader* FindFreeArea(long size);                       // 0x00C27FD0
    void InsertFreeArea_00c27ef0(CHeader* area);            // 0x00C27EF0 (the landed spelling)
    void MoveArea(CHeader* from, CHeader* to);              // 0x00C28580
    CHeader* CombineAdjacentAreas(CHeader* area);           // 0x00C282E0
    int  PartialDefragment(long size);
};

// Same-TU bodies of the landed callees (CHandleBasedMemoryPool.cpp is one translation unit): VC7.1 then knows that
// FindLargestFreeArea leaves ecx alone, that only GrowFreeArea writes the area it is handed by reference (the register copy
// of `area` survives TestIfAreaIsGrowable and is reloaded after GrowFreeArea), and that none of them keeps the address;
// context only, never inlined.
#pragma auto_inline(off)
CHeader* PKCHandleBasedMemoryPool::FindLargestFreeArea()                      // 0x00C28050
{
    long size = LargestFreeArea;
    unsigned long bucket = (unsigned long)size >> 9;
    if (bucket >= 0xff)
        bucket = 0xff;
    for (CHeader* area = FreeLists[bucket]; area; area = area->NextAvailable) {
        if (area->Size == size)
            return area;
    }
    return 0;
}

void PKCHandleBasedMemoryPool::UpdateLargestFreeArea()                        // 0x00C28080
{
    unsigned long cap = (unsigned long)LargestFreeArea >> 9;
    if (cap >= 0xff)
        cap = 0xff;
    for (long bucket = (long)cap; bucket >= 0; --bucket) {
        if (FreeLists[bucket]) {
            long largest = 0;
            for (CHeader* area = FreeLists[bucket]; area; area = area->NextAvailable) {
                if (largest < area->Size)
                    largest = area->Size;
            }
            LargestFreeArea = largest;
            return;
        }
    }
    LargestFreeArea = 0;
}



void PKCHandleBasedMemoryPool::InsertFreeArea_00c27ef0(CHeader* area)         // 0x00C27EF0
{
    area->Size += area->Padding;
    int size = area->Size;
    unsigned int bucket = (unsigned int)size >> 9;
    area->Padding = 0;
    if (bucket >= 255)
        bucket = 255;
    CHeader** head = &FreeLists[bucket];
    area->RefAvailable = head;
    CHeader* old = *head;
    area->NextAvailable = old;
    if (old)
        old->RefAvailable = &area->NextAvailable;
    *head = area;
    if (LargestFreeArea < area->Size)
        LargestFreeArea = area->Size;
}

int PKCHandleBasedMemoryPool::GrowFreeArea(CHeader*& area)                    // 0x00C286F0
{
    CHeader* p = area->NextContiguous;
    if (p && !p->Locked && CanMoveResource(p->Resource, p->Handle)) {
        RemoveFreeArea(area);
        CHeader* freeArea = FindFreeArea(p->Size);
        area->Status = 'N';
        InsertFreeArea_00c27ef0(area);
        if (freeArea) {
            MoveArea(p, freeArea);
            CombineAdjacentAreas(p);
            return 1;
        }
    }
    p = area->PrevContiguous;
    if (p && !p->Locked && CanMoveResource(p->Resource, p->Handle)) {
        RemoveFreeArea(area);
        CHeader* freeArea = FindFreeArea(p->Size);
        area->Status = 'N';
        InsertFreeArea_00c27ef0(area);
        if (freeArea) {
            MoveArea(p, freeArea);
            area = CombineAdjacentAreas(p);
            return 1;
        }
    }
    return 0;
}
#pragma auto_inline(on)

int PKCHandleBasedMemoryPool::PartialDefragment(long size)
{
    int result = 0;
    CHeader* area = FindLargestFreeArea();
    if (area && TestIfAreaIsGrowable(area, size) && LargestFreeArea < size) {
        do {
            area = FindLargestFreeArea();
            if (!area)
                break;
            if (!GrowFreeArea(area))
                break;
        } while (LargestFreeArea < size);
    }
    if (LargestFreeArea >= size) {
        result = 1;
    } else {

        long blocksTried = 0;
        std::vector<CHeader*> tried;
        unsigned long cap = (unsigned long)LargestFreeArea >> 9;
        for (long bucket = cap < 0xff ? (long)cap : 0xff; bucket >= 0; --bucket) {
            CHeader** list = &FreeLists[bucket];
            if (result)
                break;
            if (blocksTried >= MaxBlocksToTryOnPartialDefrag)
                break;
            area = *list;
            while (area) {
                if (area->Size >= size)
                    break;
                if (blocksTried >= MaxBlocksToTryOnPartialDefrag)
                    break;
                int found = 0;
                for (long i = 0; i < (long)tried.size(); ++i) {
                    if (area == tried[i]) {
                        found = 1;
                        break;
                    }
                }
                CHeader* original = area;
                if (!found) {
                    ++blocksTried;
                    if (TestIfAreaIsGrowable(area, size)) {
                        if (GrowFreeArea(area)) {
                            while (area->Size < size) {
                                if (!GrowFreeArea(area)) {
                                    tried.push_back(original);
                                    break;
                                }
                            }
                            if (area->Size >= size) {
                                result = 1;
                                break;
                            }
                            area = *list;
                            continue;
                        }
                    }
                }
                area = area->NextAvailable;
            }
        }
    UpdateLargestFreeArea();
    }
    return result;
}