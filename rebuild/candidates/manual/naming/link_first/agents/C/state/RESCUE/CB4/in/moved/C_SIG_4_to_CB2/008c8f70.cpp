// CCreatureAction_BanditKingStuck::FinishAction() -- base FinishAction; with a live target either loop the stuck action again (TimesToLoop - 1, once the run has lasted its full time) or start the unstuck action against the target, else the target-less unstuck action; then kill the live stuck effect and obstruction and clear both pointers
// Leaf: FinishAction
// Retail: Fable.exe (TLC, VC7.1) @ 0x008C8F70, 569 bytes (576 with padding), virtual FinishAction (slot 4).
// Callees: CCombatActionBase::FinishAction 0x00859A20, CBaseIntelligentPointer::GetPItem 0x00A01B50 / ctor 0x00A01B10 /
//   SetPItem 0x00A01B90 / dtor 0x00A01C10 (CIntelligentPointer<CThing> vtable 0x01238C6C),
//   CCreatureAction_BanditKingStuck(owner, target, count, obstruction, stuckEffect) 0x008C94D0,
//   CCreatureAction_BanditKingUnstuck(owner, target) 0x008C95B0 (manifest "CCreatureAction_LeapLong" is propagated), the
//   inlined CCreatureAction_BanditKingUnstuck(owner) over CCombatActionBase(owner, code, sound) 0x00858030 (vtable
//   0x01281D9C, NoTarget +0x115 = true), CThingCreatureBase::SetCurrentAction 0x006644F0, ~CCombatActionBase 0x0062E900
//   (manifest "~CTCLightningOrb" is propagated), CThing::Kill 0x004C9B80.
// Layout (retail, local model): CCreatureActionBase is 0xa8 bytes (PDB 0xb4) and CCombatActionBase 0x114 (PDB 0x12c):
//   PCreature +0x08, TotalTime +0x10, FramesRunning +0x1c, PTarget +0xa8 (PDB +0xb4); TimesToLoop +0x114, PStuckEffect
//   +0x118, PObstruction +0x120 (PDB +0x12c/+0x130/+0x138, engine/CCreatureAction_BanditKingStuck.h).
// Shape: the loop test is written inverted (`TimesToLoop <= 0 || FramesRunning < TotalTime` -> the unstuck-against-target
//   arm first) so the early `return` after a successful restart keeps its own inline epilogue (the positive form sends it
//   to the shared epilogue with a `jmp` to the clean-up); the restart's obstruction / target / creature arguments are
//   named locals read in that order, and the SetCurrentAction object comes from an inline GetCreature() accessor, which
//   VC7.1 evaluates before the remaining argument (PStuckEffect); the target-less unstuck action is the inlined
//   one-argument constructor; each pointer clear is the landed "assign through a stack CIntelligentPointer" shape.
#include "engine/CThing.h"

class CCombatActionBase;

// Naming (NF442 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x006644F0 ?SetCurrentAction@CThingCreatureBase@@QAE_NABVCCreatureActionBase@@@Z (was ?SetCurrentAction@CThingCreatureBase@@QAE_NABVCCombatActionBase@@@Z)
class CCreatureActionBase;
class CThingCreatureBase : public CThing { public:
    bool SetCurrentAction(CCreatureActionBase const&);   // 0x006644F0
};

class CSoundPair { public:
    long m_first;
    long m_second;
    CSoundPair() : m_first(0), m_second(0) { }
};

class CBaseObject;
struct CBaseIntelligentPointer {
    virtual void v00();
    CThing* m_pItem;                            // +4
    CBaseIntelligentPointer();                  // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                 // 0x00A01C10
    CBaseObject* GetPItem() const;                   // 0x00A01B50
    void SetPItem(CBaseObject*a0);                // 0x00A01B90
};

struct CIntelligentPointer : CBaseIntelligentPointer {   // CIntelligentPointer<CThing>, vtable 0x01238C6C
    virtual void v00();
    CIntelligentPointer() : CBaseIntelligentPointer() { }
};

struct CCreaturePointer : CBaseIntelligentPointer {                       // CIntelligentPointer<CThingCreatureBase>
    CThingCreatureBase* GetPItem() const { return (CThingCreatureBase*)CBaseIntelligentPointer::GetPItem(); }   // inline over 0x00A01B50
};

inline bool IS_THING_ALIVE(const CBaseIntelligentPointer& p)
{
    if (p.GetPItem() != 0) {
        if (!((CThing*)p.GetPItem())->IsDead())
            return true;
    }
    return false;
}

