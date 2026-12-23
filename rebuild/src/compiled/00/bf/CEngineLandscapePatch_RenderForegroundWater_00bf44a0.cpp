// CEngineLandscapePatch::RenderForegroundWater() -- queue the patch's water mesh with the water renderer: type 4 and type 5 meshes into their own lists, type 8 together with the patch bounding box, anything else into the general list
// Leaf: ?RenderForegroundWater@CEngineLandscapePatch@@QAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BF44A0, 208 bytes.
// Callees: the water renderer (global 0x01436E54) lists: vector<CWaterPatchMesh*>::push_back(const T&) 0x00BF5EA0 (out of
//   line) and its _M_insert_overflow 0x00BF5DB0, vector<SBoxedWaterPatch>::push_back(const T&) 0x00BF5FE0 (manifest label
//   "CScriptModuleTransitionBetweenPoints::OnInitLeaf" is propagated).
// Layout (Ego_r.pdb CEngineLandscapePatch, retail agrees): WaterPatch +0x14, BoundingBox +0x20 (C3DBoundingBox, 24 bytes);
//   CWaterPatchMesh type at +0x1c. The water renderer's lists (descriptive names, STLport 12-byte vectors): +0x1fc general,
//   +0x220 boxed (type 8), +0x244 type 4, +0x250 type 5.
// Shape: a switch on the type; the in-class push_back is expanded at its first two calls (types 4 and 5, cross-jumped into one
//   tail) and called out of line for the default; the water pointer is a named local (its address is the push_back
//   argument); the type-8 record {box, mesh} is built in the frame and passed by reference.
// Inline-budget: retail expands the STLport push_back for types 4 and 5 and calls it (0x00BF5EA0) for the general list. Forced expansion of the
//   shared push_back plus `#pragma inline_depth(0)` round the general call gives that split. Measured (retail 208 bytes):
//     forced expansion and the pragma              208  match
//     forced expansion, no pragma                  196  all three expanded
//     plain push_back, if chain                    223  type 4 expanded, type 5 called
//     plain push_back, switch on the type          184
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_KRAKEN_PUSH_BACK_PASS31   // the shared push_back expanded: retail expands it for types 4 and 5
#include "stlport/fable_containers.h"

class CWaterPatchMesh { public:
    unsigned char _pad[0x1c];
    long          Type;                                // +0x1c
};


#include "engine/C3DVector.h"
class C3DBoundingBox { public: C3DVector Min, Max; };

struct SBoxedWaterPatch {                              // 28 bytes
    C3DBoundingBox   Box;
    CWaterPatchMesh* Mesh;
    FABLE_FORCEINLINE SBoxedWaterPatch(const C3DBoundingBox& box, CWaterPatchMesh* mesh) : Box(box), Mesh(mesh) { }
};
struct CBoxedWaterPatchVector {
    SBoxedWaterPatch* _M_start;
    SBoxedWaterPatch* _M_finish;
    SBoxedWaterPatch* _M_end_of_storage;
    void push_back(const SBoxedWaterPatch& x);         // 0x00BF5FE0
};

class CEngineWaterRenderer { public:
    unsigned char                  _pad000[0x1fc];
    std::vector<CWaterPatchMesh*> GeneralPatches;    // +0x1fc
    unsigned char                  _pad208[0x220 - 0x208];
    CBoxedWaterPatchVector         BoxedPatches;       // +0x220
    unsigned char                  _pad22c[0x244 - 0x22c];
    std::vector<CWaterPatchMesh*> Type4Patches;      // +0x244
    std::vector<CWaterPatchMesh*> Type5Patches;      // +0x250
};
extern CEngineWaterRenderer* g_pEngineWaterRenderer;
void* GrowBoxedStorage_s7(void* vector, unsigned long count);
#pragma auto_inline(off)
__declspec(noinline) void CBoxedWaterPatchVector::push_back(const SBoxedWaterPatch& x)
{
    if (_M_finish != _M_end_of_storage) {
        new (_M_finish) SBoxedWaterPatch(x);
        ++_M_finish;
    } else {
        SBoxedWaterPatch* p = (SBoxedWaterPatch*)GrowBoxedStorage_s7(this, 1);
        if (p)
            new (p) SBoxedWaterPatch(x);
    }
}
#pragma auto_inline(on)
   // 0x01436E54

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
        g_pEngineWaterRenderer->Type4Patches.push_back(water);
    else if (type == 5)
        g_pEngineWaterRenderer->Type5Patches.push_back(water);
    else if (type == 8)
        g_pEngineWaterRenderer->BoxedPatches.push_back(SBoxedWaterPatch(BoundingBox, water));
    else
#pragma inline_depth(0)   // retail calls the third one: 0x00BF5EA0
        g_pEngineWaterRenderer->GeneralPatches.push_back(water);
#pragma inline_depth()
}