// CTCHeroStats::ResetTrainingStatus() -- restores the hero's training status to the default from the parent thing's CHeroDef sub-definition
// Leaf: ?ResetTrainingStatus@CTCHeroStats@@QAEXXZ
// Tried: (1) this form, pointee Release member + `if (Object) Object->Release()` 70v63; (2) `if (Object && --Object->RefCount == 0)` in the
// destructor: dec folds but Object is re-read after it (70v63); (3) local copy + direct dec: hoisted load lost (73v63); (4) local copy +
// pointee Release: 73v63.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057ADB8, 63 bytes.
// Callees: CDefClassBase::GetSubDef<CHeroDef>(CDefPointer<const CHeroDef>*) const @ 0x00580034 (looks the "CHeroDef"
//          sub-definition up by name, returns bool), CHeroDef virtual slot 1 (+0x04, destroy at count zero).
//
// Shape: a frame-pointer size TU (`push ebp ; mov ebp,esp ... leave`, `and dword ptr [ebp-4],0`: #pragma optimize("y",
// off) + optimize("s", on)). The one-word frame is a default-constructed (null) CDefPointer<const CHeroDef> whose
// address is handed to GetSubDef on the parent thing's base definition (ParentThing +0x70); a missing base definition
// jumps straight to the epilogue (VC knows the def pointer is still null there, so the release is skipped); on success
// TrainingStatus (+0x114) takes CHeroDef::DefaultHeroTrainingStatus (+0x2C); the destructor's null-tested release
// (`test ecx,ecx ; je ; dec [ecx+4] ; jne ; call [vt+4]`) closes the block. Release / destructor are `__forceinline`.
// Layout: retail CTCHeroStats sits 8 bytes below the PDB here: TrainingStatus +0x114 (PDB +0x11C); retail
// CThing::PBaseDef +0x70 (PDB +0x80: the component map, update list and serialisation string are smaller in retail).
// B_STRONG_21 (2026-12-22): the row-local stand-ins the notes above mention are replaced by the shared headers; 0x00580034 is called under the home row's own name. The class is CTCHeroStats, in place of the made-up CTCHeroStats_Retail.
#pragma optimize("s", on)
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
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_CHERODEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CHERODEF_TYPENAME
#define FABLE_RETAIL_CTHING_HASBASEDEF
#define FABLE_RETAIL_CTCHEROSTATS
#define FABLE_RETAIL_CTCHEROSTATS_SERIALISE
#define FABLE_RETAIL_CTCHEROSTATS_PERSONALITY
#define FABLE_RETAIL_CTCHEROSTATS_SELFSTATS
#define FABLE_RETAIL_STLP_VECTOR
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CHeroDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCHeroStats.h"

void CTCHeroStats::ResetTrainingStatus()
{
    CDefPointer<const CHeroDef> heroDef;
    if (ParentThing->HasBaseDef()) {
        if (ParentThing->PeekBaseDef().GetSubDef(&heroDef))
            TrainingStatus = heroDef->DefaultHeroTrainingStatus;
    }
}
