// NScript::CV_StatueMasterScript::CStatueMasterStatue::Main() -- the rotating statue entity script: every frame face the statue along the parent's time-of-day angle and, whenever the position it points at changes, retag its readable text (Bowerstone / Greatwood / nowhere)
// Leaf: ?Main@CStatueMasterStatue@CV_StatueMasterScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00ED41D0, length 505 bytes (padded to 512).
// Callees: CV_StatueMasterScript::GetStatueAngle @ 0x00ED43D0 (float; manifest "CGameCameraManager::HasCameraMode" is
//   propagated) and GetStatuePointingPosition @ 0x00ED4420; IsDone @ 0x00F35B30 (on `this`); `_CIfmod` @ 0x00BFEB28;
//   CCharString() @ 0x0099E4B0, CCharString(const char*, long) @ 0x0099EBF0, ~CCharString @ 0x0099EAE0; CBaseClass::~CBaseClass
//   @ 0x0099A2E0 and operator delete @ 0x00BFE9BC (the inlined ~CScriptThing); the game interface's slots 7
//   NewScriptFrame, 72 GetThingWithScriptName (+0x120), 474 EntitySetFacingAngle (+0x768), 512
//   EntitySetCutsceneBehaviour (+0x800), 714 SetReadableObjectTextTag (+0xb28).
// Constants: 0.5f 0x0122F59C, 1.0 (double) 0x01237F00.
// Layout: the CEntityScriptBase family: Game +4, CScriptThing Me +8, ParentClass +0x14.
// Shape: the altar handle and an unused CCharString are function-scope locals (their destructors are expanded at the
//   loop exit and again at the in-loop `return`); the angle is a named float (stored, reloaded for `(double)` fmod);
//   the position switch lays out case 1, case 3 and the default in retail's order with the `push -1` hoisted. The loop is
//   `for (;;) { if (IsActiveThreadTerminating()) break; ... }` (a `while (!IsActiveThreadTerminating())` swaps eax/ecx in the two inlined ~CScriptThing
//   delete pushes) and the previous position is read before the call and overwritten before the compare.
// Naming wave 35: identity reg 00ed3b7c "StatueMasterStatue" in 00ed3b30; Alloc 00ed40c0; vtable 012f2f28 slot 1; PDB ?Main@CStatueMasterStatue@CV_StatueMasterScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CStatueMasterStatue::Main (wave3/labels_alloc.tsv); PDB ?Main@CStatueMasterStatue@CV_StatueMasterScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CStatueMasterStatue@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own, base CEntityScriptBase made polymorphic); outer stand-in CV_StatueMasterScript moved into NScript); same bytes.
#include <math.h>
#pragma intrinsic(fmod)
namespace NScript { class CPredicateBase; }
class CCharString { public:
    void* PStringData;
    CCharString();                                          // 0x0099E4B0
    CCharString(const char* text, long length = -1);        // 0x0099EBF0
    ~CCharString();                                         // 0x0099EAE0
};
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
struct SScriptThingInfo {                                   // the counted block behind CScriptThing::PImp_Info
    long m_references;                                      // +0
    void (__fastcall* m_pfnDestroy)(void*);                 // +4
    void* m_pObject;                                        // +8
};
#include "engine/fable_slot_types.h"
class CScriptThing : public CBaseClass { public:                               // vtable 0x01238C8C, 12 bytes
    
#define FABLE_SLOT_FIRST 1
#define FABLE_SLOT_LAST 78
#include "engine/CScriptThingSlots.h"
    void* PImp_Data;                                        // +0x04
    SScriptThingInfo* PImp_Info;                            // +0x08
    CScriptThing(const CScriptThing& other);
    ~CScriptThing()
    {
        if (PImp_Info) {
            --PImp_Info->m_references;
            if (PImp_Info->m_references == 0) {
                PImp_Info->m_pfnDestroy(PImp_Info->m_pObject);
                delete PImp_Info;
            }
        }
        PImp_Data = 0;
        PImp_Info = 0;
    }
};
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
namespace NScript {
class CV_StatueMasterScript {
public:
    float GetStatueAngle();                                 // 0x00ED43D0
    long GetStatuePointingPosition();                       // 0x00ED4420
public:
    class CStatueMasterStatue;       // the entity class below (naming wave 35)
};
}
using NScript::CV_StatueMasterScript;
class CEntityScriptBase
{
    virtual ~CEntityScriptBase();   // retail slot 0 (the stand-in is polymorphic, as retail: the vptr moves here)

public:
    bool IsActiveThreadTerminating() const;   // 0x00F35B30
};

namespace NScript {
class CV_StatueMasterScript::CStatueMasterStatue : public CEntityScriptBase {
public:
        CGameScriptInterface*  Game;                            // +0x04
    CScriptThing           Me;                              // +0x08
    CV_StatueMasterScript* ParentClass;                     // +0x14
private:
    virtual void Main();                          // PDB ?Main@CStatueMasterStatue@CV_StatueMasterScript@NScript@@EAEXXZ
};
}

void NScript::CV_StatueMasterScript::CStatueMasterStatue::Main()
{
    Game->EntitySetCutsceneBehaviour(Me, (ECutsceneBehaviour)2);
    CScriptThing altar = Game->GetThingWithScriptName("StatueAltar");
    CCharString text;
    long lastPosition = 0;
    for (;;) {
        if (IsActiveThreadTerminating())
            break;
        float angle = ParentClass->GetStatueAngle() + 0.5f;
        Game->EntitySetFacingAngle(Me, (float)fmod((double)angle, 1.0), true);
        long previous = lastPosition;
        long position = ParentClass->GetStatuePointingPosition();
        lastPosition = position;
        if (position != previous) {
            if (IsActiveThreadTerminating())
                return;
            switch (position) {
            case 1:
                Game->SetReadableObjectTextTag(Me, "TEXT_QST_061_STATUE_BOWERSTONE");
                break;
            case 3:
                Game->SetReadableObjectTextTag(Me, "TEXT_QST_061_STATUE_GREATWOOD");
                break;
            default:
                Game->SetReadableObjectTextTag(Me, "TEXT_QST_061_STATUE_NOWHERE");
                break;
            }
        }
        Game->NewScriptFrame();
    }
}