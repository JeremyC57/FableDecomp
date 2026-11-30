// NCreatureMode::CModeDragonHover::AnimUpdate(CAnimateThing&) -- while the dragon is idle (no action) and its animation list is empty or the current one may be replaced, start a random loaded "ST_IDLE_SUBTLE" animation
// Leaf: ?AnimUpdate@CModeDragonHover@NCreatureMode@@UAEXAAVCAnimateThing@@@Z
// Naming (NF544, 2026-11-30): callee 0x005DC230 respelled to its PDB self ?GetTimeToBlendIn@CAnimationEntry@@QBEJABVCThing@@@Z (Ego_r.pdb /
//   FableWin.pdb; engine/CAnimationEntry.h declares it): the thing goes by const reference (unit 005dc230, F541-3). Was
//   ?GetTimeToBlendIn@CAnimationEntry@@QAEJPAVCThing@@@Z (non-const).
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D6FF0, 176 bytes, `ret 4`; vtable 0x0126845C slot 2.
// Callees: CThingCreatureBase::IsPerformingAnyAction @ 0x006622A0, CCharString(const char*, long) @ 0x0099EBF0
//   ("ST_IDLE_SUBTLE" @ 0x01276DBC), CThingCreatureBase::GetRandomLoadedAnimFromName(const CCharString&, bool) @ 0x00662FA0,
//   ~CCharString @ 0x0099EAE0, CAnimationEntry::GetAnimateThingFlags @ 0x005DC390, CAnimInit::Set @ 0x0070C050,
//   CAnimationEntry::GetAnimationTransitionInTime @ 0x005DC1F0, CAnimationEntry::GetTimeToBlendIn(CThing*) @ 0x005DC230,
//   CAnimateThing::SetMainAnim(const CAnimInit&, long, long) @ 0x0070D580.
// Name: FableWin.pdb `?AnimUpdate@CModeDragonHover@NCreatureMode@@UAEXAAVCAnimateThing@@@Z` (slot 2).
// Shape: the landed sibling CModeConversation::AnimUpdate @ 0x008D6DA0 (same CAnimInit / CAnimateThing / CAnimationEntry
//   models): the name is a named CCharString local in its own block; here the blend-in time is passed straight as an
//   argument, so the CAnimInit temporary (type 6, flag05 true) is built first and the two entry getters follow right to left.
#define FABLE_RETAIL_CCHARSTRING
#include "engine/CThing.h"

class CAnimationEntry;

// Naming (NF442 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x00662FA0 ?GetRandomLoadedAnimFromName@CThingCreatureBase@@QBEPBVCAnimationEntry@@ABVCCharString@@_N@Z (was ?GetRandomLoadedAnimFromName@CThingCreatureBase@@QAEPAVCAnimationEntry@@ABVCCharString@@_N@Z)
class CThingCreatureBase : public CThing { public:
    bool IsPerformingAnyAction() const;          // 0x006622A0
    CAnimationEntry const* GetRandomLoadedAnimFromName(CCharString const&, bool) const;   // 0x00662FA0
};

struct CBlendPair {                        // the two floats at CAnimInit +0x18, zeroed by their ctor
    float m_first;
    float m_second;
    CBlendPair() : m_first(0.0f), m_second(0.0f) { }
};

#include "engine/EAnimUpdateMode.h"
class CAnimInit { public:                         // 0x2c bytes
    long          Mode;                    // +0x00
    unsigned char AnimType;                // +0x04
    bool          Flag05;                  // +0x05
    long          AnimIndex;               // +0x08
    float         Scales[3];               // +0x0c
    CBlendPair    Blend;                   // +0x18
    unsigned long Flags;                   // +0x20
    long          Arg24;                   // +0x24
    long          Percent;                 // +0x28
    void Init(unsigned char type, unsigned long typeFlags, long anim, EAnimUpdateMode updateMode, bool looping, unsigned long flags, long priority);   // 0x0070C050 Ego_r/FableWin ?Init@CAnimInit@@QAEXEKJW4EAnimUpdateMode@@_NKJ@Z (agentNF16: was Set)
    CAnimInit(long animType, long arg24, long animIndex, long mode, bool flag05, unsigned long flags, long percent)
    {
        Init((unsigned char)(animType), arg24, animIndex, (EAnimUpdateMode)(mode), flag05, flags, percent);
    }
};

class CAnimationEntry { public:
    long AnimIndex;                        // +0x00
    unsigned long GetAnimateThingFlags() const;  // 0x005DC390
    // NF113 (PRIORITY q6390): respelled in place to Ego_r.pdb 0x0063BE20 / FableWin.pdb 0x01FA0DA0 ?GetDelayTime@CAnimationEntry@@QBEJXZ
    //   (const; the body returns the delay-time component's Delay); was GetAnimationTransitionInTime, found in no name source.
    long GetDelayTime() const;   // 0x005DC1F0
    long GetTimeToBlendIn(const CThing& thing) const;  // 0x005DC230
};

class CAnimateThing { public:
    long          UpdateMode;              // +0x00
    void*         AnimsBegin;              // +0x04
    void*         AnimsEnd;                // +0x08
    unsigned char _pad0c[0x44];
    unsigned char CurrentAnimType;         // +0x50
    unsigned char CurrentAnimFlags;        // +0x51
    void SetMainAnim(const CAnimInit& init, long blendIn, long transition);   // 0x0070D580
};

struct CModeBase {                         // CTCCreatureModeManager::CModeBase, retail 0x1c
    virtual void v00();
    CThingCreatureBase* ParentThing;       // +0x04
    unsigned char       _body[0x14];
};

namespace NCreatureMode {
class CModeDragonHover : public CModeBase { public:      // vtable 0x0126845C
    virtual void AnimUpdate(CAnimateThing& animate);
};
}

void NCreatureMode::CModeDragonHover::AnimUpdate(CAnimateThing& animate)
{
    CThingCreatureBase* creature = ParentThing;
    if (creature->IsPerformingAnyAction())
        return;
    if (animate.AnimsBegin != animate.AnimsEnd && !(animate.CurrentAnimFlags & 2))
        return;
    CAnimationEntry* entry;
    {
        CCharString name("ST_IDLE_SUBTLE");
        entry = const_cast<CAnimationEntry*>(reinterpret_cast<const CAnimationEntry*>(creature->GetRandomLoadedAnimFromName(name, false)));
    }
    if (entry) {
        CThing* thing = ParentThing;
        animate.SetMainAnim(CAnimInit(6, 0, entry->AnimIndex, 1, true, entry->GetAnimateThingFlags(), 100),
            entry->GetTimeToBlendIn(*thing), entry->GetDelayTime());
    }
}