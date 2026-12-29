// CEnginePrimitiveRenderer2D::CEnginePrimitiveRenderer2D() -- build the 2D primitive renderer: CEngineComponent base, empty
//   PrimitiveManagers array and counted pointers, the five 2D primitive managers created over the function-static empty scene list
//   `empty_scene` and registered through AddPrimitiveManager, FOV2D from the engine def (FOV_2D degrees -> radians, pi/4 when not
//   positive), the light vector (normalised (1,1,1)), ambient/diffuse/back light colours and the 83-entry 2D layer distance table.
// Leaf: ??0CEnginePrimitiveRenderer2D@@QAE@XZ
// P5C_RD_1 (PLAN5 ruling 2): 0x0128F608 / 0x01238E00 are the compiler literals __real@40c90fdb / __real@3b360b61.
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B4AC10, 826 bytes (body), thiscall, plain `ret`, no EH frame.
// Identity: Ego_r.pdb 0x009EB690 / FableWin.pdb ??0CEnginePrimitiveRenderer2D@@QAE@XZ; vtable 0x012A2308.
// Callees: CEngineComponent::CEngineComponent 0x00B59710; operator new 0x00BFEA1A / delete 0x00BFE9BC; atexit 0x004012BC (empty_scene
//   dtor 0x0122AD60); CEnginePrimitiveManager2DStaticMeshes ctor 0x00BA1AC0, CEnginePrimitiveManager2DAnimatedMeshes 0x00BD1F30,
//   CEnginePrimitiveManager2DSprites 0x00BAD040, CEnginePrimitiveManagerParticleGroup 0x00BBBF40 (+ inline 2D derived ctor, vtable
//   0x012A22D0), CEnginePrimitive2DViewportManager 0x00BE1E20; CCountedPointer<T>::Reset 0x00B4B360 / 0x00B4B410 / 0x00B4B4C0 /
//   0x00B4B620 / 0x00B4B570; AddPrimitiveManager 0x00B4ABB0; C3DVector::AccurateNormalise 0x00A14440.
// Unit: AddPrimitiveManager 0x00B4ABB0, the destructor of empty_scene 0x0122AD60 and the deleting destructor 0x00B4B720 belong to this file;
//   their rows take it in. The compiler sees the body of AddPrimitiveManager and keeps each converted counted-pointer temporary's Info in a
//   register across the call (dec/jne release).
// Shape: `2pi * (FOV_2D * 1/360)` keeps the FOV_2D load first and both pooled multiplies; the light vector and the three colours are
//   written through references (retail: `lea ecx,[esi+7Ch]` then [ecx]/[ecx+4]/[ecx+8], and the xor of the loop index between
//   the diffuse and back colours).
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER2D
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER2D_MEMBERS
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER2D_RENDER_PASS23   // declares Render (slot 5) and ~CEnginePrimitiveRenderer2D 0x00B4AAA0, which retail calls out of line
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER2D_RTTI_DECLS     // FrameStart, FrameEnd: slots 1 and 2 of the class table 0x012A2308
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER2D_CONSOLENAME_DECL   // GetConsoleEnableFunctionName: slot 9
#define FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CCOUNTEDPOINTER_RESET_CAMERA_DECL
#define FABLE_RETAIL_CENGINEDEF_FOV_2D
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGER2DSPRITES_MANAGER
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGER2DPARTICLEGROUP_MANAGER
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGER2DPARTICLEGROUP_IMPLICIT_DTOR
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGER2DPARTICLEGROUP_GETSUPPORTEDTYPES_DECL
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGER2DPARTICLEGROUP_RENDERPRIMITIVE_DECL
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGER2DPARTICLEGROUP_VIRTUALS
#define FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_IMPLICIT_DTOR
#define FABLE_RETAIL_CENGINEPRIMITIVE2DVIEWPORTMANAGER
#define FABLE_RETAIL_CENGINEPRIMITIVETYPEINFO
#define FABLE_RETAIL_CENGINEPRIMITIVETYPEINFO_REGISTER
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
// The range helpers of vector<CCountedPointer<CEnginePrimitiveManager> > as retail has them: out of line, __fastcall (0x00B384C0, 0x00B38500,
// 0x00B38930). The unit's copy of _M_insert_overflow equals 0x00B38BB0 with them.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#include "engine/CEnginePrimitiveRenderer2D.h"
#include "engine/CEnginePrimitiveManager.h"
#include "engine/CEnginePrimitiveManager2DSprites.h"
#include "engine/CEnginePrimitiveManager2DParticleGroup.h"
#include "engine/CEnginePrimitive2DViewportManager.h"
#include "engine/CEnginePrimitiveTypeInfo.h"
#include "engine/CEngineDef.h"
#include "engine/CEnginePrimitiveManager2DStaticMeshes.h"
#include "engine/CEnginePrimitiveManager2DAnimatedMeshes.h"

namespace NEngineInternal {
extern const CEngineDef* GPEngineDef;                     // 0x01436E20
extern CEnginePrimitiveTypeInfo* GPPrimitiveTypeInfo;     // 0x01436E84
}

