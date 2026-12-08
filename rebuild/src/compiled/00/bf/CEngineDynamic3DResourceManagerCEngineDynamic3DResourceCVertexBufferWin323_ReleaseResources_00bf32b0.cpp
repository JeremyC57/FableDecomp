// CEngineDynamic3DResourceManager<CEngineDynamic3DResource<CVertexBufferWin32,3>>::ReleaseResources() -- walk every leaf of the resource mapping tree; for each list header delete its pooled vertex buffers (taking their size off the free-pool and allocated totals), free the header and clear the leaf's entry
// Inline-budget: flag /d2inlS48 -- retail expands FirstKey and, inside it, NextKey (the merged `xor eax,eax` null exit and `test eax,eax ; mov ebp,eax ; je` before the esi/edi pushes, 0x00BF32B3..0x00BF32F1) plus the loop's NextKey (0x00BF3340); at the default cap VC7.1 expands FirstKey but calls the nested NextKey (DIFFER 151v196). Measured: S40/S45/S46/S47 DIFFER 151v196, S48/S50/S60/S100/S200 and T200 RELOCATION_MATCH; FABLE_FORCEINLINE on both header inlines also matches (not used: flag first).
// Leaf: ?ReleaseResources@?$CEngineDynamic3DResourceManager@V?$CEngineDynamic3DResource@VCVertexBufferWin32@@$02@@@@QAEXXZ
// Flags: /d2inlS48
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BF32B0, 196 bytes (+12 int3), __fastcall, `ret`.
// Identity: FableWin.pdb ?ReleaseResources@?$CEngineDynamic3DResourceManager@V?$CEngineDynamic3DResource@VCVertexBufferWin32@@$02@@@@QAEXXZ
//   (0x02EEFE90; one PDB name set: Ego_r inlines it); the instantiation is the vertex-buffer pool's (landed ctor 0x00BCA0D0). Its one
//   caller is CEngineVertexBufferPool::BuildNewBuffer 0x00BF3380 (landed, call at 0x00BF340C).
// Statement order: FableWin's /Od body (0x02EEFE90): `for (key = FirstKey(); key; key = NextKey(key))`, GetEntry, `if (header)`, the
//   `while (header->Head)` loop (Sizeof twice, the next pointer read before the virtual delete, Head = next), `delete header`,
//   SetEntry(key, 0).
// Callees: CVertexBufferBase::Sizeof() const @ 0x00AC20D0 (x2), the resource's virtual deleting destructor (slot 0), operator delete
//   @ 0x00BFE9BC. Inlined: CEngineTreeFilerBase::FirstKey / NextKey (header opt-in FABLE_RETAIL_CENGINETREEFILER_KEYWALK, FableWin.pdb
//   names; retail's unreferenced out-of-line copies 0x00BF3210 / 0x00BF31D0), GetGenericObject / SetGenericObject through
//   CEngineTreeFiler<T>::GetEntry / SetEntry.
// Layout (Ego_r.pdb): manager {vptr, AllocCount +4, FreePoolMem +8, TotalMemAllocated +0xC, CEngineTreeFiler<CListHeader>
//   ResourceMappingTree +0x10 (24 bytes)}; CEngineDynamic3DResource<CVertexBufferWin32,3> (68 bytes) : CVertexBufferWin32 (0x34)
//   {Key[3] +0x34, PoolNext +0x40}. No shared header exists for the manager or the resource template; the local models follow the
//   landed ctor 0x00BCA0D0 and BuildNewBuffer 0x00BF3380 (CListHeader {Head, Tail}: the list the pool links through PoolNext).
// Pick-any: the object also emits the header inlines as COMDATs, none referenced by the leaf and none bound at HEAD: NextKey (57 bytes)
//   and FirstKey (51) are EQ to retail's copies 0x00BF31D0 / 0x00BF3210; GetGenericObject (15), SetGenericObject (16) and the
//   CListHeader GetEntry / SetEntry are EQ to retail's accessor copies 0x00BC9B10 / 0x00BC9AF0 (no NEQ copy).
#define FABLE_RETAIL_CENGINETREEFILER_INLINES
#define FABLE_RETAIL_CENGINETREEFILER_KEYWALK
#define FABLE_RETAIL_CVERTEXBUFFERWIN32
#define FABLE_RETAIL_CVERTEXBUFFERBASE_ISBUSY_SIZEOF
#include "engine/CEngineTreeFiler.h"
#include "engine/CVertexBufferWin32.h"

template <class T, long N> class CEngineDynamic3DResource : public T {
public:
    unsigned long             Key[N];                    // +0x34
    CEngineDynamic3DResource* PoolNext;                  // +0x40
};

template <class TResource> struct CEngineDynamic3DResourceManager {
public:
    struct CListHeader {
        TResource* Head;                                 // +0x00
        TResource* Tail;                                 // +0x04
    };
    long AllocCount;                                     // +0x04
    long FreePoolMem;                                    // +0x08
    long TotalMemAllocated;                              // +0x0c
    CEngineTreeFiler<CListHeader> ResourceMappingTree;   // +0x10
    virtual long GetTotalBytesAllocated() const;         // vtable 0x012A69DC
    virtual long GetTotalBytesFree() const;
    void ReleaseResources();
private:
    virtual void FreeMemory();
};

template <class TResource>
void CEngineDynamic3DResourceManager<TResource>::ReleaseResources()
{
    for (unsigned long key = ResourceMappingTree.FirstKey(); key; key = ResourceMappingTree.NextKey(key)) {
        CListHeader* header = ResourceMappingTree.GetEntry(key);
        if (header) {
            while (header->Head) {
                FreePoolMem -= header->Head->Sizeof();
                TotalMemAllocated -= header->Head->Sizeof();
                TResource* next = header->Head->PoolNext;
                delete header->Head;
                header->Head = next;
            }
            delete header;
            ResourceMappingTree.SetEntry(key, 0);
        }
    }
}

template void CEngineDynamic3DResourceManager<CEngineDynamic3DResource<CVertexBufferWin32, 3> >::ReleaseResources();