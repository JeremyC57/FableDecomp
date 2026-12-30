// NCreatureMode::CModeForcePushed::AnimUpdate(CAnimateThing&) -- unless the force-pushed animation (type 0x1d) is playing and unfinished, start "ST_IDLE" as the main animation (type 0x1d, looping, priority 100) with the entry's blend-in time
// Retry 10: RELOCATION_MATCH -- the CAnimInit is a temporary passed straight to SetMainAnim (a named local colours BankIndex into a callee-saved register and hoists the load).
// Leaf: ?AnimUpdate@CModeForcePushed@NCreatureMode@@UAEXAAVCAnimateThing@@@Z
// Naming (NF544, 2026-11-30): callee 0x005DC230 respelled to its PDB self ?GetTimeToBlendIn@CAnimationEntry@@QBEJABVCThing@@@Z (Ego_r.pdb /
//   FableWin.pdb; engine/CAnimationEntry.h declares it): the thing goes by const reference (unit 005dc230, F541-3). Was
//   ?GetTimeToBlendIn@CAnimationEntry@@QBEJPAVCThing@@@Z.
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D6E80 (`ret 4`).
// Callees: CCharString(const char*, long) @ 0x0099EBF0, ~CCharString @ 0x0099EAE0, CThingCreatureBase::GetAnimFromName
// (const CCharString&, long) @ 0x00662A00, CAnimationEntry::GetAnimateThingFlags @ 0x005DC390 / GetTimeToBlendIn
// @ 0x005DC230, CAnimInit::Set (the 7-argument initialiser) @ 0x0070C050, CAnimateThing::SetMainAnim @ 0x0070D580.
// Layout: CAnimSet (retail, 12-byte vectors): Anims first/last +4/+8, Type +0x50, Looping/Finished bits at +0x51.
// CAnimInit (Ego_r.pdb, 0x2c) is a frame local; its Frame member is zeroed by the inline constructor (the two
// `mov [esp+..],0` stores right before the Set call).
// Shape: the animation name is a named local in its own block (built before the trailing 0 is pushed, destroyed
// right after the lookup).
class CThing;

class CCharString { public:
    void* m_pData;
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    ~CCharString();                                     // 0x0099EAE0
};

class CAnimFilterBase;

class CAnimationEntry { public:                   // Ego_r.pdb CAnimationEntry (0x10)
    long BankIndex;                        // +0
    unsigned char _rest[0xc];              // AnimName, GroupName, Components
    unsigned long GetAnimateThingFlags() const;        // 0x005DC390
    long GetTimeToBlendIn(const CThing& thing) const;  // 0x005DC230
};

class CAnimFrameInfo { public:                    // 8 bytes, zeroed by its inline constructor
    long m_frame;
    long m_subFrame;
    CAnimFrameInfo() : m_frame(0), m_subFrame(0) { }
};

#include "engine/EAnimUpdateMode.h"
class CAnimInit { public:                         // Ego_r.pdb CAnimInit (0x2c)
    long           UpdateMode;             // +0x00
    unsigned char  Type;                   // +0x04
    bool           Looping;                // +0x05
    long           Anim;                   // +0x08
    float          Speed;                  // +0x0c
    float          Alpha;                  // +0x10
    float          LastAlpha;              // +0x14
    CAnimFrameInfo Frame;                  // +0x18
    unsigned long  Flags;                  // +0x20
    unsigned long  TypeFlags;              // +0x24
    long           Priority;               // +0x28
    CAnimInit(unsigned char type, unsigned long typeFlags, long anim, long updateMode, bool looping, unsigned long flags, long priority)
    {
        Init(type, typeFlags, anim, (EAnimUpdateMode)(updateMode), looping, flags, priority);
    }
    void Init(unsigned char type, unsigned long typeFlags, long anim, EAnimUpdateMode updateMode, bool looping, unsigned long flags, long priority);   // 0x0070C050 Ego_r/FableWin ?Init@CAnimInit@@QAEXEKJW4EAnimUpdateMode@@_NKJ@Z (agentNF16: was Set)
};

class CAnimateThing { public:                     // starts with CCompleteAnimation::MainAnimSet (retail CAnimSet, 12-byte vectors)
    long           UpdateMode;             // +0x00
    short*         m_animsFirst;           // +0x04 Anims (vector<short>)
    short*         m_animsLast;            // +0x08
    unsigned char  _pad0c[0x44];
    unsigned char  Type;                   // +0x50
    unsigned char  Looping : 1;            // +0x51 bit 0
    unsigned char  Finished : 1;           // +0x51 bit 1
    void SetMainAnim(const CAnimInit& init, long blendIn, long delay);   // 0x0070D580
};

class CThingCreatureBase { public:
    const CAnimationEntry& GetAnimFromName(const CCharString& name, long flags) const;        // 0x00662A00
    const CAnimationEntry& GetAnimFromName(const CCharString& name, const CAnimFilterBase& filter, long flags) const; // 0x00662B10
};

struct CModeBase {
    virtual void v00();
    CThingCreatureBase* ParentThing;       // +0x04
};

namespace NCreatureMode {

struct CModeForcePushed : CModeBase {
    virtual void AnimUpdate(CAnimateThing& anim);
};

void CModeForcePushed::AnimUpdate(CAnimateThing& anim)
{
    if (anim.m_animsFirst == anim.m_animsLast || anim.Finished || anim.Type != 0x1d) {
        CThingCreatureBase* parent = ParentThing;
        const CAnimationEntry* entry;
        {
            CCharString name("ST_IDLE");
            entry = &parent->GetAnimFromName(name, 0L);
        }
        CThing* thing = (CThing*)ParentThing;
        anim.SetMainAnim(CAnimInit(0x1d, 0, entry->BankIndex, 1, true, entry->GetAnimateThingFlags(), 100), entry->GetTimeToBlendIn(*thing), 0);
    }
}

}
