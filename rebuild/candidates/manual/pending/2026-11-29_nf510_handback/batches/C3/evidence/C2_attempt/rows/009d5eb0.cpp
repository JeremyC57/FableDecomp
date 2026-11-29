// CLoadingMemoryFailureHandler::CLoadingMemoryFailureHandler() -- this class's vtable (0x0129B8C4), then the Banks array cleared (its three dwords) and the critical section at +0x10 initialised (InitializeCriticalSection @ IAT 0x0143FEE4)
// Leaf: ??0CLoadingMemoryFailureHandler@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009D5EB0, length 48 bytes.
// Shape: the vtable stored before the zero stores (the member CArray's inline constructor), one zero register, `ret`.
// Model (NF510, F509-4 / R509-3): the D8S class model of the destructor row 0x009D5EE0 (CFailedAllocationHandler base with its inline
//   virtual destructor and pure slot 1, Banks +4, CriticalSection +0x10, virtual ~X slot 0, HandleFailedAllocation slot 1 0x009D5F10),
//   so the ??_7CLoadingMemoryFailureHandler@@6B@ this TU emits is the retail 2-slot table (0x0129B8C4), not the old 1-slot stand-in
//   (`virtual void v00()` + a state struct). Layout: Ego_r.pdb CLoadingMemoryFailureHandler (Banks CArray<CBankFileAsync*>, CriticalSection).
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void* section);   // IAT 0x0143FEE4
extern "C" void __cdecl free(void* block);                                  // 0x00BFEA14

struct SCriticalSection { unsigned char _body[0x18]; };                      // RTL_CRITICAL_SECTION

class CBankFileAsync;

template <class T> struct CRetailArray {                                     // retail CArray: {first, last, end}
    T* first;
    T* last;
    T* end_of_storage;
    CRetailArray() : first(0), last(0), end_of_storage(0) { }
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
    CLoadingMemoryFailureHandler();
    virtual ~CLoadingMemoryFailureHandler();                                    // slot 0 (??_GCLoadingMemoryFailureHandler 0x009D8140; ~X 0x009D5EE0)
    virtual bool HandleFailedAllocation(unsigned long);                         // slot 1 0x009D5F10 ?HandleFailedAllocation@CLoadingMemoryFailureHandler@@UAE_NK@Z (both PDB sets)
};

CLoadingMemoryFailureHandler::CLoadingMemoryFailureHandler()
{
    InitializeCriticalSection(&CriticalSection);
}
