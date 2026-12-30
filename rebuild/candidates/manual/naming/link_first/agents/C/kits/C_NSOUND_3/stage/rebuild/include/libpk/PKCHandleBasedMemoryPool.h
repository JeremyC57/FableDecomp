// PKCHandleBasedMemoryPool -- libpk's own build of the engine's handle-based memory pool (vtable 0x012B4098).
// Name (owner 2026-12-03, best-guess, descriptive_names.tsv basis style:libpk-PKC-prefix): libpk has no PDB or RTTI, and the
//   engine name CHandleBasedMemoryPool already belongs to the engine copy (0x00A01D40..0x00A03AF0), so this copy takes libpk's
//   own class prefix: retail's libpk source-path strings name PKC<Name> files (.\PKCAutoFile.cpp, .\PKCFile.cpp,
//   .\PKCSemaphore.cpp, libpk\PKCFrallocStatic.h, ...; ghidra_out/naming_corpus.txt; libpk/PKC*.h here). Supersedes the 2026-10-31 stand-in
//   CHandleBasedMemoryPool_012b4098 (engine name + vtable address). Method names stay the Ego_r.pdb CHandleBasedMemoryPool set.
// Identity: the Ego_r.pdb CHandleBasedMemoryPool name set (Defragment, InternalSetResource, InternalGetResource, MoveArea, ...)
//   matches this copy's function order and arities at 0x00C27E60..0x00C28C20; this copy has no critical section and no
//   shutdown / enable flags, so engine/CHandleBasedMemoryPool.h (the engine layout, sizeof 0x464) does not fit it.
// Layout: the landed Allocate / MoveArea / Free / Defragment model: Buffer +4, PoolSize +0xc, AllocatedSize +0x10, LockCount
//   +0x18, free lists +0x3c, the handle table at +0x43c, a VC7.1 Dinkumware vector<CHeader*> (allocator word +0x43c, _Myfirst
//   +0x440), FirstUnusedHandle +0x44c.
// Containers: libpk was built against the VC7.1 Dinkumware library, not the engine's STLport 4.6, so the handle vector is the
//   Dinkumware subset below: operator[] = `*(begin() + _Pos)` over the one-pointer _Ptrit iterator class, which VC7.1 keeps as
//   a dead `lea` after the slot load (InternalSetResource 0x00C28540, InternalGetResource 0x00C28560). Include this header in
//   a translation unit that uses no other std:: container header.
// CHeader is the pool's 32-byte area header (Ego_r: CHandleBasedMemoryPool::CHeader). The landed rows bind it at global scope
//   (`PAUCHeader@@`), as engine/CHandleBasedMemoryPool.h forward-declares it, so it stays there.
#ifndef FABLE_LIBPK_PKCHANDLEBASEDMEMORYPOOL_H
#define FABLE_LIBPK_PKCHANDLEBASEDMEMORYPOOL_H

// Retail opt-in FABLE_RETAIL_PKC_POOL_ENGINE_TWIN (kit C_NHEAD_3): the class as its engine twin has it in Ego_r.pdb and FableWin.pdb
//   (CHandleBasedMemoryPool): nested class CHeader, the twin's member names and access, Allocate's result as its home 0x00C28C20 has it.
//   Without the switch the text is the one before the kit; the rows that still use it move in a later step.
#ifndef FABLE_RETAIL_PKC_POOL_ENGINE_TWIN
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
#endif

