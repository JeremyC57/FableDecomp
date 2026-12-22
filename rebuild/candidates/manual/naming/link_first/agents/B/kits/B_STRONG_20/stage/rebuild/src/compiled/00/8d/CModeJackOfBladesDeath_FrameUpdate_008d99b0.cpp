// SW2 sweep (advisor/008d99b0/probe/z3.cpp), on RST2's best.cpp (target as C3DVector(0,0,rise) + StartPos; the copied def; release duplicated by hand on both exits).
// Leaf: ?FrameUpdate@CModeJackOfBladesDeath@NCreatureMode@@UAEXXZ
// NCreatureMode::CModeJackOfBladesDeath::FrameUpdate() -- Jack of Blades' death rise: freeze the body's physics, lift it from the start position towards start + rise height over the death duration, and when the time is up remove the death mode (0x35)
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Naming wave 18: the global stand-in g_GameFramesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008D99B0, length 326 bytes (padded to 336), `ret`.
// Callees: CDefClassBase::GetSubDef<T>(T**) @ 0x008C33E0 (on the creature's def +0x70; manifest instantiation name
//   "CAICreatureWillPowerIndicatorDef" is a byte twin), the physics object's (+0x60) virtual slots 38 (+0x98, enable) and 30 (+0x78,
//   SetPosition), __ftol2 @ 0x00BFEA70, CVectorMap::LowerBound @ 0x0040F020 (inlined GetInterface, CTCCreatureModeManager 0x31),
//   CTCCreatureModeManager::RemoveMode @ 0x0073ABA0, the sub-def's virtual slot 1 (destroy on the last release).
// Globals: game frames per second (long) @ 0x01375550.
// Layout: PDB CModeJackOfBladesDeath (0x84) = retail: CModeStandBase 0x68, StartPos +0x74, Timer +0x80; the death sub-def's
//   duration (seconds) +0x60 and rise height +0x64.
// Shape: as the landed CAIStateGroup_JackOfBladesStage1::HasHitsCausedRush 0x00972340: the sub-def pointer is a zero-initialised
//   local filled by GetSubDef(&def) and released by hand (no null test) on both exits; the position is the lerp
//   (target - start) * t + start with t = Timer / (long)(fps * duration); the mode manager pointer is zero-initialised and the
//   GetInterface result is not tested.
// B_STRONG_20 (2026-12-22): the row-local stand-ins the notes above mention are replaced by the shared headers; 0x008C33E0 is called under the home row's own name.
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CJACKOFBLADESBATTLEDEF_TYPENAME_PASS26
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CMODEBASE_PARENTTHING
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_C3DVECTOR
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CDefPointer.h"
#include "engine/CJackOfBladesBattleDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/NCreatureMode.h"

namespace NCreatureMode {
class CModeJackOfBladesDeath : public CModeStandBase {
public:
    virtual void FrameUpdate();
private:
    CAnimFilterOfGroup Filter;                       // +0x68
    C3DVector          StartPos;                     // +0x74
    long               Timer;                        // +0x80
};

void CModeJackOfBladesDeath::FrameUpdate()
{
    CDefPointer<const CJackOfBladesBattleDef> def;
    GetParentThing().PeekBaseDef().GetSubDef(&def);
    GetParentThing().GetPhysicsTC()->EnableGravity(false);
    float t = (float)Timer / (long)(CMainGameComponent::GetConstantFPS() * def->DeathScreamTime);
    C3DVector target = StartPos + C3DVector(0.0f, 0.0f, def->DeathHeight);
    C3DVector position = (target - StartPos) * t + StartPos;
    GetParentThing().GetPhysicsTC()->SetPosition(position);
    if (++Timer > CMainGameComponent::GetConstantFPS() * def->DeathScreamTime) {
        CTCCreatureModeManager* modes = 0;
        GetParentThing().GetTC(TCI_ENTITY_MODE_MANAGER, &modes);
        modes->RemoveMode(MODE_JACK_OF_BLADES_DEATH);
        return;
    }
}
}
