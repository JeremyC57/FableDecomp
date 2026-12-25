// CLocalDetailCacheMap::CQuadTreeElement::LoadStaticContents(CEngineStaticMapFileBlockManager* block_manager, const CObjectTypeCollectionPalette& palette)
// -- once the element's file block is in memory, read its object-cache-group headers and the four optional children from it (requesting the
// block on the first call); false when already loaded or on an allocation failure (which unloads again).
// Leaf: ?LoadStaticContents@CQuadTreeElement@CLocalDetailCacheMap@@QAE_NPAVCEngineStaticMapFileBlockManager@@ABVCObjectTypeCollectionPalette@2@@Z
//   (Ego_r.pdb 0x00A8FEE0, FableWin.pdb 0x02E38B70). Retail 0x00BDE390, 618 bytes, `ret 8`.
// FIX5 (2026-12-10) re-author: nested in CLocalDetailCacheMap on the shared header (opt-in FABLE_RETAIL_CLOCALDETAILCACHEMAP_LOADSTATICCONTENTS);
// the old row modelled CQuadTreeElement / CObjectCacheGroupCollection at global scope and bound wrong spellings to 0x00BDE290 / 0x00BDE190 /
// 0x00BDDF30 / 0x00BDE020 and the vtable 0x012A7DDC.
// Statement order from FableWin.pdb 0x02E38B70: AddRequest (once), IsBlockLoaded, GetBlockData + CMemoryDataInputStream, ReadSLONG count,
// class operator new + ctor(Map, -1) per group (fail -> mark loaded, UnloadStaticContents, false), LoadHeader per group, per child ReadSLONG
// flag -> operator new + ctor(Map, 0, 0, 0, 0) + LoadHeader (fail as above) else 0, mark loaded, ClearLoadRequest (expanded in retail).
// Callees: AddRequest 0x00BE06B0, IsBlockLoaded 0x00BE0480, GetBlockData 0x00BE04C0, ReleaseRequest 0x00BE0400, CMemoryDataInputStream
// 0x00994930, ~CDataStream 0x00993B10, CDataInputStream::ReadWithSrcChunkOverflow 0x00993CA0 (the shared inline ReadSLONG), AllocVirtual
// 0x00BD9AF0 on NEngineInternal::GPLandscapeRenderer (0x01436EA8) +0x6B0 MemoryManager, CObjectCacheGroupCollection::LoadHeader 0x00BDE190,
// CQuadTreeElement ctor 0x00BDDF30, LoadHeader 0x00BDE290, UnloadStaticContents 0x00BDE020, vtable ??_7CObjectCacheGroupCollection 0x012A7DDC.
#include "fable_compiler.h"
#include <string.h>
#pragma intrinsic(memcpy)

#define FABLE_RETAIL_CDATAINPUTSTREAM
#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_SUBOBJECTS
#define FABLE_RETAIL_CLOCALDETAILCACHEMAP_LOADSTATICCONTENTS
#define FABLE_RETAIL_CENGINESTATICMAPFILEBLOCKMANAGER_ADDREQUEST
#define FABLE_RETAIL_CENGINESTATICMAPFILEBLOCKMANAGER_RELEASEREQUEST
#define FABLE_RETAIL_CENGINESTATICMAPFILEBLOCKMANAGER_GETBLOCKDATA_CONST
#define FABLE_RETAIL_CENGINESTATICMAPFILEBLOCKMANAGER_ISBLOCKLOADED
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER
#include "stlport/fable_containers.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CLocalDetailCacheMap.h"
#include "engine/CEngineStaticMapFileBlockManager.h"
#include "engine/CEngineLandscapeRenderer.h"        // MemoryManager +0x6b0 (Ego_r.pdb CEngineLandscapeRenderer)
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#include "engine/CEngineLandscapeMemoryManager.h"   // AllocVirtual 0x00BD9AF0

