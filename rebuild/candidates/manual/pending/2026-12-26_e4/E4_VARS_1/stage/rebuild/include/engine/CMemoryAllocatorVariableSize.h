// Virtual functions as in both PDBs and in the retail table (slot addresses beside them); off by default.
#ifdef FABLE_RETAIL_VT_CMEMORYALLOCATORVARIABLESIZE
#ifndef FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE
#endif
#endif
#ifndef FABLE_ENGINE_CMEMORYALLOCATORVARIABLESIZE_H
#define FABLE_ENGINE_CMEMORYALLOCATORVARIABLESIZE_H
#include "engine/CMemoryAllocatorBase.h"
#ifdef FABLE_RETAIL_ALLOCATOR_REMOVE_TREE_PASS32
class CDeletedNodeChildInfo;
#endif
// Original PDB nested types and complete storage; native field offsets preserved.
#ifdef FABLE_RETAIL_VT_CMEMORYALLOCATORVARIABLESIZE
#endif
class CMemoryAllocatorVariableSize : public CMemoryAllocatorBase {   // Ego_r.pdb: 0xc38 bytes
#ifdef FABLE_RETAIL_VT_CMEMORYALLOCATORVARIABLESIZE
public:
    virtual void* Allocate(unsigned long);                                                                                   // slot 0 0x00A659C0
    virtual void Deallocate(void*);                                                                                          // slot 1 0x00A65A50
    virtual unsigned long GetAllAllocatedAreas(void**, unsigned long);                                                       // slot 2 0x00A65260
    virtual unsigned long GetAllocationSize(void*);                                                                          // slot 3 0x00A651B0
    virtual unsigned long GetAllocationSizeIncludingHeader(void*);                                                           // slot 4 0x00A651E0
    virtual unsigned long GetLargestFreeAreaSize();                                                                          // slot 5 0x00A64500
    virtual unsigned long GetTotalMemoryControlledByAllocator();                                                             // slot 6 0x00A65210
    virtual unsigned long GetTotalMemoryAllocated();                                                                         // slot 7 0x00A64DB0
    virtual unsigned long GetNoFreeAreas();                                                                                  // slot 8 0x00A64530
    virtual unsigned long GetNoAllocatedAreas();                                                                             // slot 9 0x00A64560
    virtual float GetFragmentation();                                                                                        // slot 10 0x00A64590
    virtual void* GetAllocatedArea(long);                                                                                    // slot 11 0x00A652D0
    virtual unsigned long GetHeaderOverhead();                                                                               // slot 12 0x00A64E20
    virtual void Validate();                                                                                                 // slot 14 0x00A65330
private:
#endif
public:
    class CMemoryArea;
    class CMemoryAreaChunk {                    // Ego_r.pdb: 52 bytes
    public:
        static unsigned long FABLE_FASTCALL GetHeaderSize(){return CMemoryAllocatorBase::StaticAlign(sizeof(CMemoryAreaChunk));}
        long              TotalDataSize;        // +0x00
        long              NoFreeAreas;          // +0x04
        long              NoAllocatedAreas;     // +0x08
        long              FreeDataSize;         // +0x0c
        long              LargestFreeAreaSize;  // +0x10
        long              SmallestFreeAreaSize; // +0x14
        CMemoryAllocatorVariableSize* PParentAllocator;   // +0x18
        bool              Permanent;            // +0x1c
        bool              DemandPaged;          // +0x1d
        CMemoryAreaChunk* PNextChunk;           // +0x20
        CMemoryAreaChunk* PPreviousChunk;       // +0x24
        CMemoryArea*      PFirstFreeArea;       // +0x28
        CMemoryArea*      PLastFreeArea;        // +0x2c
        CMemoryArea*      PFirstAllocatedArea;  // +0x30
#ifdef FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_ALLOCATE
        // Retail opt-in (Codex pass 17): public original nested-class method.
        CMemoryArea* AllocAreaFromArea(CMemoryArea* area, long size);
#endif
#ifdef FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_ALLOC_FROM_AREA
    protected:
        void RemoveAreaFromFreeList(CMemoryArea*);
        void InsertAreaIntoFreeList(CMemoryArea*);
        void InsertAreaIntoAllocatedList(CMemoryArea* parea);
    public:
#endif
        void Init(void* memory, long size, CMemoryAllocatorVariableSize* parent);   // 0x00A65410
#ifdef FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_CONSOLIDATEADJACENT
        // Retail opt-in (row 0x00A65590): Ego_r.pdb and FableWin.pdb
        // ?ConsolidateAdjacentFreeAreas@CMemoryAreaChunk@CMemoryAllocatorVariableSize@@QAEXPAVCMemoryArea@2@@Z. Declaration only.
        void ConsolidateAdjacentFreeAreas(CMemoryArea* area);
#endif
#ifdef FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_DELETECHUNK
        // Retail opt-in (row 0x00A65A50): ?FreeArea@CMemoryAreaChunk@CMemoryAllocatorVariableSize@@QAEXPAVCMemoryArea@2@@Z.
        void FreeArea(CMemoryArea* area);   // 0x00A658E0
#endif
    };
    class CMemoryArea {                         // Ego_r.pdb: 32 bytes
    public:
        static long FABLE_FASTCALL GetHeaderSize(){return CMemoryAllocatorBase::StaticAlign(sizeof(CMemoryArea));}
#ifdef FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_ALLOCATE
        void* GetDataStart() const {return (char*)this + GetHeaderSize();}
#endif
#ifdef FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_ALLOC_FROM_AREA
        static CMemoryArea* FABLE_FASTCALL Create(void* pstart,CMemoryAreaChunk* pparent_chunk,unsigned long data_size);
        long GetDataSize()const{return DataSize;}
        long GetTotalSize()const{return DataSize+GetHeaderSize();}
#endif
        CMemoryArea*      PNextArea;            // +0x00
        CMemoryArea*      PRightChild;          // +0x04
        CMemoryArea*      PPreviousArea;        // +0x08
        CMemoryArea*      PParentArea;          // +0x0c
        CMemoryArea*      PLeftChild;           // +0x10
        CMemoryAreaChunk* PParentChunk;         // +0x14
        long              DataSize;             // +0x18
        unsigned char     Colour;               // +0x1c
        unsigned char     ID;                   // +0x1d
    };
protected:
#ifdef FABLE_RETAIL_ALLOCATOR_REMOVE_TREE_PASS32
#ifdef FABLE_RETAIL_ALLOCATOR_INSERT_TREE_PASS32
    void InsertFixup(CMemoryArea* area);
    void InsertIntoTree(CMemoryArea* root, CMemoryArea* area);
#endif
    void RotateLeft(CMemoryArea* node);
    void RotateRight(CMemoryArea* node);
    void RemoveFromTree(CMemoryArea* area_to_remove);
    void RemoveFromTreeFixup(CMemoryArea* area, const CDeletedNodeChildInfo* info);
    bool IsNodeBlack(const CMemoryArea* pnode) const { return pnode == 0 || pnode->Colour == 1; }   // FableWin.pdb ?IsNodeBlack@CMemoryAllocatorVariableSize@@IBE_NPBVCMemoryArea@1@@Z (inlined everywhere in release)
#endif
    CMemoryAreaChunk* PFirstChunk;              // +0xc1c
    long              MinChunkSize;             // +0xc20
    long              NoFreesSinceConsolidation;   // +0xc24
    unsigned long     Flags;                    // +0xc28 (bit 1: read-only pages)
    unsigned long     InternalFlags;            // +0xc2c
    unsigned long     ExtraMemUsedByOS;         // +0xc30
    CMemoryArea*      PTreeRoot;                // +0xc34
public:
#ifdef FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_ALLOCATE
#ifndef FABLE_RETAIL_VT_CMEMORYALLOCATORVARIABLESIZE
    virtual void* Allocate(unsigned long size);
#endif
    CMemoryArea* AllocateMemoryFromExistingChunks(unsigned long size)
    {
        unsigned long data_size = Align(size);
        CMemoryArea* pbest_area = GetTreeAreaWithSizeGreaterThanOrEqualTo(data_size);
        if (pbest_area) {
            CMemoryAreaChunk* pchunk = pbest_area->PParentChunk;
            return pchunk->AllocAreaFromArea(pbest_area, data_size);
        }
        return 0;
    }
protected:
    CMemoryArea* GetTreeAreaWithSizeGreaterThanOrEqualTo(long size) const;
public:
#endif
#ifdef FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_CTOR
    // Retail opt-in (wf14f, row 0x009F20B0): the constructor (Ego_r.pdb ??0CMemoryAllocatorVariableSize@@QAE@PAXJ0JKKK@Z,
    // retail 0x00A65930, landed) and the class's virtual overrides (Ego_r.pdb U-members), so the class is concrete and
    // can be created with new. Declarations only; needs FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE (polymorphic base).
    CMemoryAllocatorVariableSize(void* heap,long min_chunk_size,void* pbase,long initial_size,unsigned long alignment,unsigned long flags,unsigned long internal_flags);
    virtual ~CMemoryAllocatorVariableSize();
#ifndef FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_ALLOCATE
#ifndef FABLE_RETAIL_VT_CMEMORYALLOCATORVARIABLESIZE
    virtual void* Allocate(unsigned long size);
#endif
#endif
#ifndef FABLE_RETAIL_VT_CMEMORYALLOCATORVARIABLESIZE
    virtual void Deallocate(void*);
#endif
#ifndef FABLE_RETAIL_VT_CMEMORYALLOCATORVARIABLESIZE
    virtual unsigned long GetAllAllocatedAreas(void**,unsigned long);
#endif
#ifndef FABLE_RETAIL_VT_CMEMORYALLOCATORVARIABLESIZE
    virtual unsigned long GetAllocationSize(void*);
#endif
#ifndef FABLE_RETAIL_VT_CMEMORYALLOCATORVARIABLESIZE
    virtual unsigned long GetAllocationSizeIncludingHeader(void*);
#endif
#ifndef FABLE_RETAIL_VT_CMEMORYALLOCATORVARIABLESIZE
    virtual unsigned long GetLargestFreeAreaSize();
#endif
#ifndef FABLE_RETAIL_VT_CMEMORYALLOCATORVARIABLESIZE
    virtual unsigned long GetTotalMemoryControlledByAllocator();
#endif
#ifndef FABLE_RETAIL_VT_CMEMORYALLOCATORVARIABLESIZE
    virtual unsigned long GetTotalMemoryAllocated();
#endif
#ifndef FABLE_RETAIL_VT_CMEMORYALLOCATORVARIABLESIZE
    virtual unsigned long GetNoFreeAreas();
#endif
#ifndef FABLE_RETAIL_VT_CMEMORYALLOCATORVARIABLESIZE
    virtual unsigned long GetNoAllocatedAreas();
#endif
#ifndef FABLE_RETAIL_VT_CMEMORYALLOCATORVARIABLESIZE
    virtual float GetFragmentation();
#endif
#ifndef FABLE_RETAIL_VT_CMEMORYALLOCATORVARIABLESIZE
    virtual void* GetAllocatedArea(long);
#endif
#ifndef FABLE_RETAIL_VT_CMEMORYALLOCATORVARIABLESIZE
    virtual unsigned long GetHeaderOverhead();
#endif
#ifndef FABLE_RETAIL_VT_CMEMORYALLOCATORVARIABLESIZE
    virtual void Validate();
#endif
#endif
    long InternalAlloc(long no_bytes,void** pdata);
protected:
    CMemoryAreaChunk* NewChunk(long request_size);
#ifdef FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_DELETECHUNK
    // Retail opt-in (rows 0x00A65690, 0x00A65A50): Ego_r.pdb and FableWin.pdb ?DeleteChunk@CMemoryAllocatorVariableSize@@IAEXPAVCMemoryAreaChunk@1@@Z.
    void DeleteChunk(CMemoryAreaChunk* chunk);   // 0x00A65390
#endif
#ifdef FABLE_RETAIL_CMEMORYALLOCATORBASE_CTOR
    // Retail opt-in (row 0x00A65930): Ego_r.pdb and FableWin.pdb ?NewChunkDemandPaged@..@@IAEPAVCMemoryAreaChunk@1@PAXJ@Z.
    CMemoryAreaChunk* NewChunkDemandPaged(void* memory, long size);   // 0x00A65830
#endif
};

