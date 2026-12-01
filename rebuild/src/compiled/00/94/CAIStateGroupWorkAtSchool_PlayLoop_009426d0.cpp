// Leaf: ?PlayLoop@CAIStateGroup_WorkAtSchool@@IAE_NMABVCCharString@@00@Z
// CAIStateGroup_WorkAtSchool::PlayLoop(float, const CCharString&, const CCharString&, const CCharString&) -- play the into animation, repeat the loop animation until `duration` seconds have passed, then the out-of animation; false as soon as one of them does not complete
// Naming wave 18: the global stand-in g_FrameRate (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009426D0, length 322 bytes (`ret 10h`, bool). Called by the landed CrouchAndTalk
//          @ 0x00942820 / Teach / StandAndTalk wrappers.
// Callees: CWorld::GetFrame @ 0x0049D870 (static; manifest "GFGetPreMainMemoryUsed"), _ftol @ 0x00BFEA70, the CCreatureAction_
//          PlayAnimation ctor @ 0x008424F0 (creature, name, sound pair, five flags; the outer call's `false` is pushed first), CAIStateGroupBase::AIAction_
//          PerformActionAndWait @ 0x0097DB70, ~CCreatureActionBase @ 0x00693EF0; data: the frame rate @ 0x01375550.
// Shape: the frame rate is read into a local before GetWorldFrame (its slot is later reused by the end frame, which VC keeps
//          in ebp and spills); the end frame is `(long)(rate * duration + frame)` (VC7.1 evaluates the right operand of a
//          float `+` first, so the source lists the product first to get retail's `fild frame ; fild rate ; fmul`); each
//          animation is an action temporary built in an `if (... != 2) return false;` test (sound pair zeroed in the
//          dead frame slot; the `!= 2` result lands in bl before the destructor); the middle one runs in a rotated
//          `while (GetWorldFrame() < end)`; the function ends `return true;` after the third test, so VC returns
//          through `test bl,bl ; sete al` and lays the shared false exit right after the first test (a final
//          `return !failed;` puts it after the `sete al` exit).
// Layout: engine/CAIStateGroup_WorkAtSchool.h layout (no members used) over the landed CAIStateGroupBase model;
//          CCreatureAction_PlayAnimation is 0xb4 bytes (base 0xa8 + 0xc), as in the landed Wander/ChickenWander rows.
// Naming (NF568, F567-4): the PlayAnimation constructor 0x008424F0 binds its PDB spelling (Ego_r 0x0051CA00 + FableWin 0x01DDEED0)
//   ??0CCreatureAction_PlayAnimation@@QAE@AAVCThingCreatureBase@@ABVCCharString@@ABVCSoundPair@@_N33JJ@Z (was the pointer stand-in); the
//   creature goes by reference as the PDB declares (R489-3).
class CThingCreatureBase;
class CCharString { public: void* PStringData; };

class CSoundPair { public:
    long m_first;
    long m_second;
    CSoundPair() : m_first(0), m_second(0) { }
};
class CCreatureActionBase { public:
    virtual void v00();
    unsigned char _body[0xa4];
    virtual ~CCreatureActionBase();                     // 0x00693EF0
};
class CCreatureAction_PlayAnimation : public CCreatureActionBase { public:
    unsigned char _anim[0x0c];
    CCreatureAction_PlayAnimation(CThingCreatureBase& creature, const CCharString& animation, const CSoundPair& sound,
        bool a, bool b, bool c, long d, long e);   // 0x008424F0
};

class CWorld { public:
    static long __fastcall GetFrame();                // 0x0049D870
};
class CMainGameComponent {
protected:
    static long ConstantFPS;                             // 0x01375550 ?ConstantFPS@CMainGameComponent@@1JA (protected static)
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }   // Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline)
};

class CAIBrain { public:
    unsigned char _pad[0x18];
    CThingCreatureBase* PCreature;              // +0x18
};

enum EAIActionReturn { };
class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    CAIBrain* PBrain;                           // +0x04
    long ScriptAIPriority;                      // +0x08
    void* Name_PStringData;                     // +0x0c
    unsigned char Terminated;                   // +0x10
    unsigned char Priority;                     // +0x11
    unsigned char Enabled;                      // +0x12
    unsigned char _pad_0x13;
    CThingCreatureBase* GetCreature() const { return PBrain->PCreature; }
    protected: EAIActionReturn AIAction_PerformActionAndWait(const CCreatureActionBase& action, bool stopWhenReplaced); public:   // 0x0097DB70
};

struct CAIStateGroup_WorkAtSchool : CAIStateGroupBase {
    protected:
    bool PlayLoop(float duration, const CCharString& into, const CCharString& loop, const CCharString& outOf);
    public:
};

bool CAIStateGroup_WorkAtSchool::PlayLoop(float duration, const CCharString& into, const CCharString& loop, const CCharString& outOf)
{
    long rate = CMainGameComponent::GetConstantFPS();
    long frame = CWorld::GetFrame();
    long endFrame = (long)((float)rate * duration + (float)frame);
    if (AIAction_PerformActionAndWait(CCreatureAction_PlayAnimation(*GetCreature(), into, CSoundPair(),
        false, true, false, 0, 0), false) != 2)
        return false;
    while (CWorld::GetFrame() < endFrame) {
        if (AIAction_PerformActionAndWait(CCreatureAction_PlayAnimation(*GetCreature(), loop, CSoundPair(),
            false, true, false, 0, 0), false) != 2)
            return false;
    }
    if (AIAction_PerformActionAndWait(CCreatureAction_PlayAnimation(*GetCreature(), outOf, CSoundPair(),
        false, true, false, 0, 0), false) != 2)
        return false;
    return true;
}