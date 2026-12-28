// CEngineLandscapePatch::RenderForegroundWater() -- queue the patch's water mesh with the water renderer: type 4 and type 5 meshes into their own lists, type 8 together with the patch bounding box, anything else into the general list
// Leaf: ?RenderForegroundWater@CEngineLandscapePatch@@QAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BF44A0, 208 bytes.
// Callees: the water renderer (global 0x01436E54) lists: vector<CWaterPatchMesh*>::push_back(const T&) 0x00BF5EA0 (out of
//   line) and its _M_insert_overflow 0x00BF5DB0, vector<pair<C3DBoundingBox, CWaterPatchMesh*> >::push_back(const T&) 0x00BF5FE0 (manifest label
//   "CScriptModuleTransitionBetweenPoints::OnInitLeaf" is propagated).
// Layout (Ego_r.pdb CEngineLandscapePatch, retail agrees): WaterPatch +0x14, BoundingBox +0x20 (C3DBoundingBox, 24 bytes);
//   CWaterPatchMesh type at +0x1c. The water renderer's lists (descriptive names, STLport 12-byte vectors): +0x1fc general,
//   +0x220 boxed (type 8), +0x244 type 4, +0x250 type 5.
// Shape: an if chain on the type; the shared push_back is expanded at its first two calls (types 4 and 5, cross-jumped into one
//   tail) and called for the last two (0x00BF5FE0 and 0x00BF5EA0); the water pointer is a named local (its address is the push_back
//   argument); the type-8 record {box, mesh} is built in the frame and passed by reference.
// Flags: /d2inlT100
// Inline-budget: /d2inlT100 -- the unit's inline threshold (T95..T110 all give retail's 208 bytes; default 191, T90 176, T120 182): with it the
//   plain push_back is expanded for types 4 and 5 and called for the last two, without forced expansion or inline_depth.
#include "fable_compiler.h"
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26   // the growth 0x00BF5EE0 calls 0x00BF5B50 / 0x00BF5BB0 (__fastcall)
#define FABLE_RETAIL_GROUP_REMAP_PASS29
#include "stlport/fable_containers.h"

class CWaterPatchMesh { public:
    unsigned char _pad[0x1c];
    long          Type;                                // +0x1c
};


#include "engine/C3DVector.h"
class C3DBoundingBox { public: C3DVector Min, Max; };

// Element of the boxed list (0x00BF5EE0, 0x00BF5B50 and 0x00BF5BB0 carry the same type), 28 bytes.
typedef std::pair<C3DBoundingBox, CWaterPatchMesh*> CBoxedWaterPatch;

class CEngineWaterRenderer { public:
    unsigned char                  _pad000[0x1fc];
    std::vector<CWaterPatchMesh*> GeneralPatches;    // +0x1fc
    unsigned char                  _pad208[0x220 - 0x208];
    std::vector<CBoxedWaterPatch>  BoxedPatches;       // +0x220
    unsigned char                  _pad22c[0x244 - 0x22c];
    std::vector<CWaterPatchMesh*> Type4Patches;      // +0x244
    std::vector<CWaterPatchMesh*> Type5Patches;      // +0x250
};
namespace NEngineInternal { extern CEngineWaterRenderer* GPWaterRenderer; }   // 0x01436E54

class CEngineLandscapePatch { public:
    void*            __vftable;                        // +0x00
    void*            Map;                              // +0x04
    void*            LayerMeshList;                    // +0x08
    unsigned short*  FastAccessTextureIDs;             // +0x0c
    unsigned short   FastAccessTextureIDCount;         // +0x10
    CWaterPatchMesh* WaterPatch;                       // +0x14
    long             FilePos;                          // +0x18
    long             FileDataSize;                     // +0x1c
    C3DBoundingBox   BoundingBox;                      // +0x20
    void RenderForegroundWater();
};

void CEngineLandscapePatch::RenderForegroundWater()
{
    if (!WaterPatch)
        return;
    CWaterPatchMesh* water = WaterPatch;
    long type = water->Type;
    if (type == 4)
        NEngineInternal::GPWaterRenderer->Type4Patches.push_back(water);
    else if (type == 5)
        NEngineInternal::GPWaterRenderer->Type5Patches.push_back(water);
    else if (type == 8)
        NEngineInternal::GPWaterRenderer->BoxedPatches.push_back(CBoxedWaterPatch(BoundingBox, water));
    else
        NEngineInternal::GPWaterRenderer->GeneralPatches.push_back(water);
}
