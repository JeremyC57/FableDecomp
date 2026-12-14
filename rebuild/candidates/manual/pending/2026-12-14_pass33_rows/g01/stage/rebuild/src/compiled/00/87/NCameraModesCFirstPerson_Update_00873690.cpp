#define FABLE_RETAIL_CAMERA_FIRST_PERSON_PASS33
// Leaf: ?Update@CFirstPerson@NCameraModes@@UAEXXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_CTHING_IS_THING_ALIVE_PASS30
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_GET_ORIGINAL_CHAIN
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_CROSSWITHUP
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER_INPUT
#define FABLE_RETAIL_NCAMERAMODES_CBASE_SETPOSITION_INLINE
#define FABLE_RETAIL_CGAMECAMERAMANAGER_LOOKAROUND
#define FABLE_RETAIL_CGAMECAMERAMANAGER_GETOBSERVEDTHING
#define FABLE_RETAIL_NCAMERAMODES_CTOOLS_ROLLING_AVERAGE
#include "engine/CThingGameObject.h"
#include "engine/CGameCameraManager.h"
#include "engine/NCameraModes_CFirstPerson.h"
#include "engine/GFSin.h"
#include "engine/GFCos.h"
#include "fable_assert.h"

void NCameraModes::CFirstPerson::Update()
{
    const CThingGameObject* pobs = GetCameraManager().GetObservedThing();
    FABLE_RETAIL_ASSERT(IS_THING_ALIVE(pobs));
    C3DVector constant_offset(0, 0, OffsetHeight);
    const C2DVector& vect = GetLeftStickVector();
    RSVector = GetCamTools().GetRollingAverage(RSVector, vect, 0.5f);
    float phi_atten = 0.025f;
    float thet_atten = 0.01f;
    float d_phi = RSVector.X * phi_atten;
    float d_thet = RSVector.Y * thet_atten;
    Theta += d_thet;
    Phi += d_phi;
    if (Theta < -85.0f/360.0f) Theta = -85.0f/360.0f;
    else if (Theta > 50.0f/360.0f) Theta = 50.0f/360.0f;
    C3DVector perp = PrincipleAxis.CrossWithUp();
    C3DVector outwards = PrincipleAxis * (float)(GFCos(Phi)) + perp * (float)(GFSin(Phi));
    outwards.AccurateNormalise();
    float outwards_mag = CylinderRadius;
    C3DVector final_pos = Base + constant_offset + outwards * outwards_mag;
    SetPosition(final_pos);
    C3DVector new_perp = outwards.CrossWithUp();
    outwards.Rotate(new_perp, Theta);
    outwards.AccurateNormalise();
    SetObservedPos(final_pos + outwards);
}
