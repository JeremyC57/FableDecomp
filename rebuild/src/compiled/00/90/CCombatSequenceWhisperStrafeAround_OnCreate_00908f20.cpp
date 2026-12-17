class CCombatAction;
// CCombatSequenceWhisperStrafeAround::OnCreate() -- queue the sequence's two actions (a new CCreatureAction_StrafeBackward, then a new CCreatureAction_StrafeForward, each on the sequence's creature and target) and run the base OnCreate
// Leaf: ?OnCreate@CCombatSequenceWhisperStrafeAround@@UAEXXZ
// Naming (PLAN5 P4A_MIX16): the action pointer is CCountedPointer<CCombatActionBase>, as the 51 landed sibling OnCreate rows bind
//   0x00905FD0 (FableWin.pdb ?Reset@?$CCountedPointer@VCCombatActionBase@@@@QAEXPAVCCombatActionBase@@@Z; the CCreatureActionBase instance is
//   0x00668D90, a byte-identical body in the creature-action code). CCombatActionBase (engine/CCombatActionBase.h, the actions' base)
//   is only named here: each new action is converted to it by a cast (single inheritance at offset 0: no code).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00908F20, 188 bytes, thiscall, plain `ret` (virtual).
// Identity (proven): slot 1 of the CCombatSequenceWhisperStrafeAround vtable 0x01279FDC (rtti-vtables); FableWin.pdb ?OnCreate@CCombatSequenceWhisperStrafeAround@@UAEXXZ; the actions are named
//   by the RTTI vtables their constructors store and FableWin.pdb's ??0<action>@@QAE@AAVCThingCreatureBase@@0@Z.
// Callees: operator new 0x00BFEA1A, CCreatureAction_StrafeBackward::CCreatureAction_StrafeBackward 0x008BFD60, CCreatureAction_StrafeForward::CCreatureAction_StrafeForward 0x008BFD00, CCountedPointer<CCreatureActionBase>::Reset
//   0x00905FD0, CCombatSequenceBase::AddAction 0x008B0B10, CCombatSequenceBase::OnCreate 0x008B0650, the count block's delete
//   function and operator delete 0x00BFE9BC (the local's inline destructor).
// Shape (family K003, representative 0x009061E0): the landed one-action OnCreate 0x009062A0 with a second Reset/AddAction pair on the
//   same counted-pointer local (zeroed before the first allocation), retyped with the PDB names; creature and target reach the
//   constructors through the inline accessors (the members read directly flip the second AddAction's address register).
class CThingCreatureBase;
class CCreatureActionBase {
public:
    virtual ~CCreatureActionBase();
};
class CCombatActionBase;
class CCreatureAction_StrafeBackward : public CCreatureActionBase {               // retail 0x114 bytes
public:
    CCreatureAction_StrafeBackward(CThingCreatureBase& creature, CThingCreatureBase& target);   // 0x008BFD60
    unsigned char _data[0x110];
};
class CCreatureAction_StrafeForward : public CCreatureActionBase {               // retail 0x114 bytes
public:
    CCreatureAction_StrafeForward(CThingCreatureBase& creature, CThingCreatureBase& target);   // 0x008BFD00
    unsigned char _data[0x110];
};
class CCPPointerInfo {                                       // the shared count block
public:
    long RefCount;                                          // +0
    void (__fastcall* DeleteFunc)(void* data);              // +4, Data in ecx
    void* Data;                                             // +8
};
template <class T> class CCountedPointer {
public:
    T*              Data;                                   // +0
    CCPPointerInfo* Info;                                   // +4
    CCountedPointer() : Data(0), Info(0) { }
    void Reset(T* object);                                  // 0x00905FD0 for CCombatActionBase
    CCountedPointer& operator=(T* object) { Reset(object); return *this; }
    ~CCountedPointer()
    {
        if (Info) {
            --Info->RefCount;
            if (Info->RefCount == 0) {
                Info->DeleteFunc(Info->Data);
                delete Info;
            }
        }
        Data = 0;
        Info = 0;
    }
};
class CCombatSequenceBase {                                 // Ego_r.pdb 44 bytes (retail 0x28: 12-byte vector)
public:
    virtual void v00();
    virtual void OnCreate();                                // slot 1, 0x008B0650
    bool Running;                                           // +0x04
    long NoAvailableActions;                                // +0x08
    long CurrentActionIndex;                                // +0x0C
    unsigned char CombatActions[0xC];                       // +0x10 vector<CCombatAction>
    CThingCreatureBase* Creature;                           // +0x1C
    CThingCreatureBase* Target;                             // +0x20
    bool CreateCalled;                                      // +0x24
    // Naming (NF439 gen, 2026-11-25): callee 0x008B0B10 binds its PDB spelling ?PushAction@CCombatSequenceBase@@IAEXAAVCCombatAction@@@Z (T1 target; was ?AddAction@CCombatSequenceBase@@QAEXABV?$CCountedPointer@VCCreatureActionBase@@@@@Z).
    protected: void PushAction(CCombatAction& action); public:
    CThingCreatureBase& GetCreature() const { return *Creature; }   // inline accessors (the landed sibling model)
    CThingCreatureBase& GetTarget() const { return *Target; }
};
class CCombatSequenceWhisperStrafeAround : public CCombatSequenceBase {
public:
    virtual void OnCreate();
};
void CCombatSequenceWhisperStrafeAround::OnCreate()
{
    CCountedPointer<CCombatActionBase> action;
    action = (CCombatActionBase*)new CCreatureAction_StrafeBackward(GetCreature(), GetTarget());
    PushAction(*(CCombatAction*)&(action));
    action = (CCombatActionBase*)new CCreatureAction_StrafeForward(GetCreature(), GetTarget());
    PushAction(*(CCombatAction*)&(action));
    CCombatSequenceBase::OnCreate();
}