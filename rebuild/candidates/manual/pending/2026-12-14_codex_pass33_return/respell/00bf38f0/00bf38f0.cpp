// Leaf: ?Clear@CEngineLandscapePatch@@QAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_CBANKFILEASYNCDATA_WATER
#define FABLE_RETAIL_PATCH_CLEAR_PASS33
#define FABLE_RETAIL_CWATERPATCHMESH
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER_GPLANDSCAPERENDERER
#include "engine/CEngineLandscapeMap.h"
#include "engine/CEngineLandscapeRenderer.h"
#include "engine/CEngineLandscapeMemoryManager.h"
#include "engine/CWaterPatchMesh.h"

// Release chain. The flattened drawing view does not carry its virtual destructor.
class CLandscapeLayerMesh : public CMovableResource { public:    // vtable 0x012A835C (the chain element, 0x54 bytes)
    virtual ~CLandscapeLayerMesh();                // vtable slot 0
    unsigned char        _pad04[0x38];
    CLandscapeLayerMesh* Next;                     // +0x3C
    void DeleteForegroundVertexBuffer();           // 0x00BFDD40
};

template <class T> inline void SafeDeleteRef(T*& p) { delete p; p = 0; }
void CEngineLandscapePatch::Clear()
{
    if (HasForegroundVB) {
        for (CLandscapeLayerMesh* mesh = LayerMeshList; mesh; mesh = mesh->Next)
            mesh->DeleteForegroundVertexBuffer();
        TexturesLoaded = HasForegroundVB = ForegroundCanDraw = false;
    }
    if (LayerMeshList) {
        delete LayerMeshList;
        LayerMeshList = 0;
        TexturesLoaded = HasForegroundVB = ForegroundCanDraw = false;
    }
    if (FastAccessTextureIDs) {
        NEngineInternal::GPLandscapeRenderer->MemoryManager->FreeVirtual(FastAccessTextureIDs);
        FastAccessTextureIDs = 0;
    }
    CBankFileAsyncData::DiscardAsyncData(LoadingPatch);
    if (WaterPatch)
        SafeDeleteRef(WaterPatch);
}
