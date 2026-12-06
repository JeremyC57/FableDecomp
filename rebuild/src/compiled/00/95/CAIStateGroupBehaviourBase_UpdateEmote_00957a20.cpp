// CAIStateGroupBehaviourBase::UpdateEmote() -- after the current speech plus a random wait, re-arm the emote timer and sometimes play ST_EMOTE
// NF127 (2026-11-20, q5141): the stand-in GetPWorldSeed declaration moved onto the row-local CAIStateGroupBase model as the PDB protected const member ?GetPWorldSeed@CAIStateGroupBase@@IBEPAKXZ (0x008FCFD0).
// Leaf: ?UpdateEmote@CAIStateGroupBehaviourBaseMethods@@QAE_NXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00957A20, length 339 bytes.
// Callees: CAIStateGroupBase::GetWorld @ 0x008FCFC0 and the static frame counter @ 0x0049D870, CMainGameComponent::ConvertWFToSeconds(float) @ 0x00415FD3 (static __fastcall, float on the stack; was labelled __stdcall),
//          CVectorMap::LowerBound @ 0x0040F020 (inlined GetInterface 0xF = CTCTalk, bit 15 of +0x20: `test ch,ch ; jns`),
//          CTCTalk::GetCurrentSpeechDuration @ 0x006E2840, GetPWorldSeed @ 0x008FCFD0, GFROR13 @ 0x00497890, GFFloatRandom(float,
//          unsigned long*) @ 0x004978A0 (__fastcall), CCharString(const char*, long) @ 0x0099EBF0 ("ST_EMOTE" @ 0x01294E2C),
//          CCreatureAction_PlayAnimation(creature, anim, sound, ...) @ 0x008424F0, AIAction_PerformActionAndWait @ 0x0097DB70,
//          ~CCreatureActionBase @ 0x00693EF0, ~CCharString @ 0x0099EAE0.
// Constants: 0.03f @ 0x0126F1AC and 2.0f @ 0x01294E28 (random wait = rnd(100) * 0.03 + 2), 0.25f @ 0x01294E20, the unsigned
//          conversion bias @ 0x0122DCB4.
// Shape: `now - TriggerTime > RandomWaitTime + ThisSpeechDuration` (`test ah,5 ; jp`); the talk component through the
//          out-parameter GetInterface with the one-ternary pick (the component lands in ecx; a miss reads the never-written
//          slot); the integer random is unsigned; a 25% float
//          roll plays the emote with a named CCharString and the action temporary in the call (the creature through an
//          inline GetCreature() accessor: its brain load schedules before the zero pushes). Always returns true.
// Layout: engine/CAIStateGroupBehaviourBase.h (TriggerTime +0x28, RandomWaitTime +0x2C, ThisSpeechDuration +0x30) behind
//          engine/CAIStateGroupBase.h.
// NF134 (2026-11-20, q5021): AIAction_PerformActionAndWait 0x0097DB70 respelled in place onto the row-local CAIStateGroupBase as the PDB
//   ?AIAction_PerformActionAndWait@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@ABVCCreatureActionBase@@_N@Z (Ego_r.pdb 0x00848940 + FableWin.pdb
//   0x02892570: protected, const CCreatureActionBase&, EAIActionReturn; engine/fable_ai_action_enums.h); was the derived stand-in
//   ?AIAction_PerformActionAndWait@CAIStateGroupBehaviourBaseMethods@@QAEJPAVCCreatureActionBase@@_N@Z.
// Naming (NF568, F567-4): the PlayAnimation constructor 0x008424F0 binds its PDB spelling (Ego_r 0x0051CA00 + FableWin 0x01DDEED0)
//   ??0CCreatureAction_PlayAnimation@@QAE@AAVCThingCreatureBase@@ABVCCharString@@ABVCSoundPair@@_N33JJ@Z (was the pointer stand-in); the
//   creature goes by reference as the PDB declares (R489-3).
#include "engine/CAIStateGroupBehaviourBase.h"

