// CAIStateGroup_EatAtTable::Eat(CThing*) -- pick the food up from the table, eat in a loop for a random 0..6 seconds, then put the tankard down; false as soon as an action does not succeed
// Leaf: ?Eat@CAIStateGroup_EatAtTable@@IAE_NPAVCThing@@@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Naming wave 18: the global stand-in g_FramesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0096C9A0, length 384 bytes (`ret 4`).
// Callees: CCharString(const char*, long) @ 0x0099EBF0 / ~CCharString @ 0x0099EAE0 ("ST_SAT_EATING_INTO" @ 0x01296DB4,
//          "ST_SAT_EATING_LOOP" @ 0x01296EF8), CCreatureAction_PickUpThingAtTable ctor @ 0x008440C0 (the TU's derived
//          action, vtable 0x01296C9C, has an inline ctor), AIAction_PerformActionAndWait @ 0x0097DB70, ~CBaseIntelligentPointer
//          @ 0x00A01C10, the action base dtor @ 0x00693EF0, GetPWorldSeed @ 0x008FCFD0, GFROR13 @ 0x00497890, GFGetCurrentFrame
//          @ 0x0049D870, CCreatureAction_PlayAnimation ctor @ 0x008424F0, CCreatureAction_StopEatingAtTable ctor @ 0x0096C820.
// Globals: frames per second @ 0x01375550 (int).
// Shape: the pick-up action is the TU's derived class whose inline ctor passes the INTO name as an implicit-conversion
//          temporary (dies before the derived vtable store); each action is a Perform-argument temporary so `!= 2` lands
//          in bl before the destructors. The frame rate is a named local read first (ebx); Random spells the seed update
//          through *seed (`return *seed % range`), which keeps the div ahead of the GFGetCurrentFrame call.
// NF131 (2026-11-20, q5141 / q5021): the stand-in class now derives from the retail engine/CAIStateGroupBase.h (FABLE_RETAIL_CAISTATEGROUPBASE,
//   _MEMBERS, _PERFORMACTION), so its own GetPWorldSeed / AIAction_PerformActionAndWait stand-in declarations go: the calls bind
//   ?GetPWorldSeed@CAIStateGroupBase@@IBEPAKXZ 0x008FCFD0 and ?AIAction_PerformActionAndWait@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@ABVCCreatureActionBase@@_N@Z
//   0x0097DB70 (both PDBs; the action temporaries passed by const reference). The row's own stand-in leaf is unchanged (its PDB class
//   CAIStateGroup_EatAtTable has only a quarantine header; the landed caller 0x0096CD70 already binds the PDB ?Eat@CAIStateGroup_EatAtTable@@IAE_NPAVCThing@@@Z).
// Layout: engine/CAIStateGroupBase.h (PBrain +4). The pick-up action's CIntelligentPointer member sits at +0xA8.
// Naming (NF568, F567-4): the PlayAnimation constructor 0x008424F0 binds its PDB spelling (Ego_r 0x0051CA00 + FableWin 0x01DDEED0)
//   ??0CCreatureAction_PlayAnimation@@QAE@AAVCThingCreatureBase@@ABVCCharString@@ABVCSoundPair@@_N33JJ@Z (was the pointer stand-in); the
//   creature goes by reference as the PDB declares (R489-3).
// Naming (wfr3 C03 u11): the closing action constructor 0x0096C820 binds its PDB spelling
//   ??0CCreatureAction_StopEatingAtTable@@QAE@AAVCThingCreatureBase@@@Z (its own row's self; was the namespaced stand-in
//   N_0096c820::CCreatureAction_PutDownTankard(CThingCreatureBase*)); the creature by reference as the PDB declares (R489-3).
//   CCreatureAction_StopEatingAtTable has no engine header: a rename inside the row-local declaration (R522-7). The row's own
//   stand-in class CAIStateGroupEatAtTableMethods is renamed to its PDB class with Eat protected (self
//   ?Eat@CAIStateGroup_EatAtTable@@IAE_NPAVCThing@@@Z, the spelling the landed caller 0x0096CD70 binds; was ?Eat@CAIStateGroupEatAtTableMethods@@QAE_NPAVCThing@@@Z).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PERFORMACTION
#include "engine/CAIStateGroupBase.h"

