// CLocalDetailCacheMap::CObjectCacheGroupCollection::LoadContents(CEngineStaticMapFileBlockManager* blocks, const CObjectTypeCollectionPalette& palette) -- once this group's file block is in memory, decompress its contents and load one object-type collection per stored type; false when already loaded or a collection fails (the contents are unloaded again)
// Leaf: ?LoadContents@CObjectCacheGroupCollection@CLocalDetailCacheMap@@QAE_NPAVCEngineStaticMapFileBlockManager@@ABVCObjectTypeCollectionPalette@2@@Z
// Flags: /d2inlT91
// Inline-budget: /d2inlT91 -- the shared CMemoryDataInputStream::ReadConstData (engine/CMemoryDataInputStream.h, plain inline) stays out of line without it (DIFFER 688v752 without it, NF188; T90 DIFFER, T91 RELOCATION_MATCH: the smallest N, landing sweep); per-row flag, EXTRA_RULES inline section.
// NF131 (2026-11-20, q6182): the row-local CMemoryDataInputStream ctor declaration respelled in place to the PDB (const void*, unsigned long):
//   ??0CMemoryDataInputStream@@QAE@PBXK@Z (Ego_r.pdb 0x00AFCA20 + FableWin.pdb 0x030849C0), the spelling the other landed callers of 0x00994930 bind.
// Shape (what keeps retail's register plan: ebx = 4 for the two ReadLongs, then the buffer data across the
//   GetDataAndSkip calls, and the zero register created only before the type-collection loop; ebp = the written size
//   across the CTemporaryBuffer constructor):
//   * the buffer is constructed from `uncompressedSize + 3` and `written` is assigned the same expression AFTER the
//     constructor, so the CSE'd sum lives in ebp across the call and is stored to its slot afterwards
//     (`mov ebp,[esp+10h] ; add ebp,3 ; push ebp ; call ; mov [esp+18h],ebp`); a `written` computed before the
//     constructor is stored before the call and frees a callee-saved register for an entry-hoisted zero;
//   * the decompression target and the contents stream source are `buffer.GetData()` (an inline accessor): VC7.1
//     evaluates call-shaped arguments first, so the data pointer is loaded into ebx BEFORE the inlined GetDataAndSkip
//     (`mov ebx,[esp+20h]` right after the constructor) and re-read for the contents stream; a plain `buffer.Data`
//     argument is loaded at its push, after the calls. With ebx/ebp busy that way, the zero is materialised late.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BDE860, 750 bytes (`ret 8`).
// Callees: CEngineStaticMapFileBlockManager AddRequest 0x00BE06B0, IsBlockLoaded 0x00BE0480, GetBlockData 0x00BE04C0,
//   ReleaseRequest 0x00BE0400; CMemoryDataInputStream(data, size) 0x00994930 / dtor 0x00993B10, CDataInputStream
//   ReadWithSrcChunkOverflow 0x00993CA0 and SetPositionAssumeWithinSourceChunk 0x00993C10, virtual GetPosition (slot 2);
//   CTemporaryBuffer(size, pool, scratch) 0x00A98860 / dtor 0x00A98910, lzo1x_decompress_asm_fast 0x00C069D0 (cdecl); the movable
//   resource pool's Allocate 0x00BD9AF0 (CObjectTypeCollection's class operator new), CObjectTypeCollection::Load
//   0x00BDE680, UnloadContents 0x00BDD9A0; the engine global 0x01436EA8 (+0x6B0 the local-detail pool), the shared
//   scratch buffer 0x013CB498, CObjectTypeCollection vtable 0x012A7D9C.
// Layout (Ego_r.pdb, retail offsets confirmed by the body): CObjectCacheGroupCollection ObjectTypeCollections +0x20,
//   Map +0x24, FileBlockPos +0x28, FileBlockSize +0x2c, OffsetIntoFileBlock +0x30, Loading bit 1 of +0x36;
//   CObjectTypeCollection (retail 0x18): Type +4, Primitives +8, Next +0xc, Map +0x10, RenderUpdateNeeded +0x14.
// NF188 (2026-11-20, q4251): the row-local CDataInputStream / CMemoryDataInputStream models (a user-declared destructor that
//   bound a CMemoryDataInputStream dtor spelling at 0x00993B10) are replaced by the shared engine/CDataInputStream.h /
//   engine/CMemoryDataInputStream.h classes, whose compiler-generated destructor calls ~CDataStream 0x00993B10 directly
//   (??1CDataStream@@UAE@XZ, Ego_r.pdb 0x00AFBBB0 + FableWin.pdb 0x03080440; engine/CDataInputStream.h retry11a note).
#include "fable_compiler.h"
extern "C" void* __cdecl memcpy(void* dest, const void* src, unsigned int bytes);
#pragma intrinsic(memcpy)
extern "C" int __cdecl lzo1x_decompress_asm_fast(const unsigned char* src, unsigned int srcLen, unsigned char* dst,
                                        unsigned int* dstLen, void* work);   // 0x00C069D0

