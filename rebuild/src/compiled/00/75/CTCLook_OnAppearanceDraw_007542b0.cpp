#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_FORCEINLINE
#ifndef FABLE_TEST_MODEL_007542B0
// CTCLook::OnAppearanceDraw() -- build and orient the look component's persistent eye graphics.
// Leaf: ?OnAppearanceDraw@CTCLook@@UAE_NAAVCTCGraphicAppearance@NGraphicAppearance@@ABVCGraphicAppearanceDrawInfo@3@@Z
// Retail: 0x007542B0, 2266 bytes, thiscall.
// Flags: /O2 /Oy /W3

#define FABLE_RETAIL_CTCLOOK_EYE_ATTACH_PASS32
#define FABLE_RETAIL_CQUATERNION_PARTICLE_UPDATE
#define FABLE_RETAIL_C3DVECTOR_CLEAR
#define FABLE_RETAIL_CARRYABLE_POSE_PASS29
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMVECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_EYEGRAPHIC_PASS24
#define FABLE_RETAIL_CTHINGPHYSICAL_SCALE_ACCESS_PASS24
#define FABLE_RETAIL_CLOOKDEF
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_NOT_EQUAL
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CMATRIX3X4_SETFROMVECTORANGLE
#define FABLE_RETAIL_CMATRIX3X4_SETFROMVECTORANDANGLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEMESHEFFECT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_DTOR_DIRECT_CLEAR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_FORCEINLINE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_STATIC_FOCAL
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_FLARE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_EYEDRAW_PASS24
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_RANDOMMORPH
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_SETATTACHEDPRIMITIVEGRAPHICS
#define FABLE_RETAIL_NGRAPHICAPPEARANCE_PASS22_PRIMITIVETYPE
#define FABLE_RETAIL_NGRAPHICAPPEARANCE_CPRIMITIVE_EYEDRAW_PASS24
#define FABLE_RETAIL_CENGINEPRIMITIVESTATICMESH_PASS22
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVESTATICMESH_EYEDRAW_PASS24
#define FABLE_RETAIL_CENGINEPRIMITIVEMORPHEDSTATICMESH_EYEDRAW_PASS24
#define FABLE_RETAIL_CENGINEPRIMITIVEATTACHMENTINFO_EYEDRAW_PASS24
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CMatrix3x4.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCLook.h"
#include "engine/CEngineGraphic.h"
#include "engine/NGraphicAppearance_CGraphicAppearanceDrawInfo.h"
#include "engine/CEnginePrimitiveMorphedStaticMesh.h"
#include "engine/CEnginePrimitiveAttachmentInfo.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"

extern const CCharString EYE_LEFT_DUMMY_OBJECT_NAME;
extern const CCharString EYE_RIGHT_DUMMY_OBJECT_NAME;

#include "engine/ThingAlive.h"
using namespace NGraphicAppearance;

