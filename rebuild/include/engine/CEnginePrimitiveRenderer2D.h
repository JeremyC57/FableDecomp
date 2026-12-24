#ifndef FABLE_ENGINE_CENGINEPRIMITIVERENDERER2D_H
#define FABLE_ENGINE_CENGINEPRIMITIVERENDERER2D_H
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER2D
// Retail branch (chunk 731, 2026-11-03): RTTI .?AVCEnginePrimitiveRenderer2D@@ (vtable 0x012A2308) : CEngineComponent (+0x0); sizeof 0x374 from
// CEngine::Initialise 0x00B26360 (`new` of 0x374 bytes before the constructor call). Constructor ??0CEnginePrimitiveRenderer2D@@QAE@XZ 0x00B4AC10 and
// the PeekSceneFilterFlags override (?PeekSceneFilterFlags@CEnginePrimitiveRenderer2D@@UBEKXZ): Ego_r.pdb / FableWin.pdb. Own members are
// not modelled yet (one opaque block; the generated Ego_r model below lists their names).
#ifndef FABLE_RETAIL_CENGINECOMPONENT
#define FABLE_RETAIL_CENGINECOMPONENT
#endif
#include "rebuild_abi.h"
#include "engine/CEngineComponent.h"
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER2D_LAYER2DTOZ
#include "fable_compiler.h"
#endif
class CEngineInit;
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER2D_MEMBERS
#include "engine/CArray.h"
#include "engine/CCountedPointer.h"
#include "engine/CRGBFloatColour.h"
#include "engine/C3DVector.h"
class CEnginePrimitiveManager;
class CEnginePrimitiveManager2DStaticMeshes;
class CEnginePrimitiveManager2DAnimatedMeshes;
class CEnginePrimitiveManager2DSprites;
class CEnginePrimitive2DViewportManager;
class CEnginePrimitiveManager2DParticleGroup;
class CEngineInternalPrimitiveBase;
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER2D_LAYER2DTODISTANCE
#ifdef _MSC_VER
enum EEngine2DLayer;
#else
enum EEngine2DLayer { };
#endif
#endif
class CEnginePrimitiveRenderer2D : public CEngineComponent {
public:
    CEnginePrimitiveRenderer2D();              // 0x00B4AC10 ??0CEnginePrimitiveRenderer2D@@QAE@XZ
    virtual unsigned long PeekSceneFilterFlags() const;
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER2D_RENDER_PASS23
    // Both PDBs and native component slot5,00b4a700.
    virtual void Render(const class CEngineComponentRenderParams&);
    virtual ~CEnginePrimitiveRenderer2D();
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER2D_LAYER2DTODISTANCE
    // Opt-in (chunk 1020, row 0x00BCF4F0): Ego_r.pdb / FableWin.pdb ?Layer2DToDistance@CEnginePrimitiveRenderer2D@@QAEMW4EEngine2DLayer@@@Z,
    // out of line in retail at 0x00B4A6B0 (called on the renderer pointer 0x01436E7C). Declaration only.
    float Layer2DToDistance(EEngine2DLayer layer);                       // 0x00B4A6B0
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER2D_LAYER2DTOZ
    // Nested opt-in (wfE5, rows 0x00BB0970 / 0x00BAFA00; needs _LAYER2DTODISTANCE): Ego_r.pdb / FableWin.pdb
    // ?Layer2DToSortDistance@CEnginePrimitiveRenderer2D@@QAEMW4EEngine2DLayer@@@Z (out of line, 0x00B4A6A0, reloc_bindings) and
    // ?Layer2DDistanceToZ@CEnginePrimitiveRenderer2D@@QAEMM@Z (out of line, 0x00B4A6C0: Ego_r 009eb0e0 / FableWin 02d9dc20), with the FableWin.pdb
    // inline ?Layer2DToZ@CEnginePrimitiveRenderer2D@@QAEMW4EEngine2DLayer@@@Z (listed after RenderClockPrim; retail calls 0x00B4A6B0 then
    // 0x00B4A6C0 in place, 0x00BB134F / 0x00BB135A) and, with _MEMBERS, ?GetEnable2DLayer@CEnginePrimitiveRenderer2D@@QAE_NW4EEngine2DLayer@@@Z
    // (inline: `mov cl,[layer + renderer + 0x320]`, 0x00BB0A52).
    float Layer2DToSortDistance(EEngine2DLayer layer);                   // 0x00B4A6A0
    float Layer2DDistanceToZ(float distance);                            // 0x00B4A6C0
    FABLE_FORCEINLINE float Layer2DToZ(EEngine2DLayer layer) { return Layer2DDistanceToZ(Layer2DToDistance(layer)); }
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER2D_MEMBERS
    bool GetEnable2DLayer(EEngine2DLayer layer) { return Enable2DLayer[layer]; }
#endif
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER2D_MEMBERS
    // Opt-in (wf21, row 0x00B4AC10 the constructor): the Ego_r.pdb members at their retail offsets (CArray 0xc bytes in retail).
private:
    void AddPrimitiveManager(const CCountedPointer<CEnginePrimitiveManager>& manager);   // 0x00B4ABB0 ?AddPrimitiveManager@CEnginePrimitiveRenderer2D@@AAEXABV?$CCountedPointer@VCEnginePrimitiveManager@@@@@Z
public:
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER2D_RENDER_PASS23
private:
#endif
    CArray<CCountedPointer<CEnginePrimitiveManager> >        PrimitiveManagers;        // +0x0c
    CCountedPointer<CEnginePrimitiveManager2DStaticMeshes>   StaticMesh2DManager;      // +0x18
    CCountedPointer<CEnginePrimitiveManager2DAnimatedMeshes> AnimatedMesh2DManager;    // +0x20
    CCountedPointer<CEnginePrimitiveManager2DSprites>        Sprite2DManager;          // +0x28
    CCountedPointer<CEnginePrimitive2DViewportManager>       Viewport2DManager;        // +0x30
    CCountedPointer<CEnginePrimitiveManager2DParticleGroup>  Particle2DManager;        // +0x38
    CEngineInternalPrimitiveBase*                            First2DPrim;              // +0x40
    CEngineInternalPrimitiveBase*                            First2DDisplacementPrim;  // +0x44
    float                                                    FOV2D;                    // +0x48
    CRGBFloatColour                                          AmbientLightColour;       // +0x4c
    CRGBFloatColour                                          DiffuseLightColour;       // +0x5c
    CRGBFloatColour                                          BackLightColour;          // +0x6c
    C3DVector                                                LightVector;              // +0x7c
    float                                                    Layer2DDistances[83];     // +0x88
    float                                                    Layer2DSortDistances[83]; // +0x1d4
    bool                                                     Enable2DLayer[83];        // +0x320
#else
private:
    unsigned char _pad_0xc[0x368];              // +0xc members not modelled yet (Ego_r.pdb names; retail STLport sizes)
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER2D_RTTI_DECLS
    // Opt-in (NF324, 2026-11-24): declarations only, no layout change. Each member below is the one the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names at its address, in the PDB spelling (access, const, types); each overrides a virtual
    // its base chain declares (clang override probe, made-up-name control fails): no new slot.
    // 0x00B4A5D0: ?FrameStart@CEnginePrimitiveRenderer2D@@UAEXABVCEngineComponentParams@@@Z (Ego_r.pdb + FableWin.pdb)
public:
    virtual void FrameStart(const class CEngineComponentParams&);
    // 0x00B4A5E0: ?FrameEnd@CEnginePrimitiveRenderer2D@@UAEXABVCEngineComponentParams@@@Z (Ego_r.pdb + FableWin.pdb)
    virtual void FrameEnd(const class CEngineComponentParams&);
private:
#endif
#ifdef FABLE_RETAIL_CENGINEPRIMITIVERENDERER2D_CONSOLENAME_DECL
    // Opt-in (C_OWNNAMES_1, row 0x00B4AC10; off by default): declaration only. With the two switches above and _RENDER_PASS23 the class table 0x012A2308 has retail's function in every
    // slot. 0x00B4B6F0: ?GetConsoleEnableFunctionName@CEnginePrimitiveRenderer2D@@UAE?AVCCharString@@XZ, slot 9; overrides CEngineComponent's, no new slot.
public:
    virtual CCharString GetConsoleEnableFunctionName();
private:
#endif
};
FABLE_STATIC_ASSERT_AT(69, sizeof(CEnginePrimitiveRenderer2D) == 0x374);
#else // generated flattened Ego_r layout (the landed default, unchanged)
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CEnginePrimitiveRenderer2D = 0x378.
// Container layout: retail STLport 4.6 (list 4, vector/map/set/string/CArray 0xc, deque 0x28, CVectorMap 0x10, bases from Fable.exe RTTI): sizeof CEnginePrimitiveRenderer2D = 0x374.
// Retail evidence: 0 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

