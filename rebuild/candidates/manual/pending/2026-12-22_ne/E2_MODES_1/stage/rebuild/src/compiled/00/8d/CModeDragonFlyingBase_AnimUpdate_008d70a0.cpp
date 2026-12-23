// CModeDragonFlyingBase::AnimUpdate(CAnimateThing&) -- keep the dragon's FLY_LOOP main anim and FLYING_LEG_POSE combination anim playing
// Leaf: ?AnimUpdate@CModeDragonFlyingBase@NCreatureMode@@UAEXAAVCAnimateThing@@@Z
// Naming (NF544, 2026-11-30): callee 0x005DC230 respelled to its PDB self ?GetTimeToBlendIn@CAnimationEntry@@QBEJABVCThing@@@Z (Ego_r.pdb /
//   FableWin.pdb; engine/CAnimationEntry.h declares it): the thing goes by const reference (unit 005dc230, F541-3). Was
//   ?GetTimeToBlendIn@CAnimationEntry@@QAEJPAVCThing@@@Z (non-const).
// Respell (editor ED2, 2026-12-23): the member is virtual and its class stands in NCreatureMode: Ego_r 0x00818410 and FableWin 0x02866D20
//   ?AnimUpdate@CModeDragonFlyingBase@NCreatureMode@@UAEXAAVCAnimateThing@@@Z; slot 2 of the vtables 0x01268658, 0x0126868C, 0x012686C8.
//   Was ?AnimUpdate@CModeDragonFlyingBase@@QAEXAAVCAnimateThing@@@Z. Same bytes.
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D70A0, 289 bytes, `ret 4`.
// Shape: the blend-in thing is a named re-read of ParentThing taken right after the FLY_LOOP lookup (retail loads it into
//   the dead `this` register ebx before the CAnimInit build); the combination anim found after AddCombinationAnim is a
//   named local, so its lookup call runs before the SetInternalAlpha argument pushes.
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CThing.h"
class CThing;
class CAnimationEntry { public:
    long Index;                                // +0x00
    unsigned long GetAnimateThingFlags() const;      // 0x005DC390
    long GetTimeToBlendIn(const CThing& thing) const;  // 0x005DC230
};

// Naming (NF442 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x00662A00 ?GetAnimFromName@CThingCreatureBase@@QBEABVCAnimationEntry@@ABVCCharString@@J@Z (was ?GetAnimFromName@CThingCreatureBase@@QAEPAVCAnimationEntry@@ABVCCharString@@J@Z)
class CThingCreatureBase : public CThing { public:
    CAnimationEntry const& GetAnimFromName(CCharString const&, long) const;   // 0x00662A00
};
struct CBlendPair {                            // the two floats at CAnimInit +0x18, zeroed by their ctor
    float m_first;
    float m_second;
    CBlendPair() : m_first(0.0f), m_second(0.0f) { }
};
#include "engine/EAnimUpdateMode.h"
class CAnimInit { public:                             // 0x2c bytes
    long          Mode;                        // +0x00
    unsigned char AnimType;                    // +0x04
    bool          Flag05;                      // +0x05
    long          AnimIndex;                   // +0x08
    float         Scales[3];                   // +0x0c
    CBlendPair    Blend;                       // +0x18
    unsigned long Flags;                       // +0x20
    long          Arg24;                       // +0x24
    long          Percent;                     // +0x28
    void Init(unsigned char type, unsigned long typeFlags, long anim, EAnimUpdateMode updateMode, bool looping, unsigned long flags, long priority);   // 0x0070C050 Ego_r/FableWin ?Init@CAnimInit@@QAEXEKJW4EAnimUpdateMode@@_NKJ@Z (agentNF16: was Set)
    CAnimInit(long animType, long arg24, long animIndex, long mode, bool flag05, unsigned long flags, long percent)
    {
        Init((unsigned char)(animType), arg24, animIndex, (EAnimUpdateMode)(mode), flag05, flags, percent);
    }
};
class CAnimSet { public:
    void SetInternalAlpha(long index, float alpha, bool b);   // 0x0070C280
};
class CAnimateThing { public:
    unsigned char _pad00[0x04];
    void*         m_queueBegin;                // +0x04
    void*         m_queueEnd;                  // +0x08
    unsigned char _pad0c[0x50 - 0x0c];
    unsigned char CurrentAnimType;             // +0x50 (main CAnimSet)
    unsigned char CurrentAnimFlags;            // +0x51
    void SetMainAnim(const CAnimInit& init, long blendIn, long delay);   // 0x0070D580
    CAnimSet* GetFirstCombinationAnimFromType(long type);  // 0x0070C4E0; NF299: PDB name, was FindCombinationAnim
    void AddCombinationAnim(const CAnimInit& init, long a, long b, bool c, bool d);   // 0x0070D780
};
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#include "engine/CTCCreatureModeManager.h"
namespace NCreatureMode {
struct CModeDragonFlyingBase : CTCCreatureModeManager::CModeBase {
    virtual void AnimUpdate(CAnimateThing& animate);                                           // slot 2  0x008D70A0
};
}

void NCreatureMode::CModeDragonFlyingBase::AnimUpdate(CAnimateThing& animate)
{
    CThingCreatureBase* creature = (CThingCreatureBase*)&ParentThing;
    if (animate.m_queueBegin == animate.m_queueEnd || (animate.CurrentAnimFlags & 2) || animate.CurrentAnimType != 9) {
        CCharString flyLoop("FLY_LOOP");
        CAnimationEntry* entry = const_cast<CAnimationEntry*>(reinterpret_cast<const CAnimationEntry*>(&creature->GetAnimFromName(flyLoop, 0)));
        CThingCreatureBase* parent = (CThingCreatureBase*)&ParentThing;
        animate.SetMainAnim(CAnimInit(9, 0, entry->Index, 1, false, entry->GetAnimateThingFlags(), 100), entry->GetTimeToBlendIn(*parent), 0);
    }
    CCharString legPose("FLYING_LEG_POSE");
    CAnimationEntry* pose = const_cast<CAnimationEntry*>(reinterpret_cast<const CAnimationEntry*>(&creature->GetAnimFromName(legPose, 0)));
    if (pose->Index != -1 && animate.GetFirstCombinationAnimFromType(0x22) == 0) {
        animate.AddCombinationAnim(CAnimInit(0x22, 0, pose->Index, 0, true, 0, 100), 0, 0, false, false);
        CAnimSet* combination = animate.GetFirstCombinationAnimFromType(0x22);
        combination->SetInternalAlpha(0, 0.0f, false);
    }
}