#endif
bool CTCLook::OnAppearanceDraw(NGraphicAppearance::CTCGraphicAppearance& tc_appearance, const NGraphicAppearance::CGraphicAppearanceDrawInfo& draw_info)
{
    if (!PDef->DrawEyePrimitives)
        return true;
    // The editor build combines each draw-reason mask with bitwise OR.
    if (!((draw_info.ReasonsForDraw | 8) || (draw_info.ReasonsForDraw | 4) || !LeftEyePrimitive || !RightEyePrimitive || EyeAnglesChanged))
        return true;
    if (IS_THING_ALIVE(PParentCreature)) {
        float interp = draw_info.Interpolate;
        const CEngineGraphic& eye_mesh = PParentCreature->GetEyeGraphic();
        if (eye_mesh.BankIndex) {
            CEnginePrimitiveStaticMesh* peye_prim = 0;
            CEnginePrimitiveStaticMesh eye_prim;
            CEnginePrimitiveMorphedStaticMesh morphed_eye_prim;
            const CPrimitive* head_prim = tc_appearance.GetFirstPrimitiveWithDummyObject(EYE_LEFT_DUMMY_OBJECT_NAME);
            if (head_prim) {
                if (draw_info.TextureMorphsUsed && draw_info.PTextureMorphs) {
                    morphed_eye_prim.TextureMorphs = *draw_info.PTextureMorphs;
                    peye_prim = &morphed_eye_prim;
                } else
                    peye_prim = &eye_prim;
                peye_prim->MeshIndex = eye_mesh.BankIndex;
                peye_prim->Size = eye_mesh.RenderSizeX * PParentCreature->GetScale();
                peye_prim->WorldPos.Clear();
                peye_prim->FadeStart = tc_appearance.GetFadeDistance();
                peye_prim->Lit = true;
                peye_prim->Alpha = tc_appearance.GetAlpha();
                peye_prim->TintColour = tc_appearance.GetTintColour();
                peye_prim->MeshEffect = tc_appearance.GetPMeshEffect();
                peye_prim->ThemeChannelDesc = tc_appearance.PeekLightingChannel();
            }
            if (head_prim) {
                if (!LeftEyePrimitive)
                    LeftEyePrimitive = tc_appearance.AddPersistentPrimitive(CPrimitive(GAPT_STATIC_MESH, eye_mesh.BankIndex));
                CRightHandedSet rhset;
                rhset.Init(C3DVector(0.0f, 0.0f, 1.0f), C3DVector(0.0f, 1.0f, 0.0f));
                CMatrix3x4 eye_transform_xy;
                float rot_angle_xy = EyeAnglesRelToHeadXY;
                eye_transform_xy.SetFromVectorAndAngle(rhset.GetUp(), rot_angle_xy);
                eye_transform_xy.TransformRightHandedSet(rhset);
                CMatrix3x4 eye_transform_yz;
                float rot_angle_yz = EyeAnglesRelToHeadYZ;
                eye_transform_yz.SetFromVectorAndAngle(rhset.GetRight(), rot_angle_yz);
                eye_transform_yz.TransformRightHandedSet(rhset);
                CEnginePrimitiveAttachmentInfo attach_info;
                attach_info.Flags = 4;
                attach_info.ParentDummyName = EYE_LEFT_DUMMY_OBJECT_NAME;
                attach_info.ParentDummyIndex = 0;
                attach_info.ChildDummyName = "";
                attach_info.ChildDummyIndex = 0;
                peye_prim->RightHandedSet = rhset;
                tc_appearance.SetAttachedPrimitiveGraphics(LeftEyePrimitive, *peye_prim, attach_info, head_prim);
            } else
                LeftEyePrimitive = 0;
            head_prim = tc_appearance.GetFirstPrimitiveWithDummyObject(EYE_RIGHT_DUMMY_OBJECT_NAME);
            if (head_prim) {
                if (!RightEyePrimitive)
                    RightEyePrimitive = tc_appearance.AddPersistentPrimitive(CPrimitive(GAPT_STATIC_MESH, eye_mesh.BankIndex));
                CRightHandedSet rhset;
                rhset.Init(C3DVector(0.0f, 0.0f, 1.0f), C3DVector(0.0f, 1.0f, 0.0f));
                CMatrix3x4 eye_transform_xy;
                float rot_angle_xy = EyeAnglesRelToHeadXY;
                eye_transform_xy.SetFromVectorAndAngle(rhset.GetUp(), rot_angle_xy);
                eye_transform_xy.TransformRightHandedSet(rhset);
                CMatrix3x4 eye_transform_yz;
                float rot_angle_yz = EyeAnglesRelToHeadYZ;
                eye_transform_yz.SetFromVectorAndAngle(rhset.GetRight(), rot_angle_yz);
                eye_transform_yz.TransformRightHandedSet(rhset);
                CEnginePrimitiveAttachmentInfo attach_info;
                attach_info.Flags = 4;
                attach_info.ParentDummyName = EYE_RIGHT_DUMMY_OBJECT_NAME;
                attach_info.ParentDummyIndex = 0;
                attach_info.ChildDummyName = "";
                attach_info.ChildDummyIndex = 0;
                peye_prim->RightHandedSet = rhset;
                tc_appearance.SetAttachedPrimitiveGraphics(RightEyePrimitive, *peye_prim, attach_info, head_prim);
            } else
                RightEyePrimitive = 0;
        }
    }
    if (LeftEyePrimitive == 0 && RightEyePrimitive == 0)
        return false;
    return true;
}
#ifndef FABLE_TEST_MODEL_007542B0


#endif