inline void* __fastcall CLocalDetailCacheMap::CObjectCacheGroupCollection::operator new(unsigned int size, CMovableResource* owner)
{
    return NEngineInternal::GPLandscapeRenderer->MemoryManager->AllocVirtual(size, owner);
}
inline void __fastcall CLocalDetailCacheMap::CObjectCacheGroupCollection::operator delete(void* p, CMovableResource*)
{
    NEngineInternal::GPLandscapeRenderer->MemoryManager->FreeVirtual(p);
}
inline void __fastcall CLocalDetailCacheMap::CObjectCacheGroupCollection::operator delete(void* p) { operator delete(p, (CMovableResource*)0); }   // expanded in the deleting destructor 0x00BDF9E0
inline CLocalDetailCacheMap::CObjectCacheGroupCollection::CObjectCacheGroupCollection(CLocalDetailCacheMap* map, long cache_group_index)
    : Next(0), PrimitiveTypeMask(0), ObjectTypeCollections(0), Map(map), FileBlockPos(0), FileBlockSize(0), OffsetIntoFileBlock(0),
      CacheGroupIndex((unsigned short)cache_group_index)
{
    RenderUpdateNeeded = false;
    Loading = false;
}
inline void* __fastcall CLocalDetailCacheMap::CQuadTreeElement::operator new(unsigned int size, CMovableResource* owner)
{
    return NEngineInternal::GPLandscapeRenderer->MemoryManager->AllocVirtual(size, owner);
}
inline void __fastcall CLocalDetailCacheMap::CQuadTreeElement::operator delete(void* p, CMovableResource*)
{
    NEngineInternal::GPLandscapeRenderer->MemoryManager->FreeVirtual(p);
}
inline void __fastcall CLocalDetailCacheMap::CQuadTreeElement::operator delete(void* p) { operator delete(p, (CMovableResource*)0); }   // expanded in the deleting destructor 0x00BDFA10
inline void CLocalDetailCacheMap::CQuadTreeElement::ClearLoadRequest(CEngineStaticMapFileBlockManager* block_manager)
{
    if (Loading) {
        block_manager->ReleaseRequest(FileBlockPos);
        Loading = false;
    }
}

bool CLocalDetailCacheMap::CQuadTreeElement::LoadStaticContents(CEngineStaticMapFileBlockManager* block_manager,
                                                                const CObjectTypeCollectionPalette& palette)
{
    if (StaticContentsLoaded)
        return false;
    if (!Loading) {
        block_manager->AddRequest(FileBlockPos, FileBlockSize, false);
        Loading = true;
    }
    if (block_manager->IsBlockLoaded(FileBlockPos)) {
        CMemoryDataInputStream stream(block_manager->GetBlockData(FileBlockPos) + OffsetIntoFileBlock,
                                      FileBlockSize - OffsetIntoFileBlock);
        long no_groups = stream.ReadSLONG();
        for (long c1 = 0; c1 < no_groups; ++c1) {
            CObjectCacheGroupCollection* group = new (this) CObjectCacheGroupCollection(Map, -1);
            if (!group) {
                StaticContentsLoaded = true;
                UnloadStaticContents(block_manager);
                return false;
            }
            group->Next = ObjectCacheGroupCollections;
            ObjectCacheGroupCollections = group;
        }
        for (CObjectCacheGroupCollection* group = ObjectCacheGroupCollections; group; group = group->Next)
            group->LoadHeader(stream);
        for (long c2 = 0; c2 < 4; ++c2) {
            if (stream.ReadSLONG()) {
                Children[c2] = new (this) CQuadTreeElement(Map, 0, 0, 0, 0);
                if (!Children[c2]) {
                    StaticContentsLoaded = true;
                    UnloadStaticContents(block_manager);
                    return false;
                }
                Children[c2]->LoadHeader(stream);
            } else
                Children[c2] = 0;
        }
        StaticContentsLoaded = true;
        ClearLoadRequest(block_manager);
    }
    return true;
}
