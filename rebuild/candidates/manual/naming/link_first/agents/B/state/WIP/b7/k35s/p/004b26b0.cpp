// CQuestManager::AttachExistingScriptedEntitiesToScript(CScriptBase&) -- collect every thing that has a script name and hand each one the script binds to it as an activated entity (UID, CScriptThing)
// Leaf: ?AttachExistingScriptedEntitiesToScript@CQuestManager@@QAEXAAVCScriptBase@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Naming (naming wave 23): the search templates call the filter on a reference (`filter(*p)`); CFilter_Bind2/3 hold their filters by pointer (Ego_r.pdb F1/F2/F3) and forward the reference; each CThingFilter_X::operator() takes its PDB `const T&` (DECISIONS_W22_RESOLVED item 2).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004B26B0, length 232 bytes, `ret 4`
// (PDB ?AttachExistingScriptedEntitiesToScript@CQuestManager@@QAEXAAVCScriptBase@@@Z).
// Called when a quest script starts, so that entities already in the world get the same OnActivateEntity treatment
// (landed 0x004AFA60) they would have had if the script had been running when they appeared.
// Callees: malloc 0x00BFEA0E / free 0x00BFEA14 (the STLport list<CThing*> sentinel and nodes),
// CThingSearchTools::GetAllThings<CThing, list<CThing*>, CThingFilter_HasAnyScriptName> 0x004BAA50 (filter
// operator() 0x006A74F0; the manifest names a vector/HasTCOfLeafType twin), the script's name-binding test 0x00CB7D60
// (PDB IsEntityScriptBound), CThing::GetScriptThing 0x004C7E50 (hidden-pointer result), the script's entity
// activation 0x00CB8960 (PDB OnScriptedEntityActivated), operator delete 0x00BFE9BC (the counted block), CBaseClass::
// ~CBaseClass 0x0099A2E0. The callee names follow the landed OnActivateEntity.
// Layout: retail World +0x7c (PDB +0xd8), CWorld::PThingSearchTools +0x20; CThing 64-bit UID +0x18, ScriptName +0x74.
// Shape: the list is a local STLport list (sentinel malloc'd in the inline ctor, cleared node by node and freed in the
// inline dtor); the filter is an empty temporary passed by const reference (its byte sits in the frame word below the
// list); CScriptThing is a named local of the hit block whose inline dtor stores the vtable, releases the counted PImp
// and calls the out-of-line ~CBaseClass.
// Layout (supersedes any local-model note above): engine/CQuestManager.h now has the retail STLport 4.6 offsets, so the data
//   members come from the shared header; the class below keeps only the declarations this body needs.
// Model: the shared engine headers with their opt-ins.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETSCRIPTNAME
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_LOADGAMESTATE
#define FABLE_RETAIL_CQUESTMANAGER_ATTACHENTITIES
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CWORLD
#include "fable_compiler.h"
#include "engine/CBaseClass.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasAnyScriptName.h"
#include "engine/CWorld.h"
#include "engine/CScriptThing.h"
#include "engine/CScriptBase.h"
#include "engine/CQuestManager.h"
inline CScriptThing::~CScriptThing() { }

void CQuestManager::AttachExistingScriptedEntitiesToScript(CScriptBase& script)
{
    std::list<CThing*> things;
    World->GetThingSearchTools().GetAllThings<CThing>(CThingFilter_HasAnyScriptName(), things);
    for (std::list<CThing*>::iterator it = things.begin(); it != things.end(); ++it) {
        CThing* pthing = *it;
        if (script.IsEntityScriptBound(pthing->GetScriptName())) {
            CScriptThing script_thing = pthing->GetScriptThing();
            script.OnScriptedEntityActivated(pthing->GetUniqueID(), script_thing);
        }
    }
}