#ifdef FABLE_RETAIL_LIBPK_HANDLEINFO_DINKUMWARE
// Original VC7.1 standard header, supplied by the RTM compiler distribution.
#include <vector>
#else
#ifdef FABLE_RETAIL_HANDLE_POOL_LIFETIME_PASS33
void __cdecl operator delete(void*) throw();
#endif
namespace std {
template<class _Ty> class allocator { };

template<class _Ty> class _Ptrit {              // VC7.1 Dinkumware vector iterator: a class over one pointer
public:
    _Ptrit() { }
    explicit _Ptrit(_Ty* _Ptr) : current(_Ptr) { }
    _Ty& operator*() const { return (*current); }
    _Ptrit& operator+=(int _Off) { current += _Off; return (*this); }
    _Ptrit operator+(int _Off) const { _Ptrit _Tmp = *this; return (_Tmp += _Off); }
    _Ty* current;
};

template<class _Ty, class _Ax = allocator<_Ty> > class vector {
public:
    typedef _Ptrit<_Ty> iterator;
    iterator begin() { return (iterator(_Myfirst)); }
    unsigned int size() const { return (_Myfirst == 0 ? 0 : _Mylast - _Myfirst); }
    _Ty& operator[](unsigned int _Pos) { return (*(begin() + _Pos)); }
    _Ax  _Alval;                                // +0x00 (an empty allocator padded to a word)
    _Ty* _Myfirst;                              // +0x04
    _Ty* _Mylast;                               // +0x08
    _Ty* _Myend;                                // +0x0c
#ifdef FABLE_RETAIL_HANDLE_POOL_LIFETIME_PASS33
    // This compact pool view contains only trivial CHandleInfo entries.
    ~vector() {
        if (_Myfirst)
            ::operator delete(_Myfirst);
        _Myfirst = 0;
        _Mylast = 0;
        _Myend = 0;
    }
#endif
#ifdef FABLE_RETAIL_LIBPK_POOL_CONSTRUCTOR
    // The VC7.1 (Dinkumware) default constructor. _Buy(0) stores the three null pointers and folds away; its call of _Xlen, which can throw, is why
    // the pool's constructor 0x00C28AE0 has an exception frame although nothing in it throws.
    vector() { _Buy(0); }
    unsigned int max_size() const { return (unsigned int)-1 / sizeof(_Ty); }
protected:
    bool _Buy(unsigned int _Capacity)
    {
        _Myfirst = 0, _Mylast = 0, _Myend = 0;
        if (_Capacity == 0)
            return (false);
        else if (max_size() < _Capacity)
            _Xlen();                            // 0x00C28DC0
        else {
            _Myfirst = (_Ty*)::operator new(_Capacity * sizeof(_Ty));
            _Mylast = _Myfirst;
            _Myend = _Myfirst + _Capacity;
        }
        return (true);
    }
    void _Xlen() const;
#endif
};
}

#endif // existing compact declaration branch

