// CDynamicObjectHeap<12, 16>::`scalar deleting destructor'(unsigned int) -- the compiler-generated deleting destructor: the inline user destructor (own vtable store, then Release()) and the out-of-line ~CDynamicObjectHeapBase, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_G?$CDynamicObjectHeap@$0M@$0BA@@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B496B0, 43 bytes (+ int3 padding), thiscall, `ret 4`; reached only through vtable
//   0x012A20E4 slot 0.
// Identity (proven): CDynamicObjectHeap<12, 16>; evidence: vtable 0x012A20E4 slot 0, RTTI .?AV?$CDynamicObjectHeap@$0M@$0BA@@@ : CDynamicObjectHeapBase; slot 1 is the Release 0x00B48C70 this destructor calls (the base slot 1 is _purecall); the base destructor 0x00F36C90 stores the CDynamicObjectHeapBase vtable 0x01301CD4; FableWin.pdb names ??_G?$CDynamicObjectHeap@$0M@$0BA@@@UAEPAXI@Z and ?Release@?$CDynamicObjectHeap@$0M@$0BA@@@EAEXXZ.
// Label: the manifest's "`vector_deleting_destructor'" is propagated across family H025 (seven bodies with the same shape: vtable store, one call,
//   the base destructor, the flag test; retail has no identical-code folding, so each address is one class).
// Callees: CDynamicObjectHeap<12, 16>::Release() (slot 1, called directly) 0x00B48C70, CDynamicObjectHeapBase::~CDynamicObjectHeapBase 0x00F36C90, operator delete 0x00BFE9BC.
// Shape: VC7.1 resets the vptr in a user-written destructor, so the store is the class's own vtable; the destructor body is
//   one call (`this` is already in ecx), the base destructor follows. The deleting destructor is emitted with the vtable, in
//   a TU that constructs the class: MakeOne is that construction, nothing more.
// Constructor: its body is the one of the home 0x00B48BE0 (member names of Ego_r.pdb), so that the copy this unit emits is retail's.
class CDynamicObjectHeapBase {                          // RTTI base of every CDynamicObjectHeap<N, M>
public:
    CDynamicObjectHeapBase();
    virtual ~CDynamicObjectHeapBase();                  // 0x00F36C90
    virtual void Release() = 0;                         // slot 1 (_purecall in the base vtable 0x01301CD4)
    long AllocCount;                                    // +0x04
    long TotalAllocatorBlocks;                          // +0x08
    bool RefCountReleaseEnabled;                        // +0x0C
    CDynamicObjectHeapBase* HeapNext;                   // +0x10
};
template <long ObjectSize, long BlockCount> class CDynamicObjectHeap : public CDynamicObjectHeapBase {
public:
    struct CObjectEntry { CObjectEntry* NextEntry; unsigned char Pad[ObjectSize - 4]; };
    struct CObjectAllocatorBlockEntry { CObjectEntry Blocks[BlockCount]; CObjectAllocatorBlockEntry* NextEntry; };
    CObjectEntry* FreeList;                             // +0x14
    CObjectAllocatorBlockEntry StartBlock;              // +0x18
    bool AllowHeapToGrow;                               // +0xDC
    CDynamicObjectHeap(bool allowHeapToGrow);           // PDB ??0?$CDynamicObjectHeap@...@@QAE@_N@Z, 0x00B48BE0
    virtual ~CDynamicObjectHeap() { Release(); }
private:
    virtual void Release();                             // slot 1: 0x00B48C70 (PDB ?Release@?$CDynamicObjectHeap@...@@EAEXXZ)
};
template <long ObjectSize, long BlockCount> CDynamicObjectHeap<ObjectSize, BlockCount>::CDynamicObjectHeap(bool allowHeapToGrow)
{
    AllowHeapToGrow = allowHeapToGrow;
    FreeList = 0;
    StartBlock.NextEntry = 0;
    for (long i = 0; i < BlockCount; ++i) {
        StartBlock.Blocks[i].NextEntry = FreeList;
        FreeList = &StartBlock.Blocks[i];
    }
}
void* MakeOne_00b496b0()
{
    return new CDynamicObjectHeap<12, 16>(false);
}
