// NCreatureMode::CModeBlock::AnimUpdate(CAnimateThing&) -- while the creature is idle (no action), keep its main animation on the combat component's blocking animation: unless the block animation (type 0x1a) is already playing, start it with the entry's blend timings
// Grade: RELOCATION_MATCH -- the CAnimInit is a temporary built in the SetMainAnim call (not a named local): VC then takes AnimIndex into edx and re-forms &init in eax after the two time pushes, like retail
// Leaf: AnimUpdate
// Naming (NF544, 2026-11-30): callee 0x005DC230 respelled to its PDB self ?GetTimeToBlendIn@CAnimationEntry@@QBEJABVCThing@@@Z (Ego_r.pdb /
//   FableWin.pdb; engine/CAnimationEntry.h declares it): the thing goes by const reference (unit 005dc230, F541-3). Was
//   ?GetTimeToBlendIn@CAnimationEntry@@QAEJPAVCThing@@@Z (non-const).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D8DD0, 194 bytes (`ret 4`; vtable 0x01267C3C slot 2).
// Callees: CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound 0x004365B0 (the const instantiation: inlined const GetInterface,
// CTCCombat = type 0x30, bit 16 of the dword at +0x24); CThingCreatureBase::IsPerformingAnyAction 0x006622A0;
// CTCCombat::GetBlockingAnimationEntry 0x00733690; CAnimationEntry::GetAnimateThingFlags 0x005DC390,
// GetAnimationTransitionInTime 0x005DC1F0 (manifest class "CCombatActionBase" is propagated), GetTimeToBlendIn(CThing*) 0x005DC230;
// CAnimInit::Set 0x0070C050 (manifest "CInitRumble"; it fills the CAnimInit record); CAnimateThing::SetMainAnim(const CAnimInit&,
// long, long) 0x0070D580.
// Layout: CModeBlock = CModeBase 0x1c (ParentThing +0x04) + PCreature +0x1c. CAnimateThing: CurrentAnim's anim vector begin/end
// +0x04/+0x08, current anim type byte +0x50, its flags byte +0x51 (bit 1: finishing). CAnimInit: 0x2c-byte frame record whose
// +0x18 pair is zeroed by its member ctor before Set fills everything.
// Shape: the record's ctor is inline (member zeroing, then Set); SetMainAnim's arguments are evaluated right to left (transition
// time, then the blend-in time for the parent thing), the parent thing pointer is loaded once up front.
class CTCBase;

#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CThingCreatureBase : public CThing { public:
    bool IsPerformingAnyAction() const;          // 0x006622A0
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

class CTCCombat { public:                         // interface type 0x30
    CAnimationEntry* GetBlockingAnimationEntry() const;   // 0x00733690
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
    CThing*       ParentThing;             // +0x04
    unsigned char _body[0x14];
};

namespace NCreatureMode {

struct CModeBlock : CModeBase {            // vtable 0x01267C3C
    CThingCreatureBase* PCreature;         // +0x1c
    virtual void AnimUpdate(CAnimateThing& animate);
};

void CModeBlock::AnimUpdate(CAnimateThing& animate)
{
    const const CTCCombat* combat;
    if (ParentThing->PeekTC(TCI_COMBAT, &combat)) {
        if (!PCreature->IsPerformingAnyAction()) {
            if (animate.AnimsBegin != animate.AnimsEnd && !(animate.CurrentAnimFlags & 2) && animate.CurrentAnimType == 0x1a)
                return;
            CAnimationEntry* entry = combat->GetBlockingAnimationEntry();
            CThing* thing = ParentThing;
            animate.SetMainAnim(CAnimInit(0x1a, 0, entry->AnimIndex, 1, false, entry->GetAnimateThingFlags(), 100), entry->GetTimeToBlendIn(*thing), entry->GetDelayTime());
        }
    }
}

}