#ifdef FABLE_RETAIL_HANDLE_POOL_LIFETIME_PASS33
#include "engine/CString.h"
class PKCFailedAllocationHandler {
public:
    virtual ~PKCFailedAllocationHandler() {}
    virtual int HandleFailedAllocation(long size);     // slot 1; descriptive: the PDB name of this slot in the engine twin (CFailedAllocationHandler of CHandleBasedMemoryPool)
};
#ifdef FABLE_RETAIL_LIBPK_PANEL_FAILURE_HANDLER
// Retail opt-in: the failure handler that CSoundEventSet::AllocateHandle (0x00C22100) puts on the stack around a pool allocation; vftable 0x012B3850.
// Descriptive class name. The destructor is the compiler's own (0x00C22790, called by the deleting destructor 0x00C22E30 in slot 0).
struct CSoundEventManager;
struct CPanelFailedAllocationHandler : public PKCFailedAllocationHandler {
    CPanelFailedAllocationHandler(CSoundEventManager* manager, long key);   // 0x00C22060
    virtual int HandleFailedAllocation(long size);                         // slot 1, 0x00C22080
    CSoundEventManager* m_pManager;                                         // +0x04
    long                m_key;                                              // +0x08
};
#endif
#endif
class PKCHandleBasedMemoryPool {
public:
#if defined(FABLE_RETAIL_PKC_POOL_ENGINE_TWIN) && !defined(FABLE_RETAIL_LIBPK_HANDLEINFO_DINKUMWARE) && !defined(FABLE_RETAIL_HANDLE_POOL_LIFETIME_PASS33)
    class CHeader {                             // 32 bytes in front of every area
    public:
        void* Resource;
        long Handle;
        long Size;
        short Padding;
        unsigned char Status;
        unsigned char Locked;
        CHeader** RefAvailable;
        CHeader* NextAvailable;
        CHeader* PrevContiguous;
        CHeader* NextContiguous;
    };
#endif
#if defined(FABLE_RETAIL_LIBPK_HANDLEINFO_DINKUMWARE) || defined(FABLE_RETAIL_HANDLE_POOL_LIFETIME_PASS33)
    // Retail opt-in (Codex pass22): original both-PDB nested types plus native
    // pool allocation/free and C298D0's four-byte non-scalar element operations.
    // Existing owner-approved libpk identity retained; default branch untouched.
    class CHeader {
    public:
        CHeader();
        unsigned char* GetDataPointer();
        bool IsAllocated() const;
        long GetPaddedSize() const;
        void* Resource;
        long Handle;
        long Size;
        short Padding;
        unsigned char Status;
        unsigned char Locked;
        CHeader** RefAvailable;
        CHeader* NextAvailable;
        CHeader* PrevContiguous;
        CHeader* NextContiguous;
    };
    class CHandleInfo {
    public:
        CHandleInfo();
        union { CHeader* Header; long NextUnusedHandle; };
    };
#endif
#ifdef FABLE_RETAIL_CSOUNDEVENTMANAGER_STREAMED_PASS23
    // Existing nativeC283C0/C283E0 member signatures, no surrogate implementation.
    void Lock(long);
    void Unlock(long);
#endif
    virtual void MoveResource(void* resource, long handle, void* from, void* to, unsigned long size);   // slot 0
    virtual int  CanMoveResource(void* resource, long handle);                                        // slot 1
    virtual void ValidateResource(void* resource);                                                    // slot 2
#ifdef FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL_FREE_P50
    // P50STREAM opt-in (row 0x00C265B0): the release of one allocation, 0x00C28690 (its landed self spelling; the libpk build of
    // Ego_r.pdb ?Free@CHandleBasedMemoryPool@@QAEXJ@Z). Declaration only.
    void Free(long handle);                                                                           // 0x00C28690
#endif
#ifdef FABLE_RETAIL_LIBPK_STREAM_BUFFER_PASS22
    void* GetPointerFromHandle(long handle); // Existing binding and native00C28380.
#endif
#ifdef FABLE_RETAIL_LIBPK_POOL_ALLOCATEDSIZE
    long GetAllocatedSize() const { return AllocatedSize; }          // opt-in (row 0x00C12300), inline; FableWin.pdb and Ego_d.pdb: ?GetAllocatedSize@CHandleBasedMemoryPool@@QBEJXZ of the engine twin
#endif
    void*                 Buffer;               // +0x04
    void*                 UnalignedBuffer;      // +0x08
    long                  PoolSize;             // +0x0c
    long                  AllocatedSize;        // +0x10
    long                  NumAllocations;       // +0x14
    long                  LockCount;            // +0x18
    long                  LargestFreeArea;      // +0x1c
#ifdef FABLE_RETAIL_LIBPK_POOL_AREAS
#ifdef FABLE_RETAIL_PKC_POOL_ENGINE_TWIN
    // Names of the engine twin's words; the constructor 0x00C28AE0 stores 0x80000, 0x100000, 1 and 0x10 from +0x20 on.
    long                  MaxFreeSizeBeforeDefrag;      // +0x20 (signed here: Allocate 0x00C28C20 compares with jge)
    long                  MaxFreeSizeBeforeFailure;     // +0x24
    long                  EnableFullDefragIfPartialFails; // +0x28 (Allocate 0x00C28C20 tests it before the full Defragment)
    long                  MaxBlocksToTryOnPartialDefrag; // +0x2c (PartialDefragment 0x00C28870 stops at this count)
    long                  MemoryFlags;                  // +0x30 (0x00C28240 stores its second argument; no landed function reads it)
#else
    // Names of the engine twin's words (Ego_r.pdb CHandleBasedMemoryPool); the constructor 0x00C28AE0 stores 0x80000, 0x100000, 1 and 0x10.
    unsigned long         MaxFreeSizeBeforeDefrag;      // +0x20
    unsigned long         MaxFreeSizeBeforeFailure;     // +0x24
    long                  m_28;                         // +0x28
    long                  m_2c;                         // +0x2c
    long                  MaxBlocksToTryOnPartialDefrag; // +0x30 (0x00C28240 stores its second argument)
#endif
#else
    unsigned char         _pad20[0x34 - 0x20];
#endif
#ifdef FABLE_RETAIL_HANDLE_POOL_LIFETIME_PASS33
    PKCFailedAllocationHandler DefaultFailureHandler;
    PKCFailedAllocationHandler* FailureHandler;
#ifndef FABLE_RETAIL_LIBPK_POOL_AREAS
    void ReleaseBuffer();
#endif
#ifdef FABLE_RETAIL_LIBPK_PANEL_FAILURE_HANDLER
#ifdef FABLE_RETAIL_PKC_POOL_ENGINE_TWIN
    int Allocate(long* handle, long size);                                  // 0x00C28C20
#else
    long Allocate(long* handle, long size);                                 // 0x00C28C20
#endif
    void SetFailureHandler(PKCFailedAllocationHandler* handler)             // inline; both PDBs: ?SetFailureHandler@CHandleBasedMemoryPool@@ of the engine twin
    {
        if (handler)
            FailureHandler = handler;
        else
            FailureHandler = &DefaultFailureHandler;
    }
#endif
#else
    void*                 m_defaultHandler;     // +0x34 embedded default handler (one vptr)
    void*                 FailureHandler;       // +0x38
#endif
    CHeader*              FreeLists[256];       // +0x3c
#if defined(FABLE_RETAIL_LIBPK_HANDLEINFO_DINKUMWARE) || defined(FABLE_RETAIL_HANDLE_POOL_LIFETIME_PASS33)
    std::vector<CHandleInfo> Handles;
#else
    std::vector<CHeader*> Handles;              // +0x43c
#endif
    long                  FirstUnusedHandle;    // +0x44c
#ifdef FABLE_RETAIL_LIBPK_EVENT_LISTS_PASS33
    // The constructor sets the word at +0x450 to _afxPchNil.
    // Cleanup calls the CString destructor on this same word.
#ifdef FABLE_RETAIL_HANDLE_POOL_LIFETIME_PASS33
    CString Name;
#else
    char* Name;
#endif
    PKCHandleBasedMemoryPool();
    ~PKCHandleBasedMemoryPool();
#endif
#ifdef FABLE_RETAIL_LIBPK_POOL_AREAS
#ifdef FABLE_RETAIL_PKC_POOL_ENGINE_TWIN
    // Retail opt-in: the pool's own functions, names and access of the engine twin CHandleBasedMemoryPool (Ego_r.pdb, FableWin.pdb). Declarations only.
    void     ReleaseBuffer();                                                       // 0x00C27E60 (no PDB name)
    void     Defragment();                                                          // 0x00C28400
private:
    CHeader* CreateArea(void* address, unsigned long size, CHeader* prev, CHeader* next);   // 0x00C27EA0
    void     InsertFreeArea(CHeader* area);                                         // 0x00C27EF0
    void     RemoveFreeArea(CHeader* area);                                         // 0x00C27F50
    CHeader* CombineAreas(CHeader* first, CHeader* second);                         // 0x00C27F80 (the libpk build returns the merged area)
    CHeader* FindFreeArea(long size);                                               // 0x00C27FD0
    void     ClearFreeLists() throw();                                              // 0x00C28200
    CHeader* CombineAdjacentAreas(CHeader* area);                                   // 0x00C282E0 (the libpk build returns the merged area)
    void     ResizeArea(CHeader* area, long newSize);                               // 0x00C28290
    CHeader* FindLargestFreeArea();                                                 // 0x00C28050
    void     UpdateLargestFreeArea();                                               // 0x00C28080
    int      TestIfAreaIsGrowable(CHeader* area, long required);                    // 0x00C28120 (the libpk build returns int, as the next)
    int      GrowFreeArea(CHeader*& area);                                          // 0x00C286F0
    void     MoveArea(CHeader* from, CHeader* to);                                  // 0x00C28580
    int      InternalAllocate(long* handle, long size);                             // 0x00C28B80
    long     InternalAllocateHandle();                                              // 0x00C28A80
    void     InternalFreeHandle(long handle);                                       // 0x00C28610
public:
    int      PartialDefragment(long size);                                          // 0x00C28870
#else
    // Retail opt-in: the pool's own functions, with the names Ego_r.pdb gives them in the engine twin CHandleBasedMemoryPool. Declarations only.
    void       ReleaseBuffer();                                                     // 0x00C27E60 (no PDB name)
    ::CHeader* CreateArea(void* address, unsigned long size, ::CHeader* prev, ::CHeader* next);   // 0x00C27EA0
    void       InsertFreeArea_00c27ef0(::CHeader* area);                            // 0x00C27EF0 (the landed spelling; the engine twin's name is InsertFreeArea)
    void       RemoveFreeArea(::CHeader* area);                                     // 0x00C27F50
    ::CHeader* CombineAreas(::CHeader* first, ::CHeader* second);                   // 0x00C27F80 (the libpk build returns the merged area)
    ::CHeader* FindFreeArea(long size);                                             // 0x00C27FD0
    void       ClearFreeLists() throw();                                            // 0x00C28200
    ::CHeader* CombineAdjacentAreas(::CHeader* area);                               // 0x00C282E0 (the libpk build returns the merged area)
    void       ResizeArea(::CHeader* area, long newSize);                           // 0x00C28290
    void       Defragment();                                                        // 0x00C28400
#endif
#endif
#if defined(FABLE_RETAIL_LIBPK_POOL_AREAS) || defined(FABLE_RETAIL_LIBPK_EVENT_LISTS_PASS33)
    void Initialise(unsigned long size, long maxBlocksToTry);                       // 0x00C28240
#endif
protected:
    void  InternalSetResource(long handle, void* resource);   // 0x00C28540
    void* InternalGetResource(long handle);                   // 0x00C28560
};

#ifdef FABLE_RETAIL_STREAMED_POOL_CALLEES_PASS23
// NativeC283C0/C283E0: idempotent byte locks and pool LockCount, not a recursive lock count.
inline void PKCHandleBasedMemoryPool::Lock(long handle){CHeader*header=Handles[handle];if(!header->Locked){header->Locked=1;++LockCount;}}
inline void PKCHandleBasedMemoryPool::Unlock(long handle){CHeader*header=Handles[handle];if(header->Locked){header->Locked=0;--LockCount;}}
#endif
#endif
