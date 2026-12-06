// CThingSwitch::CThingSwitch() -- CThingPhysical(9) out of line, the inline CThingGameObject layer (vftable 0x01244F7C, PThingStandingOn
//   default-constructed at +0xC0), then CThingSwitch's vftable 0x012453FC and its two CCharString members EnvironmentDef (+0xD4) and
//   TriggerableObjectScriptName (+0xE0) constructed (0x0099E4B0)
// Leaf: ??0CThingSwitch@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00529B00, 69 bytes, plain `ret`. Called by CThingSwitch::Alloc / Create.
// Port (agent BEH26, 2026-12-06, landing beh25_uTN ruling 2): the local CCharString / CThing / CThingGameObject / CThingSwitch models ->
//   the shared headers (the 0x00837C70 CThingTrackNode ctor's opt-in set). The base call now binds the PDB spelling at 0x005296B0,
//   ??0CThingPhysical@@QAE@K@Z (Ego_r + FableWin; that address's self), not the local ??0CThing@@QAE@J@Z.
//   ??0CThingSwitch@@QAE@XZ: FableWin.pdb (one PDB set); Ego_r + FableWin type records: user-declared public, engine/CThingSwitch.h _CTOR.
//   The destructor is compiler-generated in both PDBs, so none is declared: the TU's implicit ??_GCThingSwitch stores no vptr, as retail's
//   0x00529BA0 (52 bytes). The new FABLE_RETAIL_CTHINGSWITCH_OVERRIDES declares the vftable's CThingSwitch slot owners, so the emitted
//   ??_7CThingSwitch@@6B@ names retail's slots.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS_CTOR
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_ORIGINAL_SAVE
#define FABLE_RETAIL_CTHING_DTOR
#define FABLE_RETAIL_CTHING_CLASSTYPE_CTOR
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGPHYSICAL_OVERRIDES
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEHELPER
#define FABLE_RETAIL_CTHINGPHYSICAL_HEALTHOVERTIMEEFFECTS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_OVERRIDES
#define FABLE_RETAIL_CTHING_OPERATORDELETE
#define FABLE_RETAIL_CTHINGPHYSICAL_CTOR
#define FABLE_RETAIL_CTHINGGAMEOBJECT_CTOR
#define FABLE_RETAIL_CTHINGSWITCH_CTOR
#define FABLE_RETAIL_CTHINGSWITCH_OVERRIDES
#include "fable_string.h"
#include "engine/CThingSwitch.h"

CThingSwitch::CThingSwitch()
    : CThingGameObject(9)
{
}
