// CAIStateGroup_WhisperPotionCombat::DisappearJump() -- jump into the sky, hide at the jump-to position for half a second, then land
// Leaf: ?DisappearJump@CAIStateGroup_WhisperPotionCombat@@IAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Member accesses x/y/z respelled to the PDB X/Y/Z.
// Naming wave 18: the global stand-in g_FramesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0096AF60; SW2 sweep (advisor/0096af60/probe/n3.cpp).
#include "fable_compiler.h"
class CThingCreatureBase;
#include "engine/C3DVector.h"
struct CThingGraphic {
    virtual void g00();
    virtual void g01();
    virtual void g02();
    virtual void g03();
    virtual void g04();
    virtual void g05();
    virtual void g06();
    virtual void g07();
    virtual void g08();
    virtual void g09();
    virtual void g10();
    virtual void g11();
    virtual void g12();
    virtual void g13();
    virtual void g14();
    virtual void g15();
    virtual void g16();
    virtual void g17();
    virtual void g18();
    virtual void g19();
    virtual void g20();
    virtual void g21();
    virtual void g22();
    virtual void g23();
    virtual void g24();
    virtual void g25();
    virtual void g26();
    virtual void g27();
    virtual void g28();
    virtual void g29();
    virtual void SetPosition(const C3DVector* pos);     // slot 30 (+0x78)
    virtual void g31();
    virtual void g32();
    virtual void g33();
    virtual void g34();
    virtual void g35();
    virtual void g36();
    virtual void g37();
    virtual void g38();
    virtual void g39();
    virtual void g40();
    virtual void g41();
    virtual void g42();
    virtual void SetFlags(long flags);          // slot 43 (+0xac)
    virtual void Restore();                     // slot 44 (+0xb0)
};
class CThing { public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void SetActive(bool active);        // slot 28 (+0x70)
    unsigned char _pad04[0x60 - 0x04];
    CThingGraphic* PGraphic;                    // +0x60
    unsigned char _pad64[0x91 - 0x64];
    unsigned char m_flags91;                    // +0x91 bit 0: dead
};
class CBaseObject;
class CBaseObjectPointer;
class CBaseIntelligentPointer {                       // vtable 0x0129C95C (Ego_r: vptr + PData, 8 bytes)
public:
    CBaseIntelligentPointer();                           // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                  // 0x00A01C10
    CBaseObject* GetPItem() const;                       // 0x00A01B50
    void SetPItem(CBaseObject* item);                    // 0x00A01B90
private:
    CBaseObjectPointer* PData;                           // +0x04
};
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {        // CIntelligentPointer<CThing> (vtable 0x01238C6C)
public:

public:
    T* GetPItem() const { return reinterpret_cast<T*>(CBaseIntelligentPointer::GetPItem()); }
public:
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem(reinterpret_cast<CBaseObject*>(item)); }
};
class CCharString { public:
    void* m_pData;
    CCharString(const char* text, long length = -1);    // 0x0099EBF0
    ~CCharString();                                 // 0x0099EAE0
};
class CSoundPair { public:
    long m_first;
    long m_second;
    CSoundPair() : m_first(0), m_second(0) { }
};
class CCreatureActionBase { public:
    virtual void v00();
    unsigned char _body[0xa4];
    ~CCreatureActionBase();                         // 0x00693EF0
};
class CCombatActionBase : public CCreatureActionBase { public:
    unsigned char _combat[0x114 - 0xa8];
    CCombatActionBase(CThingCreatureBase& creature, CThing& target, long action, const CSoundPair& sound);   // 0x00857F30
    virtual ~CCombatActionBase();                           // 0x0062E900
    void SetCombatAnimation(const CCharString& name);          // 0x008574D0
};
class CCreatureAction_WhisperJumpIntoSky : public CCombatActionBase { public:   // vtable 0x012969E4
    virtual void v00();
    FABLE_FORCEINLINE CCreatureAction_WhisperJumpIntoSky(CThingCreatureBase* creature, CThing* target)
        : CCombatActionBase(*creature, *target, 0x96, CSoundPair()) { SetCombatAnimation("JUMP_INTO_SKY"); }
};
struct CCreatureAction_WhisperLand : CCombatActionBase {   // ctor 0x008CCBD0
    CCreatureAction_WhisperLand(CThingCreatureBase* creature);
};
struct CThingCreature : CThing { };
class CAIBrain { public:
    unsigned char _pad[0x18];
    CThingCreature* PCreature;                      // +0x18
};
class CWorld { public:
    static long __fastcall GetFrame();                    // 0x0049D870
};
class CMainGameComponent {
protected:
    static long ConstantFPS;                             // 0x01375550 ?ConstantFPS@CMainGameComponent@@1JA (protected static)
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }   // Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline)
};
enum EAIActionReturn { };
class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    CAIBrain* PBrain;                           // +0x04
    long ScriptAIPriority;                      // +0x08
    void* Name_PStringData;                     // +0x0c
    unsigned char Terminated;                   // +0x10
    unsigned char Priority;
    unsigned char Enabled;
    unsigned char _pad_0x13;
protected:
    bool IsStopping() const;                          // 0x008FD010 (Ego_r.pdb protected const)
public:
    void Terminate();                           protected: // 0x008FCF40
    EAIActionReturn AIAction_PerformActionAndWait(const CCreatureActionBase& action, bool b); public:   protected: // 0x0097DB70
    EAIActionReturn AIAction_DoNothing(); public:                  // 0x0097E200
protected:
    CWorld& GetWorld() const;   // 0x008FCFC0 (Ego_r.pdb ?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ)
};
template <class T> struct vector { T* _M_start; T* _M_finish; T* _M_end_of_storage; };
struct CAIStateGroup_WhisperPotionCombat : CAIStateGroupBase {
    CIntelligentPointer<CThing> PTarget;           // +0x14
    vector<CIntelligentPointer<CThing> > TrapThings;    // +0x1c
    long FrameLastRun;                          // +0x28
    C3DVector Jump_to_pos;                      // +0x2c
    CThingCreatureBase* GetCreature() const { return (CThingCreatureBase*)PBrain->PCreature; }
    protected:
    void DisappearJump();
    public:
    bool JumpIntoSky();
};

FABLE_FORCEINLINE bool CAIStateGroup_WhisperPotionCombat::JumpIntoSky()
{
    long result;
    do {
        if (PTarget.GetPItem() == 0 || (PTarget.GetPItem()->m_flags91 & 1))
            return false;
        CCreatureAction_WhisperJumpIntoSky action(GetCreature(), PTarget.GetPItem());
        result = AIAction_PerformActionAndWait(action, false);
    } while (!IsStopping() && result != 2);
    if (IsStopping())
        return false;
    return true;
}

void CAIStateGroup_WhisperPotionCombat::DisappearJump()
{
    if (!JumpIntoSky()) {
        Terminate();
        return;
    }
    PBrain->PCreature->PGraphic->SetPosition(&Jump_to_pos);
    PBrain->PCreature->SetActive(false);
    PBrain->PCreature->PGraphic->SetFlags(0x20);
    long start = GetWorld().GetFrame();
    long now;
    do {
        AIAction_DoNothing();
        now = GetWorld().GetFrame();
    } while (!IsStopping() && (float)(now - start) < (float)CMainGameComponent::GetConstantFPS() * 0.5f);
    PBrain->PCreature->PGraphic->Restore();
    PBrain->PCreature->SetActive(true);
    AIAction_PerformActionAndWait(CCreatureAction_WhisperLand(GetCreature()), false);
}