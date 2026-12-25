// CCreatureAction_PlayIntoLoopOutOfAnimation::FinishAction() -- base FinishAction; unless the creature is busy (0x661E70),
// advance the into/loop/out-of state machine by queueing the next stage as a new action
// Leaf: ?FinishAction@CCreatureAction_PlayIntoLoopOutOfAnimation@@UAEXXZ
// Layout: retail CCreatureActionBase is 0xa8 (PDB 0xb4): Stage +0xa8, NumberOfTimesToLoop +0xac, AmountOfTimeToLoop
//   +0xb0, FrameToFinish +0xb4, UseAnimationMovement +0xb8, LoopAnimName +0xbc, OutOfAnimName +0xc0 (landed 0x00842960);
//   base InterruptionGroupID +0x20, InterruptionPriority +0x24.
// Shape: a switch on Stage; the next-loop count is a named local computed before the argument list (its dec runs before
//   both GetPItem calls); the first temporary's implicit dtor is called out of line (ICF'd at 0x0057A545), the later two
//   are inlined (two ~CCharString + ~CCreatureActionBase).
class CCharString { public:
    void* m_pData;
    ~CCharString();                                   // 0x0099EAE0
};
class CCreatureActionBase;
class CThingCreatureBase { public:
    bool IsAbortingCurrentAction() const;             // 0x00661E70 (Ego_r.pdb / FableWin.pdb; was the stand-in IsBusy)
    bool SetCurrentAction(const CCreatureActionBase& action);   // 0x006644F0
};
class CWorld {
public:
    static long __fastcall GetFrame();   // 0x0049D870
};                                 // 0x0049D870 (manifest: GFGetPreMainMemoryUsed)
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
class CCreatureActionBase { public:                          // retail sizeof 0xa8
    virtual ~CCreatureActionBase();                   // 0x00693EF0
    unsigned char _pad04[4];
    CIntelligentPointer<CThingCreatureBase> PCreature;                // +0x08
    unsigned char _pad10[0x20 - 0x10];
    long InterruptionGroupID;                         // +0x20
    long InterruptionPriority;                        // +0x24
    unsigned char _pad28[0xa8 - 0x28];
    CThingCreatureBase* GetCreature() const { return PCreature.GetPItem(); }
public:
    virtual void FinishAction();   // 0x00694430
};
class CCreatureAction_PlayIntoLoopOutOfAnimation : public CCreatureActionBase { public:
    long        Stage;                                // +0xa8
    long        NumberOfTimesToLoop;                  // +0xac
    float       AmountOfTimeToLoop;                   // +0xb0
    long        FrameToFinish;                        // +0xb4
    bool        UseAnimationMovement;                 // +0xb8
    CCharString LoopAnimName;                         // +0xbc
    CCharString OutOfAnimName;                        // +0xc0
private: CCreatureAction_PlayIntoLoopOutOfAnimation(CThingCreatureBase& owner, const CCharString& loopAnimName,
        const CCharString& outOfAnimName, long loops, float time, bool useAnimationMovement, long group, long priority);   // 0x008428B0 (Ego_r + FableWin AAE ... AAV)
    CCreatureAction_PlayIntoLoopOutOfAnimation(CThingCreatureBase& owner, const CCharString& animName,
        bool useAnimationMovement, long group, long priority);   // 0x00842960
public:
    void FinishAction();
};

void CCreatureAction_PlayIntoLoopOutOfAnimation::FinishAction()
{
    CCreatureActionBase::FinishAction();
    if (GetCreature()->IsAbortingCurrentAction())
        return;
    switch (Stage) {
    case 0:
        GetCreature()->SetCurrentAction(CCreatureAction_PlayIntoLoopOutOfAnimation(*GetCreature(), LoopAnimName, OutOfAnimName,
            NumberOfTimesToLoop, (float)FrameToFinish, UseAnimationMovement, InterruptionGroupID, InterruptionPriority));
        break;
    case 1:
        if (NumberOfTimesToLoop <= 0 && CWorld::GetFrame() >= FrameToFinish)
            GetCreature()->SetCurrentAction(CCreatureAction_PlayIntoLoopOutOfAnimation(*GetCreature(), OutOfAnimName,
                UseAnimationMovement, InterruptionGroupID, InterruptionPriority));
        else {
            long loops = NumberOfTimesToLoop - 1;
            GetCreature()->SetCurrentAction(CCreatureAction_PlayIntoLoopOutOfAnimation(*GetCreature(), LoopAnimName, OutOfAnimName,
                loops, (float)FrameToFinish, UseAnimationMovement, InterruptionGroupID, InterruptionPriority));
        }
        break;
    }
}