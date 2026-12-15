// CGameScriptInterface::GetRandomThingWithScriptName(const CCharString& scriptName) const -- the script thing of a uniformly random world thing carrying the script name, or the null script thing when none does
// Leaf: ?GetRandomThingWithScriptName@CGameScriptInterface@@UBE?AVCScriptThing@@ABVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008A7E00, 190 bytes. Slot 74 of CGameScriptInterface (engine/CGameScriptInterface.h).
// Identity: Ego_r.pdb / FableWin.pdb ?GetRandomThingWithScriptName@CGameScriptInterface@@UBE?AVCScriptThing@@ABVCCharString@@@Z (was the
//   made-up CGameScriptInterfaceMethods::GetRandomThingWithScriptName returning a local ScriptMethods).
// Callees: CCharString copy ctor 0x0099EC30 (the filter's name) / ~CCharString 0x0099EAE0, CThingSearchTools::GetAllThings<CThing,
//   std::vector<CThing*>, CThingFilter_HasScriptName> 0x005ED860, CBaseClass() 0x0099A2D0 (the null script thing), CWorld::GetWorldSeed
//   0x0049D810, GFROR13 0x00497890 (GFRandom inline, engine/GFRandom.h), CThing::GetScriptThing 0x004C7E50, free 0x00BFEA14.
// Port (PLAN3 G04): the shared headers replace the quarantined CThing donor projection and the local script-thing, string, filter,
//   vector and search models; GetAllThings is the shared header's body with the G03 opt-ins (ALLTHINGSBODY + _EGOD,
//   CTHING_SCANINCLUSION_ISALIVE, CTHING_STATTYPEFLAGS), so this unit's copy is the landed COMDAT.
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
#include "engine/GFRandom.h"
#include "engine/CGameScriptInterface.h"               // FABLE_RETAIL_NSCRIPT: World +0x04 and the script slots

CScriptThing CGameScriptInterface::GetRandomThingWithScriptName(const CCharString& scriptName) const
{
    std::vector<CThing*> things;
    World->PThingSearchTools_ptr->GetAllThings<CThing>(CThingFilter_HasScriptName(scriptName), things);
    if (things.empty())
        return CScriptThing();
    return things[GFRandom(things.size(), World->GetWorldSeed())]->GetScriptThing();
}
