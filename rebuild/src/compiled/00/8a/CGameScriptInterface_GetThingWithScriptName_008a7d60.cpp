// CGameScriptInterface::GetThingWithScriptName(const CCharString& scriptName) const -- the script thing of the first world thing carrying the script name, or the null script thing when none does
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008A7D60, length 149 bytes (padded to 160).
// Callees: CCharString copy constructor @ 0x0099EC30 (into the dead name argument slot), the world's (+0x20) script-name
//          search @ 0x005ED860 (manifest "GetAllThings<...>" is propagated), CCharString::~CCharString @ 0x0099EAE0,
//          CBaseClass::CBaseClass @ 0x0099A2D0, CThing::GetScriptThing @ 0x004C7E50, free @ 0x00BFEA14 (the vector storage).
// Vtable: CScriptThing 0x01238C8C.
// Shape: the result vector is a 12-byte frame local zeroed from the shared `xor ebx,ebx`; the name is copied into the
// argument's own slot by a `__forceinline` helper taking the CCharString BY VALUE; the null script thing is built
// Leaf: ?GetThingWithScriptName@CGameScriptInterface@@UBE?AVCScriptThing@@ABVCCharString@@@Z
// Port (PLAN3 G04): the world's script-name search is CThingSearchTools::GetAllThings<CThing, std::vector<CThing*>,
//   CThingFilter_HasScriptName> 0x005ED860 (Ego_r.pdb / FableWin.pdb), on the shared header's body with the G03 opt-ins
//   (ALLTHINGSBODY + _EGOD, CTHING_SCANINCLUSION_ISALIVE, CTHING_STATTYPEFLAGS), so this unit's copy is the landed COMDAT; the filter
//   (a CCharString copy) is built in the dead argument slot. Was the made-up CThingScriptNameSearch_Retail::FindThingsWithScriptName
//   with a strong same-TU stand-in body and local CCharString / CThing / CWorld / vector models.
extern "C" void __cdecl free(void* p);                  // 0x00BFEA14
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#include "fable_compiler.h"
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
#include "engine/CCountedPointer.h"                    // CCountedPointer<T> retail model (PImp of CScriptThing)
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CWORLD
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasScriptName.h"
#include "engine/CWorld.h"                             // PThingSearchTools_ptr (scoped_ptr<CThingSearchTools>) +0x20
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#include "engine/CScriptThing.h"
// Retail expands these at this row's sites (the local model had them in class): defined inline after the header.
inline CScriptThing::CScriptThing() {}
inline CScriptThing::~CScriptThing() {}
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
inline CScriptThing& CScriptThing::operator=(const CScriptThing& other) { PImp = other.PImp; return *this; }
#include "engine/CGameScriptInterface.h"               // FABLE_RETAIL_NSCRIPT: World +0x04 and the script slots

CScriptThing CGameScriptInterface::GetThingWithScriptName(const CCharString& scriptName) const
{
    std::vector<CThing*> things;
    World->PThingSearchTools_ptr->GetAllThings<CThing>(CThingFilter_HasScriptName(scriptName), things);
    if (things.empty())
        return CScriptThing();
    return (*things.begin())->GetScriptThing();
}