class CTCBase;
class CThing;
class CThingCreatureBase;

#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CTCTalk { public:                                // interface 0xf
    float GetCurrentSpeechDuration() const;           // 0x006E2840
};

class CSoundPair { public:
    long m_first;
    long m_second;
    CSoundPair() : m_first(0), m_second(0) { }
};
class CCreatureActionBase { public:
    virtual void v00();
    unsigned char _body[0xa4];
    virtual ~CCreatureActionBase();                         // 0x00693EF0
};
class CCreatureAction_PlayAnimation : public CCreatureActionBase { public:
    unsigned char _anim[0x0c];
    CCreatureAction_PlayAnimation(CThingCreatureBase& creature, const CCharString& animation,
        const CSoundPair& sound, bool a, bool b, bool c, long d, long e);   // 0x008424F0
};

class CAIBrain { public:
    unsigned char _pad[0x18];
    CThing* PCreature;                          // +0x18
};
class CWorld { public: static long __fastcall GetFrame(); };   // 0x0049D870 ?GetFrame@CWorld@@SIJXZ
#define FABLE_RETAIL_CMAINGAMECOMPONENT_CONVERTWFTOSECONDS
#include "engine/CMainGameComponent.h"                // agent BEH28 uWF: 0x00415FD3 ?ConvertWFToSeconds@CMainGameComponent@@SIMM@Z (was the made-up CDisplayEngine::DivideByGameSpeed)
long __fastcall GFROR13(unsigned long value);   // 0x00497890
float __fastcall GFFloatRandom(float range, unsigned long* seed);   // 0x004978A0

#include "engine/fable_ai_action_enums.h"
class CAIStateGroupBase { protected:   // engine/CAIStateGroupBase.h flattens the vptr: the getter only
    unsigned long* GetPWorldSeed() const;   // 0x008FCFD0 Ego_r.pdb 0x00847E20 / FableWin.pdb 0x0288DA10 ?GetPWorldSeed@CAIStateGroupBase@@IBEPAKXZ (protected const; NF127 q5141)
    CWorld& GetWorld() const;   // 0x008FCFC0 (Ego_r.pdb ?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ)
    EAIActionReturn AIAction_PerformActionAndWait(const CCreatureActionBase& action, bool stopWhenReplaced);   // 0x0097DB70
};
struct CAIStateGroupBehaviourBaseMethods : public CAIStateGroupBase, CAIStateGroupBehaviourBase {
    CAIBrain* Brain() const { return *(CAIBrain* const*)_pad_0x04; }
    CThingCreatureBase* GetCreature() const { return (CThingCreatureBase*)Brain()->PCreature; }
    unsigned long Random(unsigned long range)
    {
        unsigned long* seed = GetPWorldSeed();
        unsigned long next = *seed * 0x24A1U + 0x24DFU;
        *seed = next;
        unsigned long rotated = GFROR13(next);
        *seed = rotated;
        return rotated % range;
    }
    bool UpdateEmote();
};

bool CAIStateGroupBehaviourBaseMethods::UpdateEmote()
{
    float now = CMainGameComponent::ConvertWFToSeconds((float)GetWorld().GetFrame());
    if (now - TriggerTime > RandomWaitTime + ThisSpeechDuration) {
        CTCTalk* talk;
        Brain()->PCreature->GetTC(TCI_TALK, &talk);
        ThisSpeechDuration = talk->GetCurrentSpeechDuration();
        TriggerTime = now;
        RandomWaitTime = (float)Random(100) * 0.03f + 2.0f;
        if (GFFloatRandom(1.0f, GetPWorldSeed()) < 0.25f) {
            CCharString animation("ST_EMOTE");
            AIAction_PerformActionAndWait(CCreatureAction_PlayAnimation(*GetCreature(), animation,
                CSoundPair(), false, true, false, 0, 0), false);
        }
    }
    return true;
}