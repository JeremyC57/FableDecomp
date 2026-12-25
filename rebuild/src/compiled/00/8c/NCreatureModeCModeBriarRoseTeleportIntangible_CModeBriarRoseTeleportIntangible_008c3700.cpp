// NCreatureMode::CModeBriarRoseTeleportIntangible::CModeBriarRoseTeleportIntangible(CThing&, CThingCreatureBase&) -- mode ctor: filter at +0x68, intelligent pointer to the target creature at +0x78
// Leaf: ??0CModeBriarRoseTeleportIntangible@NCreatureMode@@QAE@AAVCThing@@AAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008C3700, 144 bytes (padding included).
// Naming (PLAN7 Q2, 2026-12-18): the self is now the PDB reference form ??0CModeBriarRoseTeleportIntangible@NCreatureMode@@QAE@AAVCThing@@AAVCThingCreatureBase@@@Z
//   (Ego_r + FableWin; was the pointer form ...@@QAE@PAVCThing@@PAVCThingCreatureBase@@@Z). Signature only: the bytes are the same.
// Shape: base mode ctor @ 0x00861E00, vtable 0x0128026C (rtti NCreatureMode::CModeBriarRoseTeleportIntangible),
// CAnimFilterOfGroup at +0x68 from the literal @ 0x0128029C (inline ctor: default string 0x0099E4B0,
// assign 0x0099EFB0, CRC 0x004014A0; temporary freed by 0x0099EAE0), then the
// CIntelligentPointer<CThingCreatureBase> member at +0x78: the out-of-line CBaseIntelligentPointer
// ctor (0x00A01B10), the template's vtable (0x0123E7D8) and SetPItem(target) (0x00A01B90) from
// its inline one-argument ctor; CRC arguments via the GetPString/GetLength accessors (same model as the landed CThingGameObject::OnCreate 0x00838A40).
// Class (account C, 2026-12-24): the shared engine/NCreatureMode_CModeBriarRoseTeleportIntangible.h in place of the local copies; the class table 0x0128026c has retail's 12 slots.
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_NCREATUREMODE_CMODEBRIARROSETELEPORTINTANGIBLE_VTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "stlport/fable_containers.h"
#include "engine/CThingCreatureBase.h"
#include "engine/NCreatureMode_CModeBriarRoseTeleportIntangible.h"
namespace NCreatureMode {
CModeBriarRoseTeleportIntangible::CModeBriarRoseTeleportIntangible(CThing& thing, CThingCreatureBase& target)
    : CModeStandBase(thing), AnimFilter("INTANGIBLE"), PTarget(&target)
{
}
}