class CCombatActionBase { public:                      // retail sizeof 0x114
    virtual void v00();
    unsigned char _pad04[4];                    // +0x04
    CCreaturePointer PCreature;                 // +0x08
    long TotalTime;                             // +0x10
    long ActionTime;                            // +0x14
    long AnimDelayTime;                         // +0x18
    long FramesRunning;                         // +0x1c
    unsigned char _pad20[0xa8 - 0x20];          // +0x20
    CBaseIntelligentPointer PTarget;            // +0xa8
    unsigned char _padb0[0x114 - 0xb0];         // +0xb0
    // NF123 (2026-11-20, q6404): creature by reference, Ego_r.pdb ??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@JABVCSoundPair@@@Z (0x00858030; was PAV).
    CCombatActionBase(CThingCreatureBase& owner, long actionCode, const CSoundPair& sound);   // 0x00858030
    virtual ~CCombatActionBase();                       // 0x0062E900
protected:
    virtual void FinishAction();                // 0x00859A20 ?FinishAction@CCombatActionBase@@MAEXXZ (Ego_r.pdb + FableWin.pdb: protected virtual)
public:
    CThingCreatureBase* GetCreature() const { return PCreature.GetPItem(); }
};

class CCreatureAction_BanditKingUnstuck : public CCombatActionBase { public:   // retail sizeof 0x118, vtable 0x01281D9C
    bool Knockdown;                             // +0x114
    bool NoTarget;                              // +0x115
    virtual void v00();
    CCreatureAction_BanditKingUnstuck(CThingCreatureBase& owner)
        : CCombatActionBase(owner, 150, CSoundPair())
        , NoTarget(true)
    {
    }
    CCreatureAction_BanditKingUnstuck(CThingCreatureBase& owner, CThing& target);   // 0x008C95B0
};

class CCreatureAction_BanditKingStuck : public CCombatActionBase { public:   // retail sizeof 0x128, vtable 0x01281C54
    long                TimesToLoop;            // +0x114
    CIntelligentPointer PStuckEffect;           // +0x118
    CIntelligentPointer PObstruction;           // +0x120
    CCreatureAction_BanditKingStuck(CThingCreatureBase& owner, CThing& target, long timesToLoop, CThing* obstruction,
                                    CThing* stuckEffect);   // 0x008C94D0
    virtual void FinishAction();                // ?FinishAction@CCreatureAction_BanditKingStuck@@UAEXXZ (Ego_r.pdb + FableWin.pdb: public virtual)
};

void CCreatureAction_BanditKingStuck::FinishAction()
{
    CCombatActionBase::FinishAction();
    if (IS_THING_ALIVE(PTarget)) {
        if (TimesToLoop <= 0 || FramesRunning < TotalTime) {
            CThingCreatureBase* creature = PCreature.GetPItem();
            GetCreature()->SetCurrentAction(*reinterpret_cast<CCreatureActionBase const*>(&(CCreatureAction_BanditKingUnstuck(*creature, *((CThing*)PTarget.GetPItem())))));
        } else {
            CThing* obstruction = ((CThing*)PObstruction.GetPItem());
            CThing* target = ((CThing*)PTarget.GetPItem());
            CThingCreatureBase* creature = PCreature.GetPItem();
            if (GetCreature()->SetCurrentAction(*reinterpret_cast<CCreatureActionBase const*>(&(CCreatureAction_BanditKingStuck(*creature, *target, TimesToLoop - 1, obstruction, ((CThing*)PStuckEffect.GetPItem()))))))
                return;
        }
    } else {
        PCreature.GetPItem()->SetCurrentAction(*reinterpret_cast<CCreatureActionBase const*>(&(CCreatureAction_BanditKingUnstuck(*PCreature.GetPItem()))));
    }
    if (IS_THING_ALIVE(PStuckEffect))
        ((CThing*)PStuckEffect.GetPItem())->Kill(true);
    if (IS_THING_ALIVE(PObstruction))
        ((CThing*)PObstruction.GetPItem())->Kill(true);
    {
        CIntelligentPointer none;
        none.SetPItem(0);
        PStuckEffect.SetPItem((CBaseObject*)(((CThing*)none.GetPItem())));
    }
    {
        CIntelligentPointer none;
        none.SetPItem(0);
        PObstruction.SetPItem((CBaseObject*)(((CThing*)none.GetPItem())));
    }
}