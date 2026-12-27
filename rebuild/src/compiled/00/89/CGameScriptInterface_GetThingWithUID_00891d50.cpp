// CGameScriptInterface::GetThingWithUID(unsigned __int64) const -- the script object of the thing with this number, or a script object without a thing
// Leaf: ?GetThingWithUID@CGameScriptInterface@@UBE?AVCScriptThing@@_K@Z
// Callees: slot 3 of CWorld (GetThingManager), CThingManager::GetPThingWithUID 0x0051ED80, CThing::GetScriptThing 0x004C7E50; the default constructor of
//   CScriptThing (0x006E7B40) is expanded.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CThing.h"
#include "engine/CThingManager.h"
#include "engine/CWorld.h"
#include "engine/CGameScriptInterface.h"
inline CScriptThing::CScriptThing() { }

CScriptThing CGameScriptInterface::GetThingWithUID(unsigned __int64 uid) const
{
    CThing* thing = World->GetThingManager().GetPThingWithUID(uid);
    if (thing)
        return thing->GetScriptThing();
    return CScriptThing();
}
