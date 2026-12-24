// Leaf: ?DoMission@CV_MayorsInvitationScript@NScript@@QAEXXZ
// CV_MayorsInvitationScript::DoMission() -- activate the Expose Mayor quest, wait for BowerstonePosh, make sure Lady Grey exists, lock her front door until the mission succeeds and then unlock it
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EB75F0, 0x2b7 bytes, plain `ret`. PDB ?DoMission@CV_MayorsInvitationScript@NScript@@QAEXXZ.
// Callees: CCharString(const char*, long) 0x0099EBF0, ~CCharString 0x0099EAE0, IsActiveThreadTerminating 0x00CB7940,
//   CBaseClass() 0x0099A2D0, ~CScriptThing 0x004AA840, operator delete 0x00BFE9BC; CScriptThing slot 75 IsAlive (+0x12c),
//   the thing's slot 6 GetPosition (+0x18, zero vector 0x0143E8E0 for a null thing); CGameScriptInterface slots 7
//   NewScriptFrame, 11 IsLevelLoaded, 72 GetThingWithScriptName, 91 CreateCreature, 276 ActivateQuest, 447 SetThingAsUsable.
// Shape: WAIT_UNTIL loops are `while (!x) { frame; if (terminating) return; }`; the door is a default-constructed local
//   (inline CBaseClass + vptr + zeroed counted pointer) that is then assigned (inline counted-pointer assignment).
//   IsAlive on the local keeps its vtable dispatch only through an inline `const CScriptThing&` helper (a direct
//   `lady.IsAlive()` is devirtualised because VC7.1 knows the local's dynamic type).
// Layout (retail = Ego_r.pdb - 0x14): Game +0x40, MissionSucceeded +0x48, MissionFailed +0x49.
// NScript (sweep 3): the script classes live in namespace NScript (Ego_r/FableWin name sets, e.g.
//   ?IsHeroDressedAsLady@CV_BordelloScript@NScript@@QAE_NXZ; every CV_/CQ_ script class is spelled ...@NScript@@ and
//   class-keyed); this row's class is now declared there (wrapped, struct->class). Same bytes.
#include "fable_compiler.h"
class CCharString { public:                                     // 4 bytes: the shared string block pointer
    void* PStringData;
    CCharString(const char* text, long length = -1);     // 0x0099EBF0
    ~CCharString();                                      // 0x0099EAE0
};
void operator delete(void* p);                           // 0x00BFE9BC (MSVCR71)

#include "engine/CCountedPointer.h"
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
#include "engine/C3DVector.h"
struct CScriptThingImp {                                 // the game-side thing behind a CScriptThing
    virtual void i0(); virtual void i1(); virtual void i2(); virtual void i3(); virtual void i4(); virtual void i5();
    virtual const C3DVector& GetPosition() const;        // slot 6 (+0x18)
};
#include "engine/fable_slot_types.h"
class CScriptThing : public CBaseClass { public:                       // 12 bytes, vtable 0x01238C8C
protected:
    static C3DVector NullCoord;                        // 0x0143E8E0 ?NullCoord@CScriptThing@@1VC3DVector@@A (Ego_r.pdb; engine/CScriptThing.h)
public:
    CCountedPointer<CScriptThingImp> PImp;               // +0x04 Data, +0x08 Info
    CScriptThing() {}
    virtual ~CScriptThing();                             // 0x004AA840
    
#define FABLE_SLOT_FIRST 1
#define FABLE_SLOT_LAST 78
#include "engine/CScriptThingSlots.h"
    const C3DVector& GetPosition() const { return !PImp.Data ? NullCoord : PImp.Data->GetPosition(); }
    FABLE_FORCEINLINE CScriptThing& operator=(const CScriptThing& other)
    {
        PImp = other.PImp;
        return *this;
    }
};
inline CScriptThing::~CScriptThing() { }
// Layout: CSpawnedFuncBase is the retail polymorphic suspendable-process chain from the shared headers
//   (FABLE_RETAIL_SUSPENDABLE_PROCESS opt-in: CSpawnedFuncBase : CSuspendableProcessMicrothread : CASuspendableProcess :
//   CBaseClassNonCopyable : CBaseClass, 0x34 bytes, vtable 0x012C2F9C; ctor 0x00CDD450).
#define FABLE_RETAIL_SUSPENDABLE_PROCESS
#include "engine/CSpawnedFuncBase.h"
#include "engine/CSpawnedFunc.h"                         // vtable per instantiation; ctor inline, slot 4 SuspendableProcess
// CScriptBase: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptBase.h"
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
inline bool IsThingAlive(const CScriptThing& thing) { return thing.IsAlive(); }
namespace NScript {
class CV_MayorsInvitationScript : public CScriptBase {
public:
    CGameScriptInterface* Game;                          // +0x40
    void* Data;                                          // +0x44
    bool MissionSucceeded;                               // +0x48
    bool MissionFailed;                                  // +0x49
    void DoMission();
};
} // namespace NScript
using NScript::CV_MayorsInvitationScript;

void NScript::CV_MayorsInvitationScript::DoMission()
{
    Game->ActivateQuest("V_ExposeMayor");
    while (!Game->IsLevelLoaded("BowerstonePosh")) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    CScriptThing lady = Game->GetThingWithScriptName("LadyGrey");
    if (!IsThingAlive(lady)) {
        CScriptThing marker = Game->GetThingWithScriptName("MK_MI_LADY1");
        Game->CreateCreature("CREATURE_LADY_GREY", marker.GetPosition(), "LadyGrey", false);
    }
    CScriptThing door;
    door = Game->GetThingWithScriptName("GreyHouseFrontDoor");
    Game->SetThingAsUsable(door, false);
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    if (MissionFailed)
        return;
    while (!MissionSucceeded) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    Game->SetThingAsUsable(door, true);
}