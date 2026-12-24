// CAIStateGroup_ButterflyWander::Update() -- fly to a random point near the start position, then idle there one to six times (ST_IDLE), then finish the update
// Retail: Fable.exe (TLC, VC7.1) @ 0x0093D030, 241 bytes (`ret`).
// Callees: CAIStateGroup_FlyingThingBase::GetRandomFlightPos(const C3DVector*, float, C3DVector*, bool) 0x00912700,
// ExecuteFlyingPath(const C3DVector*) 0x009130D0, CAIStateGroupBase::GetPWorldSeed 0x008FCFD0, GFROR13 0x00497890
// (`__fastcall`), CCharString(const char*, long) 0x0099EBF0 ("ST_IDLE" 0x0127138C) / ~CCharString 0x0099EAE0,
// CCreatureAction_PlayAnimation(creature, anim, sound, bool, bool, bool, long, long) 0x008424F0 / ~CCreatureActionBase
// 0x00693EF0, AIAction_PerformActionAndWait 0x0097DB70, CAIStateGroupBase::Terminate 0x008FCF40 (manifest "CXMVPlaybackInfo").
// Shape: the inlined world LCG (`seed = seed * 0x24A1 + 0x24DF`, then GFROR13) `% 6` picks the idle count; the loop
// `for (long i = 0; i <= count; ++i)` keeps i in the frame; each pass builds a named CCharString in its own block
// and the action as an address-of-temporary (the landed 0x00942920 PlayAnimation model), the `!= 2` result in a bool
// declared outside the block (tested after both dtors). The flight-position failure is its own `Terminate(); return;`
// (VC cross-jumps it into the common Terminate call with `mov ecx,esi` hoisted above the `je`).
// Layout: Ego_r.pdb CAIStateGroup_ButterflyWander StartPos +0x24.
// Leaf: ?Update@CAIStateGroup_ButterflyWander@@UAEXXZ
// Respell (agent BEH9, NAME_FIXES_QUEUE PRIORITY beh8): was ?Update@CAIStateGroup_ButterflyWander@@QAEXXZ; Update is public virtual in Ego_r + FableWin
//   (retail vftable 0x0128B918 slot 12 = 0x0093D030), so the local model declares it virtual (the base already has the vptr; no layout change).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Naming (NF568, F567-4): the PlayAnimation constructor 0x008424F0 binds its PDB spelling (Ego_r 0x0051CA00 + FableWin 0x01DDEED0)
//   ??0CCreatureAction_PlayAnimation@@QAE@AAVCThingCreatureBase@@ABVCCharString@@ABVCSoundPair@@_N33JJ@Z (was the pointer stand-in); the
//   creature goes by reference as the PDB declares (R489-3).
class CThingCreatureBase;

#include "engine/C3DVector.h"

class CCharString { public:
    void* m_pData;
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    ~CCharString();                                // 0x0099EAE0
};

class CSoundPair { public:
    long m_first;
    long m_second;
    CSoundPair() : m_first(0), m_second(0) { }
};

class CCreatureActionBase { public:
    virtual void v00();
    unsigned char _body[0xa4];                     // +0x04..+0xa7
    virtual ~CCreatureActionBase();                        // 0x00693EF0
};

class CCreatureAction_PlayAnimation : public CCreatureActionBase { public:
    unsigned char _anim[0x0c];                     // +0xa8..+0xb3
    CCreatureAction_PlayAnimation(CThingCreatureBase& creature, const CCharString& animation,
        const CSoundPair& sound, bool a, bool b, bool c, long d, long e);   // 0x008424F0
};

class CAIBrain { public:
    unsigned char _pad[0x18];
    CThingCreatureBase* PCreature;                 // +0x18
};

long __fastcall GFROR13(unsigned long);   // 0x00497890

enum EAIActionReturn { };
class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    CAIBrain* PBrain;                              // +0x04
    unsigned char _pad[0x0c];                      // +0x08..+0x13
    CThingCreatureBase* GetCreature() const { return PBrain->PCreature; }
    protected: EAIActionReturn AIAction_PerformActionAndWait(const CCreatureActionBase& action, bool wait); public:   // 0x0097DB70
    protected:
    unsigned long* GetPWorldSeed() const;                // 0x008FCFD0
    public:
    void Terminate();                              // 0x008FCF40
};

struct CAIStateGroup_FlyingThingBase : CAIStateGroupBase { protected: EAIActionReturn AIAction_RandomFlyToPos(C3DVector const&); public:
    unsigned char _pad14[0x10];
    C3DVector StartPos;                            // +0x24
protected:
    bool GetRandomFlightPos(const C3DVector& centre, float radius, C3DVector& out, bool flag) const;   // 0x00912700 ?GetRandomFlightPos@CAIStateGroup_FlyingThingBase@@IBE_NABVC3DVector@@MAAV2@_N@Z (Ego_r: protected const)
public:
};

struct CAIStateGroup_ButterflyWander : CAIStateGroup_FlyingThingBase {
    virtual void Update();                          // public virtual: Ego_r + FableWin ?Update@CAIStateGroup_ButterflyWander@@UAEXXZ (retail vftable 0x0128B918 slot 12)
};

void CAIStateGroup_ButterflyWander::Update()
{
    C3DVector target;
    if (!GetRandomFlightPos(StartPos, 15.0f, target, true)) {
        Terminate();
        return;
    }
    if (((long)this->AIAction_RandomFlyToPos(*(C3DVector const*)(&target))) == 2) {
        unsigned long* seed = GetPWorldSeed();
        *seed = *seed * 0x24a1 + 0x24df;
        *seed = GFROR13(*seed);
        long count = *seed % 6;
        for (long i = 0; i <= count; ++i) {
            bool failed;
            {
                CCharString animation("ST_IDLE");
                failed = AIAction_PerformActionAndWait(CCreatureAction_PlayAnimation(*GetCreature(), animation, CSoundPair(),
                    false, true, false, 0, 0), false) != 2;
            }
            if (failed)
                break;
        }
    }
    Terminate();
}