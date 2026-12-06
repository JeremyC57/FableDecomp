// CThingNoise::Create(long, const C3DVector&, float) -- static factory: allocate a noise thing (`new (false) CThingNoise`, the ctor 0x00838530
//   inlined), construct it at the position (the private CThingNoise::ConstructFromParams 0x00838580, inlined: the current world map's map number
//   at the position, then CThing::ConstructFromParams 0x004CA010 with player 5), give its physics component a CTCParamsPhysicsBase, activate it,
//   then hand the distance to its noise component (interface TCI_NOISE 0x37) when it is above -DELTA_NOTIONAL_ZERO
// Leaf: ?Create@CThingNoise@@SIPAV1@JABVC3DVector@@M@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008385B0, 303 bytes, __fastcall, `ret 4`. Same TU as the ctor 0x00838530, OnCreate 0x00838550,
//   DrawPreparePrimitivesForRendering 0x00838560, WorldUpdate 0x00838570, ConstructFromParams 0x00838580, SetCreator 0x008386E0 and
//   ??_GCThingNoise 0x00838740 (thing_noise).
// Port (agent BEH24, 2026-12-06; T3 nf437): the local CThing / CThingNoise / NFactory008385b0 stand-ins replaced by the shared headers.
//   - The made-up `?global@NFactory008385b0@@3PAUGlobal@1@A` 0x013B8A1C is ?PCurrentThingManager@CThing@@0PAVCThingManager@@A, reached through
//     CThingManager::GetWorldMap() and CWorldMap::GetMapNumberAt (the 0x006A5950 precedent).
//   - The made-up `?Set@Component@NFactory008385b0@@QAEXM@Z` 0x00749800 is ?SetDistanceCanBeHeardFrom@CTCNoise@@QAEXM@Z (Ego_r 0x0075B880 +
//     FableWin 0x025990D0; the Ego_r-to-retail delta 0x12080 equals SetCreator's 0x0075B900 -> 0x00749880), engine/CTCNoise.h opt-in.
//   - The component lookup is CThing::GetTC (FABLE_RETAIL_CTHING_GETTC_EXPANDED, FableWin ??$GetTC@...) with an uninitialised out pointer, as
//     SetCreator 0x008386E0: the miss path calls through the never-written local, homed in the float argument's stack slot.
//   - Shape: the physics component is loaded into a local before the temporary is built (`mov ebx,[esi+60h] ; mov eax,[ebx]` ahead of the
//     CRightHandedSet stores); written as one expression VC7.1 schedules the stores between the two pushes (DIFF at +0x58).
//   - The ctor binds ??0CThing@@IAE@K@Z (protected, Ego_r) through the included ctor row 0x00838530 (Option S, the same retail TU).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_OPERATORNEW
#define FABLE_RETAIL_CTHING_CONSTRUCTFROMPARAMS
#define FABLE_RETAIL_CTHING_MANAGERACCESS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CTHINGMANAGER_WORLDMAP
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_DEFAULT_IDENTITY
#define FABLE_RETAIL_CTCNOISE_SETDISTANCECANBEHEARDFROM
#define FABLE_RETAIL_CTHINGNOISE_CONSTRUCTFROMPARAMS
#define FABLE_RETAIL_CTCSHOTDEFINITIONBASE_COLLISION
#include "../src/compiled/00/83/CThingNoise_CThingNoise_00838530.cpp"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CThingManager.h"
#include "engine/CWorldMap.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCParamsPhysicsBase.h"
#include "engine/CTCNoise.h"

extern const float DELTA_NOTIONAL_ZERO;   // 0x0129BA3C

bool CThingNoise::ConstructFromParams(long defIndex, const C3DVector& position)
{
    return CThing::ConstructFromParams(defIndex, 5, CThing::GetPCurrentThingManager()->GetWorldMap().GetMapNumberAt(position), true);
}

CThingNoise* FABLE_FASTCALL CThingNoise::Create(long defIndex, const C3DVector& position, float distance)
{
    CThingNoise* p_result = 0;
    CThingNoise* p_noise = new (false) CThingNoise;
    if (p_noise && p_noise->ConstructFromParams(defIndex, position)) {
        CTCPhysicsBase* p_physics = p_noise->GetPhysicsTC();
        p_physics->ConstructFromParams(CTCParamsPhysicsBase(position, CRightHandedSet()));
        if (p_noise->DoActivationSequence()) {
            if (-DELTA_NOTIONAL_ZERO < distance) {
                CTCNoise* p_tc;
                p_noise->GetTC(TCI_NOISE, &p_tc);
                p_tc->SetDistanceCanBeHeardFrom(distance);
            }
            p_result = p_noise;
        }
    }
    return p_result;
}
