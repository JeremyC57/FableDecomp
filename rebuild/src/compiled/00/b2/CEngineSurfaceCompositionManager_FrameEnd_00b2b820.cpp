// CEngineSurfaceCompositionManager::FrameEnd -- retain shared surface caches, release unused caches and end banks.
// Retail00B2B820,233 bytes. Native method this is CEngineComponent subobject +0x7c into complete manager.
// A member of the shared retail class since 2026-12-23 (slot 2 of vftable 0x012A1200; Ego_r.pdb and FableWin.pdb); was a local class CSurfaceCompositionFrameEnd.
// Native list head full88, banks398/6a4, CurrentFrame9d0, TextureManager9d4, CacheSize10d8.
// Donor list88 but16-byte vectors/larger banks shift later members (banks41c/7a4, frameb50).
// Calls frame Sizeof009FCBF0, texture FrameEnd00A698B0, resource bank009FC430,
// graphic banks009FD660, operator delete00BFE9BC and free00BFEA14. CCPPointerInfo callback is void __fastcall(void*) at4, Data8.
// Leaf: ?FrameEnd@CEngineSurfaceCompositionManager@@UAEXABVCEngineComponentParams@@@Z
#include "fable_compiler.h"
#define FABLE_RETAIL_VT_CENGINESURFACECOMPOSITIONMANAGER
#define FABLE_RETAIL_CENGINESURFACECOMPOSITIONMANAGER_MEMBERS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CGRAPHICFRAME
#define FABLE_RETAIL_CGRAPHICFRAME_GETTEXTURE
#define FABLE_RETAIL_CGRAPHICFRAME_SIZEOF
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTEXTUREMANAGER_FRAMEEND
#include "engine/CEngineSurfaceCompositionManager.h"
#include "engine/CCompositeSurfaceCache.h"
void CEngineSurfaceCompositionManager::FrameEnd(const CEngineComponentParams&)
{
    CacheSizeBytes = 0;
    std::list<CCountedPointer<CCompositeSurfaceCache> >::iterator itr = CachedSurfaces.begin();
    while (itr != CachedSurfaces.end()) {
        std::list<CCountedPointer<CCompositeSurfaceCache> >::iterator next = itr;
        ++next;
        if ((*itr).GetReferenceCount() > 1)
            CacheSizeBytes += (*itr)->GraphicFrame.Sizeof();
        else
            CachedSurfaces.erase(itr);
        itr = next;
    }
    TextureManager.FrameEnd();
    CResourceBank::FrameEnd();
    CompletedBankFile.FrameEnd();
    CustomTextureBankFile.FrameEnd();
    ++CurrentFrame;
}