// The constants of the unit, in its order (names: Ego_r.pdb and FableWin.pdb, module Engine_Primitive_Renderer_2D.obj; values: Fable.exe;
// formulas: the initializers in FableWin.exe). The last one of the unit, ENGINE_2D_SORT_VALUE 0x012A22C8 (1.0), is not used here.
const float ZBUFFER_PARTITION_2D_START = 0.0f;                                     // 0x012A22AC
const float ZBUFFER_PARTITION_2D_END = 0.1f;                                       // 0x012A22B0
const float ZBUFFER_PARTITION_MAIN_SCENE_START = ZBUFFER_PARTITION_2D_END;         // 0x0139A3AC
const float ZBUFFER_PARTITION_MAIN_SCENE_END = 0.99f;                              // 0x012A22B4
const float ZBUFFER_PARTITION_SKY_START = ZBUFFER_PARTITION_MAIN_SCENE_END;        // 0x0139A3B0
const float ROOT_2 = 1.41421354f;                                                  // 0x012A22B8
const float ONE_ON_ROOT_2 = 1.0f / ROOT_2;                                         // 0x0139A3B4
const float ENGINE_2D_MESH_DIST_PERCENT = 0.9f;                                    // 0x012A22BC
const float ENGINE_2D_NEAR_Z_PLANE = 0.1f;                                         // 0x012A22C0
const float ENGINE_2D_FAR_Z_PLANE = 1.0f;                                          // 0x012A22C4
const float ENGINE_2D_DIST_BETWEEN_PLANES = ENGINE_2D_FAR_Z_PLANE - ENGINE_2D_NEAR_Z_PLANE;                       // 0x0139A3B8
const float ENGINE_2D_MESH_LAYER_SIZE = ENGINE_2D_DIST_BETWEEN_PLANES * ENGINE_2D_MESH_DIST_PERCENT;              // 0x0139A3BC
const float ENGINE_2D_DIST_BETWEEN_LAYERS = (ENGINE_2D_DIST_BETWEEN_PLANES - ENGINE_2D_MESH_LAYER_SIZE) / 82.0f;  // 0x0139A3C0
const float ENGINE_2D_HALF_MESH_LAYER_SIZE = ENGINE_2D_MESH_LAYER_SIZE * 0.5f;                                    // 0x0139A3C4
const float ENGINE_2D_QUARTER_MESH_LAYER_SIZE = ENGINE_2D_MESH_LAYER_SIZE * 0.25f;                                // 0x0139A3C8
const float ENGINE_2D_THREE_QUARTER_MESH_LAYER_SIZE = ENGINE_2D_MESH_LAYER_SIZE * 0.75f;                          // 0x0139A3CC
const float ENGINE_2D_HALF_DIST_BETWEEN_LAYERS = ENGINE_2D_DIST_BETWEEN_LAYERS * 0.5f;                            // 0x0139A3D0

// 0x00B4ABB0, whose row takes in this file.
void CEnginePrimitiveRenderer2D::AddPrimitiveManager(const CCountedPointer<CEnginePrimitiveManager>& manager)
{
    PrimitiveManagers.push_back(manager);
    NEngineInternal::GPPrimitiveTypeInfo->RegisterPrimitiveManager(manager.Get());
}

CEnginePrimitiveRenderer2D::CEnginePrimitiveRenderer2D()
    : First2DPrim(0), First2DDisplacementPrim(0)
{
    static CArray<CEngineScene*> empty_scene;
    StaticMesh2DManager.Reset(new CEnginePrimitiveManager2DStaticMeshes(empty_scene));
    AnimatedMesh2DManager.Reset(new CEnginePrimitiveManager2DAnimatedMeshes(empty_scene));
    Sprite2DManager.Reset(new CEnginePrimitiveManager2DSprites(empty_scene));
    Particle2DManager.Reset(new CEnginePrimitiveManager2DParticleGroup(empty_scene));
    Viewport2DManager.Reset(new CEnginePrimitive2DViewportManager(empty_scene));
    AddPrimitiveManager(StaticMesh2DManager);
    AddPrimitiveManager(AnimatedMesh2DManager);
    AddPrimitiveManager(Sprite2DManager);
    AddPrimitiveManager(Particle2DManager);
    AddPrimitiveManager(Viewport2DManager);
    FOV2D = 6.28318531f * (NEngineInternal::GPEngineDef->FOV_2D * (1.0f / 360.0f));
    if (FOV2D <= ZBUFFER_PARTITION_2D_START)   // Fable.exe reads this constant (0x00B4AE95); FableWin.exe compares with a literal 0.0
        FOV2D = 0.78539819f;
    C3DVector& light = LightVector;
    light.X = 1.0f;
    light.Y = 1.0f;
    light.Z = 1.0f;
    light.AccurateNormalise();
    float depth = ENGINE_2D_NEAR_Z_PLANE;
    CRGBFloatColour& ambient = AmbientLightColour;
    ambient.R = 0.5f;
    ambient.G = 0.5f;
    ambient.B = 0.5f;
    ambient.A = 1.0f;
    CRGBFloatColour& diffuse = DiffuseLightColour;
    diffuse.R = 0.5f;
    diffuse.G = 0.5f;
    diffuse.B = 0.5f;
    diffuse.A = 1.0f;
    CRGBFloatColour& back = BackLightColour;
    back.R = 0.0f;
    back.G = 0.0f;
    back.B = 0.0f;
    back.A = 1.0f;
    for (long i = 0; i < 83; ++i) {
        if (i == 72) {
            Layer2DDistances[i] = depth + ENGINE_2D_HALF_MESH_LAYER_SIZE;
            depth += ENGINE_2D_MESH_LAYER_SIZE;
        } else {
            Layer2DDistances[i] = depth + ENGINE_2D_HALF_DIST_BETWEEN_LAYERS;
            depth += ENGINE_2D_DIST_BETWEEN_LAYERS;
        }
        Enable2DLayer[i] = true;
        Layer2DSortDistances[i] = (float)i;
    }
}