#ifdef FABLE_RETAIL_ALLOCATOR_REMOVE_TREE_PASS32
// Ego_r and FableWin describe the null child passed to the red-black deletion fixup.
class CDeletedNodeChildInfo {
public:
    bool LeftChild;
    CMemoryAllocatorVariableSize::CMemoryArea* PParent;
    unsigned char Colour;
    bool Valid;
};
FABLE_STATIC_ASSERT_AT(135, sizeof(CDeletedNodeChildInfo) == 12);
#endif

#ifdef FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_ALLOC_FROM_AREA
inline CMemoryAllocatorVariableSize::CMemoryArea* FABLE_FASTCALL CMemoryAllocatorVariableSize::CMemoryArea::Create(void* pstart,CMemoryAreaChunk* pparent_chunk,unsigned long data_size)
{
 CMemoryArea* parea=(CMemoryArea*)pstart;
 parea->PNextArea=0;parea->PRightChild=0;parea->PPreviousArea=0;parea->PParentArea=0;parea->PLeftChild=0;
 parea->Colour=0;parea->PParentChunk=pparent_chunk;parea->DataSize=data_size;
 return parea;
}
inline void CMemoryAllocatorVariableSize::CMemoryAreaChunk::InsertAreaIntoAllocatedList(CMemoryArea* parea)
{
 parea->PNextArea=PFirstAllocatedArea;
 parea->PPreviousArea=0;
 if(PFirstAllocatedArea)PFirstAllocatedArea->PPreviousArea=parea;
 PFirstAllocatedArea=parea;
 ++NoAllocatedAreas;
}
#endif

