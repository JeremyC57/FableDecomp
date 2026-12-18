// CLocalDetailCacheMap::CObjectCacheGroupCollection::StaticUpdate(CEngineStaticMapFileBlockManager*, const CObjectTypeCollectionPalette&, double) -- stream this cache group in while the camera is inside its (video-option adjusted) fade range and there is frame time left, otherwise unload it
// Leaf: ?StaticUpdate@CObjectCacheGroupCollection@CLocalDetailCacheMap@@QAE_NPAVCEngineStaticMapFileBlockManager@@ABVCObjectTypeCollectionPalette@2@N@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BDEB50, 143 bytes (+ int3 padding; `ret 10h`).
// Callees: CEngineLocalDetailGenerator::ModifyFadeDistanceForVideoOptions(unsigned long, float) @ 0x00B597E0 (generator global
//   0x01436E88), GFGetFastSubFrameTimer @ 0x009E1C70 (`__fastcall`, double), LoadContents @ 0x00BDE860, UnloadContents @ 0x00BDD9A0.
// Layout = Ego_r.pdb CObjectCacheGroupCollection: BoundingSphere +8 (centre, radius +0x14), MaxFadeDistance +0x18,
//   PrimitiveTypeMask +0x1c; the camera global 0x01436EA0 keeps its world position at +0x54.
// Shape: the distance from the camera to the sphere surface is a float local (the `push ecx` word); `fade > distance` then
//   `GFGetFastSubFrameTimer() < deadline` (`test ah,5 ; jp`) guard the load, whose bool is returned; the unload path returns false.
// Naming (kit P2_NEI_1, 2026-12-18): 0x01436E88 binds ?GPLocalDetailGenerator@NEngineInternal@@3PAVCEngineLocalDetailGenerator@@A (was the descriptive g_pLocalDetailGenerator) -- the Ego_d.pdb data symbol (one PDB name set, owner 2026-11-30), the spelling of the definer CEngine::Initialise 0x00B26360.
#include <math.h>
#pragma intrinsic(sqrt)
#include "engine/C3DVector.h"
class C3DBoundingSphere { public:
    C3DVector Centre;
    float     Radius;
};
class CEngineCamera { public:
    unsigned char _pad00[0x54];
    C3DVector     Position;                                 // +0x54
};
class CEngineLocalDetailGenerator { public:
    float ModifyFadeDistanceForVideoOptions(unsigned long typeMask, float distance);   // 0x00B597E0
};
namespace NEngineInternal { extern CEngineCamera* GPCamera; }                      // 0x01436EA0
namespace NEngineInternal { extern CEngineLocalDetailGenerator* GPLocalDetailGenerator; } // 0x01436E88
double __fastcall GFGetFastSubFrameTimer();                 // 0x009E1C70
class CEngineStaticMapFileBlockManager;
class CMovableResource { public:
    virtual void v00();
};
class CLocalDetailCacheMap { public:
    class CObjectTypeCollectionPalette;
    class CObjectCacheGroupCollection : public CMovableResource { public:
        CObjectCacheGroupCollection* Next;                  // +0x04
        C3DBoundingSphere            BoundingSphere;        // +0x08
        float                        MaxFadeDistance;       // +0x18
        unsigned long                PrimitiveTypeMask;     // +0x1c
        bool LoadContents(CEngineStaticMapFileBlockManager* blocks, const CObjectTypeCollectionPalette& palette);   // 0x00BDE860
        void UnloadContents(CEngineStaticMapFileBlockManager* blocks);                                            // 0x00BDD9A0
        bool StaticUpdate(CEngineStaticMapFileBlockManager* blocks, const CObjectTypeCollectionPalette& palette, double deadline);
    };
};

bool CLocalDetailCacheMap::CObjectCacheGroupCollection::StaticUpdate(CEngineStaticMapFileBlockManager* blocks,
                                                                     const CObjectTypeCollectionPalette& palette, double deadline)
{
    const C3DVector& camera = NEngineInternal::GPCamera->Position;
    float dx = BoundingSphere.Centre.X - camera.X;
    float dy = BoundingSphere.Centre.Y - camera.Y;
    float dz = BoundingSphere.Centre.Z - camera.Z;
    float distance = (float)sqrt(dx * dx + dy * dy + dz * dz) - BoundingSphere.Radius;
    if (NEngineInternal::GPLocalDetailGenerator->ModifyFadeDistanceForVideoOptions(PrimitiveTypeMask, MaxFadeDistance) > distance) {
        if (GFGetFastSubFrameTimer() < deadline)
            return LoadContents(blocks, palette);
        return false;
    }
    UnloadContents(blocks);
    return false;
}