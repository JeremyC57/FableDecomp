// CTestTheInventoryScript::TestForLampOff() -- test script thread: wait (frame by frame) while the hero's hand lamp is lit; then show the lamp-off message for 3 seconds, pause 3 seconds and spawn the TestForLampOn thread
// Leaf: ?TestForLampOff@CTestTheInventoryScript@NScript@@QAEXXZ
// Naming wave 29 (family sfbh): engine/CSpawnedFuncBase.h now carries retail's implicit destructor and the real CCharString /
//   CCountedPointer<const NScript::CPredicateBase> members; header contract met here: engine/CCountedPointer.h included before it.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EEED20, 274 bytes (+14 int3), `ret`.
// Callees: CScriptBase::IsActiveThreadTerminating @ 0x00CB7940, operator new @ 0x00BFEA1A, CSpawnedFuncBase::
//   CSpawnedFuncBase(const CCharString&, unsigned long) @ 0x00CDD450, CScriptBase::AddSpawnedFunction(CSpawnedFuncBase*,
//   const CCharString&) @ 0x00CB7E50, CTestTheInventoryScript::TestForLampOn @ 0x00EEEC00 (stored as the thread's
//   member-function pointer), CCharString(const char*, long) @ 0x0099EBF0, ~CCharString @ 0x0099EAE0; CGameScriptInterface
//   slots 7 NewScriptFrame (+0x1c), 185 IsHeroHandLampLit (+0x2e4), 111 ShowOnScreenMessage (+0x1bc), 376 Pause (+0x5e0)
//   (vtable 0x01260F0C).
// Strings: "You've turned the lamp off. I can't describe how happy that makes me." @ 0x012F5A30, "TestForLampOn" @ 0x012F59DC,
//   "" @ 0x0122D70E. CSpawnedFunc<CTestTheInventoryScript> vtable 0x012F59AC.
// Layout: retail CScriptBase 0x40 bytes, GSI +0x40 (the landed CQ_FireHeartScript::CheckCompletion 0x00D3AD60 model).
// Shape: the top-tested lamp wait loop with the termination test inside; the message is an implicit conversion temporary
//   (built before the 3.0f push); the spawned thread is the FireHeart new-expression (its name a conditional temporary
//   guarded by bit 0 of ebx, the empty region name an explicit temporary).
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CSPAWNEDFUNCBASE_PREDICATE_DTOR_DECL_ONLY
#define FABLE_RETAIL_CTESTTHEINVENTORYSCRIPT_LAMP_THREADS
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CSpawnedFunc.h"
#include "engine/CTestTheInventoryScript.h"
using NScript::CTestTheInventoryScript;

void NScript::CTestTheInventoryScript::TestForLampOff()
{
    while (Game->IsHeroHandLampLit()) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    Game->ShowOnScreenMessage("You've turned the lamp off. I can't describe how happy that makes me.", 3.0f);
    Game->Pause(3.0f);
    AddSpawnedFunction(new CSpawnedFunc<CTestTheInventoryScript>("TestForLampOn", 0, this,
                                                                 &CTestTheInventoryScript::TestForLampOn),
                       CCharString("", -1));
}