#if defined(FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_ALLOCATE) && defined(FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE_TREEAREA_BODY)
// Opt-in (B3, row 0x00A64C10): the body of FableWin.pdb / Ego_r.pdb
// ?GetTreeAreaWithSizeGreaterThanOrEqualTo@CMemoryAllocatorVariableSize@@IBEPAVCMemoryArea@1@J@Z, the best-fit walk from PTreeRoot
// (+0xc34): an exact DataSize (+0x18) match returns at once, else the smallest larger area (left child +0x10 when larger, right
// child +0x04 when smaller). Retail keeps one out-of-line copy at 0x00A64C10 that Allocate 0x00A659C0 and
// AllocateMemoryFromExistingChunks 0x00A656E0 call. Inline (pick-any) and not inlined, so the row and its callers emit one
// identical COMDAT copy instead of a strong same-TU definition.
#if defined(_MSC_VER)
__declspec(noinline)
#endif
inline CMemoryAllocatorVariableSize::CMemoryArea* CMemoryAllocatorVariableSize::GetTreeAreaWithSizeGreaterThanOrEqualTo(long size) const
{
    CMemoryArea* best = 0;
    CMemoryArea* area = PTreeRoot;
    while (area) {
        if (area->DataSize == size) return area;
        if (area->DataSize > size) {
            if (!best || area->DataSize < best->DataSize) best = area;
            area = area->PLeftChild;
        } else {
            area = area->PRightChild;
        }
    }
    return best;
}
#endif

#endif
