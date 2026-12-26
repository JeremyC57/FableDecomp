// CGameScriptThingManager::CGameScriptThingManager() -- an empty script-thing list and the shared null script thing, whose implementation is a fresh empty CGameScriptThing of the current world
// Leaf: ??0CGameScriptThingManager@@QAE@XZ
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00704A80, 175 bytes.
// Callees: malloc @ 0x00BFEA0E (the list's 0x18-byte sentinel), CBaseClass::CBaseClass @ 0x0099A2D0 (NullThing's base),
//   operator new @ 0x00BFEA1A (the 0x48-byte CGameScriptThing and the 12-byte count block),
//   CGameScriptThing::CGameScriptThing(CWorld*) @ 0x008CFF60 (landed), the count block's per-type deleter @ 0x007044B0,
//   CScriptThing's by-value counted-pointer setter @ 0x007046D0 (landed under the propagated label
//   "SetAnimationMemoryPool"; it assigns +4/+8 from the argument then destroys the argument), operator delete @ 0x00BFE9BC.
// Globals: CMainGameComponent::Get() @ 0x013B86A0 (PWorld at +0x24, Ego_r.pdb CMainGameComponent).
// Layout (Ego_r.pdb, 0x18 bytes; retail 0x10): ScriptThings (list<CScriptThingInfo>, the 4-byte retail sentinel) +0x00,
//   NullThing (CScriptThing: vtable 0x01238C8C, PImp Data +4 / Info +8) +0x04.
// Shape: one zero register (esi) serves the list head clear, NullThing's PImp and the counted pointer's null Info;
//   `if (p) Info = new SCountBlock(p); else Info = 0;` (the null arms jump-threaded onto the zero register) keeps the temporary in ebp/esi; the
//   counted pointer is a NAMED local (a temporary would be built straight into the argument slot); its copy constructor
//   builds the by-value argument in the argument area (`sub esp,8 ; mov eax,esp`, add-ref) and the
//   temporary's destructor releases it after the call (`dec [esi] ; jne ; mov ecx,[esi+8] ; call [esi+4] ; delete`).
#include "fable_compiler.h"
#include <stdlib.h>
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
#include "engine/CScriptThing.h"
#define FABLE_RETAIL_CGAMESCRIPTTHING
#define FABLE_RETAIL_CGAMESCRIPTTHING_MANAGER_FRIEND
#include "engine/CGameScriptThing.h"
class CWorld;
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#include "engine/CMainGameComponent.h"

inline CScriptThing::CScriptThing() { }                                  // 0x006E7B40 (inline here)
inline CScriptThing::~CScriptThing() { }

class CGameScriptThingManager {
public:
    class CScriptThingInfo {
    public:
        unsigned __int64              ThingUID;                         // +0x00
        CCountedPointer<CScriptThing> PScriptThing;                     // +0x08
        CScriptThingInfo() { }
    };
    CGameScriptThingManager();
protected:
    std::list<CScriptThingInfo> ScriptThings;                           // +0x00
    CScriptThing                NullThing;                              // +0x04
};

CGameScriptThingManager::CGameScriptThingManager()
{
    CCountedPointer<CScriptThing> imp(new CGameScriptThing(CMainGameComponent::Get()->GetWorld()));
    NullThing.SetImplementation(imp);
}
