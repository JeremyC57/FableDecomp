#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_GROUPED_CROSS_PASS22
// Leaf: ??$GetSubDef@VCShipDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCShipDef@@@@@Z
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CTHING_LOADSINGLE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_VIRTUALS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ISPLACED
#define FABLE_RETAIL_CTHING_DRAWABLE
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CSHIPDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CSHIPDEF_STATGETTYPENAME
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COMPONENT_CTOR
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COPY_FORMAL
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_ROTATE
#define FABLE_RETAIL_PREDICTIVE_RHS_COPY_PASS26
#define FABLE_RETAIL_CGAMETIMEMANAGER
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_MATH_TRIG_TWO_PI
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CShipDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCBob.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CWorld.h"
#include "engine/CGameTimeManager.h"
#include "engine/GFSin.h"
#include "engine/GFCos.h"

void CTCBob::FrameUpdate()
{
    CDefPointer<const CShipDef> ship_def;
    if (!GetParentThing().GetPBaseDef()->GetSubDef(&ship_def))
        return;
    float frame = (float)GetWorld().GetFrame();
    CTCPhysicsBase* phys = GetParentThing().GetPhysicsTC();
    CRightHandedSet rhset(Rhset);
    C3DVector pos(Pos);
    rhset.Rotate(rhset.GetForward(), ship_def->Roll * GFSin(frame / 15.0f / ship_def->WaveLength));
    float phase = frame / 15.0f / ship_def->WaveLength;
    C3DVector right = rhset.GetForward() ^ rhset.GetUp();
    rhset.Rotate(right, ship_def->Pitch * GFCos(phase));
    pos.Z += ship_def->Swell * GFSin(frame / 15.0f / ship_def->WaveLength);
    phys->SetPosition(pos);
    phys->SetRHSet(rhset);
    int current_day = GetWorld().GetGameTimeManager().GetDayCount();
    bool visible = ForceVisible || (current_day - ship_def->SightingOffset) % ship_def->SightingFrequency <= ship_def->DaysVisible;
    GetParentThing().SetAsDrawable(visible);
}