#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#include "engine/CMemoryDataInputStream.h"
class CHandleBasedMemoryPool;
class CScratchBuffer;
extern CScratchBuffer GScratchBuffer;                       // 0x013CB498
struct CTemporaryBuffer {                                    // 0x18 bytes
    CTemporaryBuffer(unsigned long size, CHandleBasedMemoryPool* pool, CScratchBuffer* scratch);   // 0x00A98860
    virtual ~CTemporaryBuffer();                             // 0x00A98910 (Ego_r + FableWin UAE; the one slot of vftable 0x0129DFD8)
    unsigned char*          Data;                            // +0x04
    CHandleBasedMemoryPool* MemoryPool;                      // +0x08
    long                    MemoryHandle;                    // +0x0c
    CScratchBuffer*         ScratchBuffer;                   // +0x10
    long                    AllocateType;                    // +0x14
    FABLE_FORCEINLINE unsigned char* GetData() const { return Data; }
};
#define FABLE_RETAIL_CHANDLEBASEDMEMORYPOOL
#define FABLE_RETAIL_CMOVABLERESOURCEMEMORYPOOL
#include "engine/CMovableResourceMemoryPool.h"
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#include "engine/CEngineLandscapeMemoryManager.h"
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER   // NEngineInternal::GPLandscapeRenderer, 0x01436EA8
#include "engine/CEngineLandscapeRenderer.h"                 // MemoryManager +0x6b0
class CEngineStaticMapFileBlockManager { public:
    bool IsBlockLoaded(long position) const;                 // 0x00BE0480
    const unsigned char* GetBlockData(long position) const;  // 0x00BE04C0
    void ReleaseRequest(long position);                      // 0x00BE0400
    void AddRequest(long position, long size, bool highPriority);   // 0x00BE06B0
};
class CLocalDetailCacheMap { public:
    class CObjectTypeCollectionPalette;
    class CObjectTypeCollection : public CMovableResource { public:        // vtable 0x012A7D9C
        void*                  Type;                         // +0x04
        void*                  Primitives;                   // +0x08
        CObjectTypeCollection* Next;                         // +0x0c
        CLocalDetailCacheMap*  Map;                          // +0x10
        bool                   RenderUpdateNeeded;           // +0x14
        CObjectTypeCollection(CLocalDetailCacheMap* map) : Type(0), Primitives(0), Next(0), Map(map), RenderUpdateNeeded(false) {}
    virtual ~CObjectTypeCollection();
    virtual void RelocateData(long, void*, void*, long);
    virtual bool CanRelocateData(long) const;

        static void* operator new(unsigned int size, CMovableResource* owner) { return NEngineInternal::GPLandscapeRenderer->MemoryManager->AllocVirtual(size, owner); }
        static void operator delete(void* p, CMovableResource* owner);
        static void operator delete(void* p) { NEngineInternal::GPLandscapeRenderer->MemoryManager->FreeVirtual(p); }
        bool Load(CDataInputStream& in, const CObjectTypeCollectionPalette& palette);   // 0x00BDE680
    };
    class CObjectCacheGroupCollection : public CMovableResource {
public:
    virtual ~CObjectCacheGroupCollection();
    virtual void RelocateData(long, void*, void*, long);
    virtual bool CanRelocateData(long) const;
private:
 public:
        CObjectCacheGroupCollection* Next;                   // +0x04
        float                  BoundingSphere[4];            // +0x08
        float                  MaxFadeDistance;              // +0x18
        unsigned long          PrimitiveTypeMask;            // +0x1c
        CObjectTypeCollection* ObjectTypeCollections;        // +0x20
        CLocalDetailCacheMap*  Map;                          // +0x24
        long                   FileBlockPos;                 // +0x28
        long                   FileBlockSize;                // +0x2c
        long                   OffsetIntoFileBlock;          // +0x30
        unsigned short         CacheGroupIndex;              // +0x34
        bool                   RenderUpdateNeeded : 1;       // +0x36 bit 0
        bool                   Loading : 1;                  // +0x36 bit 1
        long                   SourceObjectCount;            // +0x38
        void UnloadContents(CEngineStaticMapFileBlockManager* blocks);   // 0x00BDD9A0
        bool LoadContents(CEngineStaticMapFileBlockManager* blocks, const CObjectTypeCollectionPalette& palette);
    };
};

bool CLocalDetailCacheMap::CObjectCacheGroupCollection::LoadContents(CEngineStaticMapFileBlockManager* blocks, const CObjectTypeCollectionPalette& palette)
{
    if (ObjectTypeCollections)
        return false;
    if (!Loading) {
        blocks->AddRequest(FileBlockPos, FileBlockSize, false);
        Loading = true;
    }
    if (blocks->IsBlockLoaded(FileBlockPos)) {
        CMemoryDataInputStream stream(blocks->GetBlockData(FileBlockPos) + OffsetIntoFileBlock, FileBlockSize - OffsetIntoFileBlock);
        long uncompressedSize = stream.ReadSLONG();
        long compressedSize = stream.ReadSLONG();
        CTemporaryBuffer buffer(uncompressedSize + 3, NEngineInternal::GPLandscapeRenderer->MemoryManager->VirtualMemPool, &GScratchBuffer);
        unsigned int written = uncompressedSize + 3;
        lzo1x_decompress_asm_fast(stream.ReadConstData(compressedSize), compressedSize, buffer.GetData(), &written, 0);
        CMemoryDataInputStream contents(buffer.GetData(), uncompressedSize);
        long typeCount = contents.ReadSLONG();
        for (long i = 0; i < typeCount; ++i) {
            CObjectTypeCollection* collection = new (this) CObjectTypeCollection(Map);
            if (collection == 0) {
                UnloadContents(blocks);
                return false;
            }
            collection->Next = ObjectTypeCollections;
            ObjectTypeCollections = collection;
        }
        for (CObjectTypeCollection* collection = ObjectTypeCollections; collection != 0; collection = collection->Next) {
            if (!collection->Load(contents, palette)) {
                UnloadContents(blocks);
                return false;
            }
        }
        if (Loading) {
            blocks->ReleaseRequest(FileBlockPos);
            Loading = false;
        }
    }
    return true;
}