class CCPPointerInfo;
class CEngineInternalPrimitiveBase;
class CEnginePrimitive2DViewportManager;
class CEnginePrimitiveManager2DAnimatedMeshes;
class CEnginePrimitiveManager2DParticleGroup;
class CEnginePrimitiveManager2DSprites;
class CEnginePrimitiveManager2DStaticMeshes;

#pragma pack(push, 1)
class CEnginePrimitiveRenderer2D {
public:
    void*                                    __vftable;      // +0x00 vptr, or first dword of a flattened base subobject
    unsigned char                            _pad_0x04[0x4]; // +0x04
    unsigned char                            _pad_0x08[0x4]; // +0x08
    unsigned char                            PrimitiveManagers[0xc];  // +0x0c CArray<CCountedPointer<CEnginePrimitiveManager>_>
    CEnginePrimitiveManager2DStaticMeshes*   StaticMesh2DManager_Data; // +0x18 CCountedPointer<CEnginePrimitiveManager2DStaticMeshes>::Data
    CCPPointerInfo*                          StaticMesh2DManager_Info; // +0x1c CCountedPointer<CEnginePrimitiveManager2DStaticMeshes>::Info
    CEnginePrimitiveManager2DAnimatedMeshes* AnimatedMesh2DManager_Data; // +0x20 CCountedPointer<CEnginePrimitiveManager2DAnimatedMeshes>::Data
    CCPPointerInfo*                          AnimatedMesh2DManager_Info; // +0x24 CCountedPointer<CEnginePrimitiveManager2DAnimatedMeshes>::Info
    CEnginePrimitiveManager2DSprites*        Sprite2DManager_Data; // +0x28 CCountedPointer<CEnginePrimitiveManager2DSprites>::Data
    CCPPointerInfo*                          Sprite2DManager_Info; // +0x2c CCountedPointer<CEnginePrimitiveManager2DSprites>::Info
    CEnginePrimitive2DViewportManager*       Viewport2DManager_Data; // +0x30 CCountedPointer<CEnginePrimitive2DViewportManager>::Data
    CCPPointerInfo*                          Viewport2DManager_Info; // +0x34 CCountedPointer<CEnginePrimitive2DViewportManager>::Info
    CEnginePrimitiveManager2DParticleGroup*  Particle2DManager_Data; // +0x38 CCountedPointer<CEnginePrimitiveManager2DParticleGroup>::Data
    CCPPointerInfo*                          Particle2DManager_Info; // +0x3c CCountedPointer<CEnginePrimitiveManager2DParticleGroup>::Info
    CEngineInternalPrimitiveBase*            First2DPrim;    // +0x40
    CEngineInternalPrimitiveBase*            First2DDisplacementPrim; // +0x44
    float                                    FOV2D;          // +0x48
    float                                    AmbientLightColour_R; // +0x4c CRGBFloatColour::R
    float                                    AmbientLightColour_G; // +0x50 CRGBFloatColour::G
    float                                    AmbientLightColour_B; // +0x54 CRGBFloatColour::B
    float                                    AmbientLightColour_A; // +0x58 CRGBFloatColour::A
    float                                    DiffuseLightColour_R; // +0x5c CRGBFloatColour::R
    float                                    DiffuseLightColour_G; // +0x60 CRGBFloatColour::G
    float                                    DiffuseLightColour_B; // +0x64 CRGBFloatColour::B
    float                                    DiffuseLightColour_A; // +0x68 CRGBFloatColour::A
    float                                    BackLightColour_R; // +0x6c CRGBFloatColour::R
    float                                    BackLightColour_G; // +0x70 CRGBFloatColour::G
    float                                    BackLightColour_B; // +0x74 CRGBFloatColour::B
    float                                    BackLightColour_A; // +0x78 CRGBFloatColour::A
    float                                    LightVector_X;  // +0x7c C3DVector::X
    float                                    LightVector_Y;  // +0x80 C3DVector::Y
    float                                    LightVector_Z;  // +0x84 C3DVector::Z
    float                                    Layer2DDistances[83]; // +0x88
    float                                    Layer2DSortDistances[83]; // +0x1d4
    bool                                     Enable2DLayer[83]; // +0x320
    unsigned char                            _pad_0x373[0x1]; // +0x373
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(130, sizeof(CEnginePrimitiveRenderer2D) == 0x374);
FABLE_STATIC_ASSERT_AT(131, offsetof(CEnginePrimitiveRenderer2D, __vftable) == 0x0);
FABLE_STATIC_ASSERT_AT(132, offsetof(CEnginePrimitiveRenderer2D, PrimitiveManagers) == 0xc);
FABLE_STATIC_ASSERT_AT(133, offsetof(CEnginePrimitiveRenderer2D, StaticMesh2DManager_Data) == 0x18);
FABLE_STATIC_ASSERT_AT(134, offsetof(CEnginePrimitiveRenderer2D, StaticMesh2DManager_Info) == 0x1c);
FABLE_STATIC_ASSERT_AT(135, offsetof(CEnginePrimitiveRenderer2D, AnimatedMesh2DManager_Data) == 0x20);
FABLE_STATIC_ASSERT_AT(136, offsetof(CEnginePrimitiveRenderer2D, AnimatedMesh2DManager_Info) == 0x24);
FABLE_STATIC_ASSERT_AT(137, offsetof(CEnginePrimitiveRenderer2D, Sprite2DManager_Data) == 0x28);
FABLE_STATIC_ASSERT_AT(138, offsetof(CEnginePrimitiveRenderer2D, Sprite2DManager_Info) == 0x2c);
FABLE_STATIC_ASSERT_AT(139, offsetof(CEnginePrimitiveRenderer2D, Viewport2DManager_Data) == 0x30);
FABLE_STATIC_ASSERT_AT(140, offsetof(CEnginePrimitiveRenderer2D, Viewport2DManager_Info) == 0x34);
FABLE_STATIC_ASSERT_AT(141, offsetof(CEnginePrimitiveRenderer2D, Particle2DManager_Data) == 0x38);
FABLE_STATIC_ASSERT_AT(142, offsetof(CEnginePrimitiveRenderer2D, Particle2DManager_Info) == 0x3c);
FABLE_STATIC_ASSERT_AT(143, offsetof(CEnginePrimitiveRenderer2D, First2DPrim) == 0x40);
FABLE_STATIC_ASSERT_AT(144, offsetof(CEnginePrimitiveRenderer2D, First2DDisplacementPrim) == 0x44);
FABLE_STATIC_ASSERT_AT(145, offsetof(CEnginePrimitiveRenderer2D, FOV2D) == 0x48);
FABLE_STATIC_ASSERT_AT(146, offsetof(CEnginePrimitiveRenderer2D, AmbientLightColour_R) == 0x4c);
FABLE_STATIC_ASSERT_AT(147, offsetof(CEnginePrimitiveRenderer2D, AmbientLightColour_G) == 0x50);
FABLE_STATIC_ASSERT_AT(148, offsetof(CEnginePrimitiveRenderer2D, AmbientLightColour_B) == 0x54);
FABLE_STATIC_ASSERT_AT(149, offsetof(CEnginePrimitiveRenderer2D, AmbientLightColour_A) == 0x58);
FABLE_STATIC_ASSERT_AT(150, offsetof(CEnginePrimitiveRenderer2D, DiffuseLightColour_R) == 0x5c);
FABLE_STATIC_ASSERT_AT(151, offsetof(CEnginePrimitiveRenderer2D, DiffuseLightColour_G) == 0x60);
FABLE_STATIC_ASSERT_AT(152, offsetof(CEnginePrimitiveRenderer2D, DiffuseLightColour_B) == 0x64);
FABLE_STATIC_ASSERT_AT(153, offsetof(CEnginePrimitiveRenderer2D, DiffuseLightColour_A) == 0x68);
FABLE_STATIC_ASSERT_AT(154, offsetof(CEnginePrimitiveRenderer2D, BackLightColour_R) == 0x6c);
FABLE_STATIC_ASSERT_AT(155, offsetof(CEnginePrimitiveRenderer2D, BackLightColour_G) == 0x70);
FABLE_STATIC_ASSERT_AT(156, offsetof(CEnginePrimitiveRenderer2D, BackLightColour_B) == 0x74);
FABLE_STATIC_ASSERT_AT(157, offsetof(CEnginePrimitiveRenderer2D, BackLightColour_A) == 0x78);
FABLE_STATIC_ASSERT_AT(158, offsetof(CEnginePrimitiveRenderer2D, LightVector_X) == 0x7c);
FABLE_STATIC_ASSERT_AT(159, offsetof(CEnginePrimitiveRenderer2D, LightVector_Y) == 0x80);
FABLE_STATIC_ASSERT_AT(160, offsetof(CEnginePrimitiveRenderer2D, LightVector_Z) == 0x84);
FABLE_STATIC_ASSERT_AT(161, offsetof(CEnginePrimitiveRenderer2D, Layer2DDistances) == 0x88);
FABLE_STATIC_ASSERT_AT(162, offsetof(CEnginePrimitiveRenderer2D, Layer2DSortDistances) == 0x1d4);
FABLE_STATIC_ASSERT_AT(163, offsetof(CEnginePrimitiveRenderer2D, Enable2DLayer) == 0x320);

#endif // FABLE_RETAIL_CENGINEPRIMITIVERENDERER2D
#endif // FABLE_ENGINE_CENGINEPRIMITIVERENDERER2D_H
