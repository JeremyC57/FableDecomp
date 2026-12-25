// public: virtual void __thiscall CThingCreatureBase::ForceAnim(long, bool)
// Leaf: ?ForceAnim@CThingCreatureBase@@UAEXJ_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00663E90.
// Name: as in the PDB name sets; the class is the one of the shared header.
class CTCBase;
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_VSLOTS2
#define FABLE_RETAIL_CTHING_MOREACCESS
#include "fable_string.h"
#include "engine/EMovementType.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

struct CBlendPair {
    float m_first;
    float m_second;
    CBlendPair() : m_first(0.0f), m_second(0.0f) { }
};
#include "engine/EAnimUpdateMode.h"
class CAnimInit { public:                              // 0x2c bytes
    long          Mode;                         // +0x00
    unsigned char AnimType;                     // +0x04
    bool          Flag05;                       // +0x05
    long          AnimIndex;                    // +0x08
    float         Scales[3];                    // +0x0c
    CBlendPair    Blend;                        // +0x18
    unsigned long Flags;                        // +0x20
    long          Arg24;                        // +0x24
    long          Percent;                      // +0x28
    void Init(unsigned char type, unsigned long typeFlags, long anim, EAnimUpdateMode updateMode, bool looping, unsigned long flags, long priority);   // 0x0070C050 Ego_r/FableWin ?Init@CAnimInit@@QAEXEKJW4EAnimUpdateMode@@_NKJ@Z (agentNF16: was Set)
    CAnimInit(long animType, long arg24, long animIndex, long mode, bool flag05, unsigned long flags, long percent)
    {
        Init((unsigned char)(animType), arg24, animIndex, (EAnimUpdateMode)(mode), flag05, flags, percent);
    }
};

struct CShortVector {                           // retail std::vector<short> (12 bytes)
    short* _M_start;
    short* _M_finish;
    short* _M_end_of_storage;
    short* begin() const { return _M_start; }
    short* end() const { return _M_finish; }
    bool empty() const { return _M_start == _M_finish; }
};
class CAnimSet { public:
    long UpdateMode;                            // +0x00
    CShortVector Anims;                         // +0x04
    unsigned char _pad10[0x51 - 0x10];
    unsigned char Looping : 1;                  // +0x51 bit 0
    unsigned char Finished : 1;                 // +0x51 bit 1
};
class CAnimateThing { public:
    CAnimSet MainAnimSet;                       // +0x00 CurrentAnim.MainAnimSet
    unsigned char _pad54[0x94 - 0x54];
    unsigned char SettingMainAnim : 1;          // +0x94 bit 0
    void SetMainAnim(const CAnimInit& init, long mode, long delay);   // 0x0070D580
};
class CTCAnimationComplex { public:                           // interface type 0x5a
    CAnimateThing& GetAnimation();              // 0x0070B460
};

void CThingCreatureBase::ForceAnim(long animIndex, bool flag)
{
    CTCAnimationComplex* component = 0;
    if (HasTC(TCI_ANIMATION))
        component = ((CTCAnimationComplex*)&GetTC(TCI_ANIMATION));
    CAnimateThing& animation = component->GetAnimation();
    CAnimSet& main = animation.MainAnimSet;
    if (*main.Anims.begin() == animIndex && !main.Anims.empty() && !main.Finished)
        return;
    animation.SettingMainAnim = 1;
    animation.SetMainAnim(CAnimInit(1, 0, animIndex, 1, flag, 0, 100), 1, 0);
    animation.SettingMainAnim = 0;
}
