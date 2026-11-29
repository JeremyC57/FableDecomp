// CLoadingMemoryFailureHandler::~CLoadingMemoryFailureHandler() -- deletes the critical section, frees the Banks array storage, then the inlined empty CFailedAllocationHandler destructor
// Leaf: ??1CLoadingMemoryFailureHandler@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D5EE0, length 43 bytes.
// Callees: DeleteCriticalSection (import [0x0143FDE4]), free @ 0x00BFEA14.
// Identity: vtables 0x0129B8C4 = CLoadingMemoryFailureHandler (stored first) and 0x0129B874 =
// CFailedAllocationHandler (stored last, the inlined base destructor) per rtti-vtables.tsv; the manifest's
// "CTCCarryable::OnKill" label is propagated and rejected.
// Layout: Ego_r.pdb CLoadingMemoryFailureHandler: Banks (CArray<CBankFileAsync*>) +4, CriticalSection +0x14;
// the retail CArray is 12 bytes, so the critical section sits at +0x10.
// TU (Option S owner, NF509; R508-4 sub-shape D-e): this file is the retail lib_bank_file_async.obj slice of the destructor and its
//   constructor 0x009D5EB0 (NF510: a second thin row; Ego_r puts ??0 / ??1 / HandleFailedAllocation / ??_G in that one object, so the
//   ctor TU's own table and ??_G are this TU's) and the
//   compiler-emitted ??_GCLoadingMemoryFailureHandler@@UAEPAXI@Z (0x009D8140, the thin row that includes this file; both PDB object
//   lists put ~X and ??_GX in one object). Slot 1 (R508-3): the retail table's HandleFailedAllocation 0x009D5F10 (landed row).
// Shape: the body deletes the section; the member CArray's inline destructor frees its block (pointer
// elements need no destroy loop); the base destructor is inline and empty, leaving only its vtable store.
extern "C" void __cdecl free(void* block);                                  // 0x00BFEA14

struct SCriticalSection { unsigned char _body[0x18]; };                      // RTL_CRITICAL_SECTION
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(SCriticalSection* section);   // [0x0143FDE4]
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(SCriticalSection* section);   // [0x0143FEE4]

class CBankFileAsync;

template <class T> struct CRetailArray {                                     // retail CArray: {first, last, end}
    T* first;
    T* last;
    T* end_of_storage;
    CRetailArray() : first(0), last(0), end_of_storage(0) { }                 // inline (the ctor's three zero stores)
    ~CRetailArray()
    {
        if (first != 0)
            free(first);
    }
};

class CFailedAllocationHandler { public:                                            // vtable 0x0129B874
    virtual ~CFailedAllocationHandler() { }                                     // slot 0 (??_GCFailedAllocationHandler 0x009D5140; FableWin ??1CFailedAllocationHandler@@UAE@XZ)
    virtual bool HandleFailedAllocation(unsigned long) = 0;                     // slot 1 (_purecall 0x00BFEA08; engine/CFailedAllocationHandler.h)
};

class CLoadingMemoryFailureHandler : public CFailedAllocationHandler { public:             // vtable 0x0129B8C4
    CRetailArray<CBankFileAsync*> Banks;                                    // +0x04
    SCriticalSection              CriticalSection;                          // +0x10
    CLoadingMemoryFailureHandler();                                             // 0x009D5EB0 (thin row, NF510)
    virtual ~CLoadingMemoryFailureHandler();                                    // slot 0 (??_GCLoadingMemoryFailureHandler 0x009D8140, RTTI 0x0129B8C4)
    virtual bool HandleFailedAllocation(unsigned long);                         // slot 1 0x009D5F10 ?HandleFailedAllocation@CLoadingMemoryFailureHandler@@UAE_NK@Z (both PDB sets)
};

CLoadingMemoryFailureHandler::CLoadingMemoryFailureHandler()
{
    InitializeCriticalSection(&CriticalSection);
}

CLoadingMemoryFailureHandler::~CLoadingMemoryFailureHandler()
{
    DeleteCriticalSection(&CriticalSection);
}