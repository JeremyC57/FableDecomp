// Leaf: ?WalkToPoint@CAIStateGroupTavernKeeperMethods@@QAE_NABVC3DVector@@ABVCRightHandedSet@@@Z
// CAIStateGroup_TavernKeeper::WalkToPoint(const C3DVector&, const CRightHandedSet&) -- while the pub and bar live: walk to the point (retrying while in progress), then turn to look along the point's forward axis; true when both finished
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00968230, length 368 bytes (`ret 8`).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (PBar +0x1c, PPub +0x24),
//          CAIStateGroupBase::AIAction_MoveToPos @ 0x0097EC00 / AIAction_LookAtPos @ 0x0097D580 (C3DVector by value),
//          CThing::GetPosition const @ 0x006A4D00.
// Shape: the constant 1 lives in ebx (bool pushes and the dead-bit tests); the look target is `forward + position` with
//          the forward copied through C3DVector's user copy ctor and the sum built by a three-float ctor (Z first).
// Layout: engine/CAIStateGroup_TavernKeeper.h (PBar +0x1c, PPub +0x24); the
//          CRightHandedSet's forward axis at +0x0c (descriptive).
#include "fable_compiler.h"
#include "engine/CAIStateGroup_TavernKeeper.h"

#include "engine/C3DVector.h"
class CRightHandedSet { public:
    C3DVector Up;                               // +0x00 (descriptive)
    C3DVector Forward;                          // +0x0c (descriptive)
};
class CThingPhysical { public:  // retail: CThingPhysical derives from CThing; modelled as its base here (empty insertion, layout unchanged) so CThing-typed callers resolve the call
    const C3DVector& PeekPos() const;       // 0x006A4D00
};
class CThing : public CThingPhysical { public:
    unsigned char _pad[0x91];
    unsigned char m_flags91;                    // +0x91 bit 0: dead
};
class CBaseObject;
class CBaseObjectPointer;
class CBaseIntelligentPointer {                       // vtable 0x0129C95C (Ego_r: vptr + PData, 8 bytes)
public:
    CBaseIntelligentPointer();                           // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                  // 0x00A01C10
    CBaseObject* GetPItem() const;                       // 0x00A01B50
    void SetPItem(CBaseObject* item);                    // 0x00A01B90
private:
    CBaseObjectPointer* PData;                           // +0x04
};
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {
public:
    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem((CBaseObject*)item); }
};
FABLE_FORCEINLINE bool IS_THING_ALIVE(const CIntelligentPointer<CThing>& p)
{
    if (p.GetPItem() != 0) {
        if (!(p.GetPItem()->m_flags91 & 1))
            return true;
    }
    return false;
}
class CAIBrain { public:
    unsigned char _pad[0x18];
    CThing* PCreature;                          // +0x18
};

// Naming (NF570, 2026-12-01): callee-only rebind of the two base actions to their PDB spellings (T1 tracker; the target self rows'
//   Leaf), through engine/CAIStateGroupBase.h's add-only flat-view opt-ins (NF287 / NF295, as the twin 0x0094A6D0 uses them): the
//   row's member struct derives the flat base (protected access, `this` unchanged) and reads the TavernKeeper fields through the
//   engine/CAIStateGroup_TavernKeeper.h view at the same address; the enums are engine/fable_ai_action_enums.h's (Ego_r enum records):
//   0x0097EC00 ?AIAction_MoveToPos@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@VC3DVector@@AA_NW4EMovementType@@_N4PBVCThing@@4M@Z
//     (was ?AIAction_MoveToPos@CAIStateGroupTavernKeeperMethods@@QAEJJVC3DVector@@PA_NJ_N2PAVCThing@@2M@Z)
//   0x0097D580 ?AIAction_LookAtPos@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@VC3DVector@@JM@Z
//     (was ?AIAction_LookAtPos@CAIStateGroupTavernKeeperMethods@@QAEJJVC3DVector@@JM@Z)
#define FABLE_RETAIL_CAISTATEGROUPBASE_FLAT_AIACTION_LOOKATPOS   // NF287: the protected base member 0x0097D580 (declaration only)
#define FABLE_RETAIL_CAISTATEGROUPBASE_FLAT_AIACTION_MOVETOPOS   // NF295: the protected base member 0x0097EC00 (declaration only)
#include "engine/CAIStateGroupBase.h"
#include "engine/fable_ai_action_enums.h"
struct CAIStateGroupTavernKeeperMethods : CAIStateGroupBase {
    CAIStateGroup_TavernKeeper* Group() { return reinterpret_cast<CAIStateGroup_TavernKeeper*>(this); }
    const CAIStateGroup_TavernKeeper* Group() const { return reinterpret_cast<const CAIStateGroup_TavernKeeper*>(this); }
    CAIBrain* Brain() const { return *(CAIBrain* const*)Group()->_pad_0x04; }
    CThing* GetCreature() const { return Brain()->PCreature; }
    CIntelligentPointer<CThing>& Bar() { return *(CIntelligentPointer<CThing>*)Group()->PBar; }
    CIntelligentPointer<CThing>& Pub() { return *(CIntelligentPointer<CThing>*)Group()->PPub; }
    bool WalkToPoint(const C3DVector& point, const CRightHandedSet& orientation);
};

bool CAIStateGroupTavernKeeperMethods::WalkToPoint(const C3DVector& point, const CRightHandedSet& orientation)
{
    EAIActionReturn result;
    do {
        if (!IS_THING_ALIVE(Pub()) || !IS_THING_ALIVE(Bar()))
            return false;
        bool reached;
        result = AIAction_MoveToPos(ACTION_REPEAT_CALLBACK, point, reached, AI_MOVEMENT_WALKING, true, true, 0, true, 0.0f);
    } while (result == AI_ACTION_IN_PROGRESS);
    if (result != AI_ACTION_FINISHED)
        return false;
    C3DVector forward = orientation.Forward;
    C3DVector look = forward + GetCreature()->PeekPos();
    do {
        if (!IS_THING_ALIVE(Pub()) || !IS_THING_ALIVE(Bar()))
            return false;
        result = AIAction_LookAtPos(ACTION_REPEAT_CALLBACK, look, 0x11, 0.01f);
    } while (result == AI_ACTION_IN_PROGRESS);
    return result == AI_ACTION_FINISHED ? true : false;
}