class CThing;
class CThingCreatureBase;
class CSoundPair { public:
    long m_first;
    long m_second;
    CSoundPair() : m_first(0), m_second(0) { }
};
class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CCreatureActionBase { public:
    virtual void v00();
    unsigned char _body[0xa4];
    virtual ~CCreatureActionBase();                             // 0x00693EF0
};
#include "engine/NCreatureMode.h"   // EMode
class CCreatureAction_PickUpThingAtTable : public CCreatureActionBase { public:
    CBaseIntelligentPointer PThing;                     // +0xa8
    CCreatureAction_PickUpThingAtTable(CThingCreatureBase& creature, CThing& thing, const CCharString& anim,
        NCreatureMode::EMode mode);                              // 0x008440C0
};
struct CCreatureAction_PickUpFoodAtTable : CCreatureAction_PickUpThingAtTable {   // vtable 0x01296C9C (descriptive name)
    CCreatureAction_PickUpFoodAtTable(CThingCreatureBase* creature, CThing* food)
        : CCreatureAction_PickUpThingAtTable(*creature, *food, "ST_SAT_EATING_INTO", (NCreatureMode::EMode)0x28) { }
    virtual void v00();
};
class CCreatureAction_PlayAnimation : public CCreatureActionBase { public:
    unsigned char _anim[0x0c];
    CCreatureAction_PlayAnimation(CThingCreatureBase& creature, const CCharString& animation,
        const CSoundPair& sound, bool a, bool b, bool c, long d, long e);   // 0x008424F0
};
class CCreatureAction_StopEatingAtTable : public CCreatureAction_PlayAnimation { public:   // no engine header (row-local declaration, R522-7 rename)
    CCreatureAction_StopEatingAtTable(CThingCreatureBase& creature);        // 0x0096C820 ??0CCreatureAction_StopEatingAtTable@@QAE@AAVCThingCreatureBase@@@Z
};
class CAIBrain { public:
    unsigned char _pad[0x18];
    CThingCreatureBase* PCreature;                      // +0x18
};
long __fastcall GFROR13(unsigned long);  // 0x00497890
class CWorld {
public:
    static long __fastcall GetFrame();   // 0x0049D870
};                    // 0x0049D870
class CMainGameComponent {
protected:
    static long ConstantFPS;                             // 0x01375550 ?ConstantFPS@CMainGameComponent@@1JA (protected static)
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }   // Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline)
};

class CAIStateGroup_EatAtTable : public CAIStateGroupBase {   // only a _quarantine header (flat, no members this body needs)
protected:
    CThingCreatureBase* GetCreature() const { return PBrain->PCreature; }
    unsigned long Random(unsigned long range)
    {
        unsigned long* seed = GetPWorldSeed();
        *seed = *seed * 0x24A1U + 0x24DFU;
        *seed = GFROR13(*seed);
        return *seed % range;
    }
    bool Eat(CThing* food);                               // Ego_r / FableWin ?Eat@CAIStateGroup_EatAtTable@@IAE_NPAVCThing@@@Z (protected)
};

bool CAIStateGroup_EatAtTable::Eat(CThing* food)
{
    if (AIAction_PerformActionAndWait(CCreatureAction_PickUpFoodAtTable(GetCreature(), food), false) != 2)
        return false;
    long fps = CMainGameComponent::GetConstantFPS();
    long endFrame = CWorld::GetFrame() + Random(7) * fps;
    do {
        if (AIAction_PerformActionAndWait(CCreatureAction_PlayAnimation(*GetCreature(), "ST_SAT_EATING_LOOP",
                CSoundPair(), false, true, false, 0, 0), false) != 2)
            return false;
    } while (endFrame > CWorld::GetFrame());
    if (AIAction_PerformActionAndWait(CCreatureAction_StopEatingAtTable(*GetCreature()), false) != 2)
        return false;
    return true;
}