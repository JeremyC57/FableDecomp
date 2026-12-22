// CTCNoise::OnCreate() -- copy the owning thing's noise definition into the component, take its hearing distance, and set the lifetime: a timed noise lasts LifeTime seconds (+5 frames), a single-shot one 5 frames
// Leaf: ?OnCreate@CTCNoise@@UAEXXZ
// Naming wave 18: the global stand-in g_FramesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007498E0, length 160 bytes. Vtable slot 4 of CTCNoise (0x01268A74; catalog "vfunc_4",
// the CTCBase OnCreate slot).
// Callees: CTCBase::GetDefinitionManager @ 0x006869D0, CDefinitionManager::GetDef<CThingNoiseDef>(long, CDefPointer*) @ 0x00749AC0
// (catalog <CThingPhysicalSwitchDef> is a byte twin), CDefClassBase::operator= @ 0x00431F10 (catalog "CThingBuildingDef::operator="),
// the CTCBase frame-source accessor @ 0x00686D60 (called for a static frames-per-second read; result unused), __ftol2.
// Globals: frames per second (long) @ 0x01375550; 5.0f @ 0x012462A8.
// Layout: PDB CTCNoise (0x50) = retail: Definition +0x0C (CTCNoiseDef 0x34: CDefClassBase 0x28, Type +0x28, LifeTime +0x2C,
// DistanceCanBeHeardFrom +0x30), LifeTimer +0x40, DistanceCanBeHeardFrom +0x44; CThingNoiseDef Noise +0x70 (PDB +0x74); the thing's
// def index is the word at CThing+0x8C.
// Shape: a zeroed local CDefPointer filled by GetDef, its object taken into a pointer local and released by hand at the end
// (`test ebp ; dec [ebp+4] ; jne`, no clear); the implicit
// CTCNoiseDef operator= (base operator= then the three member copies); `switch` with case 0 / case 1.
// B_SH_ANIMENTRY (2026-12-22): the row-local stand-ins the notes above mention are replaced by the shared headers; 0x00749AC0 is called under the home row's own name.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_HEARING
#define FABLE_RETAIL_CTHINGNOISEDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE_COMPONENT
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CTCNOISEDEF_IMPLICIT_ASSIGN
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCNoiseDef.h"
#include "engine/CThingNoiseDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCNoise.h"

void CTCNoise::OnCreate()
{
    CDefPointer<const CThingNoiseDef> def;
    GetDefinitionManager().GetDef(ParentThing->GetDefGlobalIndex(), &def);
    Definition = def->Noise;
    DistanceCanBeHeardFrom = Definition.DistanceCanBeHeardFrom;
    switch (Definition.Type) {
    case 0:
        LifeTimer = (long)(Definition.LifeTime * (float)PeekComponent().GetConstantFPS() + 5.0f);
        break;
    case 1:
        LifeTimer = 5;
        break;
    }
}
