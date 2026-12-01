// CAIStateGroup_GoToPub::PayMoney() -- find the barman through the bar's tavern component, ask him for payment and wait up to 20 seconds for his reply; on reply play PAY_AT_BAR and send the paid message, else withdraw the request and send the gave-up message; the bar point is released on every path past the barman lookup
// Leaf: ?PayMoney@CAIStateGroup_GoToPub@@IAE_NXZ
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Naming wave 18: the global stand-in g_framesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0094A840, length 637 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer ctor @ 0x00A01B10 / GetPItem @ 0x00A01B50 / SetPItem @ 0x00A01B90 / dtor @ 0x00A01C10,
// CVectorMap::LowerBound @ 0x0040F020, FreeBarPoint @ 0x00949320, CAIStateGroupBase::GetPWorld @ 0x008FCFC0 / IsStopping
// @ 0x008FD010 / AIAction_PerformActionAndWait @ 0x0097DB70, CMessageEventManager::AddMessage @ 0x00687540 / RemoveMessage
// @ 0x00493B5B, CWorld::GetWorldFrame @ 0x0049D870, GetPaymentRequestReplyMessage @ 0x00947E20, CCharString ctor
// @ 0x0099EBF0 / dtor @ 0x0099EAE0, CCreatureAction_PlayAnimation ctor @ 0x008424F0, ~CCreatureActionBase @ 0x00693EF0.
// Shape: every message call evaluates its non-trivial arguments (barman, creature, a named zero position) into registers
// before the world call, so they are named locals ahead of a named world / manager local; the barman copy is an inline
// by-value GetBarman (temporary CIntelligentPointer, vtable 0x0123E7E0).
// Layout: Ego_r.pdb CAIStateGroup_GoToPub PBar +0x1c, PBarman +0x2c, BarIndex +0x9c; CTCTavernBar (0xb9) Barman +0x18
// (retail STLport vector 12 bytes); CWorld +0x60 message event manager.
// Name fix (agentNF5 2026-11-10): CMessageEventManager::AddMessage 0x00687540 is ?AddMessage@CMessageEventManager@@QAEPAVCMessageEvent@@W4EMessageEventType@@KABVC3DVector@@PAVCThing@@2MMJ@Z (Ego_r.pdb / FableWin.pdb): EMessageEventType, a const C3DVector reference, CMessageEvent* result.
// Naming (NF568, F567-4): the PlayAnimation constructor 0x008424F0 binds its PDB spelling (Ego_r 0x0051CA00 + FableWin 0x01DDEED0)
//   ??0CCreatureAction_PlayAnimation@@QAE@AAVCThingCreatureBase@@ABVCCharString@@ABVCSoundPair@@_N33JJ@Z (was the pointer stand-in); the
//   creature goes by reference as the PDB declares (R489-3).
enum EMessageEventType;                            // MS forward enum (CMessageEventManager::AddMessage 0x00687540 takes it)
#include "fable_compiler.h"
#include "engine/C3DVector.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
class CSoundPair { public:
    long m_first;
    long m_second;
    CSoundPair() : m_first(0), m_second(0) { }
};
class CTCBase;

#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CThingCreatureBase : public CThing { public: };
class CThingAICreature;
class CThingObject;
class CThingBuilding;
class CBaseObject;
struct CBaseIntelligentPointer {
    virtual void v00();
    CThing* m_pItem;
    CBaseIntelligentPointer();                         // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                        // 0x00A01C10
    CBaseObject* GetPItem() const;                          // 0x00A01B50
    void SetPItem(CBaseObject*a0);                 // 0x00A01B90
};
template<class T> class CIntelligentPointer : public CBaseIntelligentPointer { public:
    virtual void v00();
    FABLE_FORCEINLINE CIntelligentPointer() { }
    FABLE_FORCEINLINE CIntelligentPointer(const CIntelligentPointer& other) { SetPItem((CBaseObject*)(((CThing*)other.GetPItem()))); }
    FABLE_FORCEINLINE CIntelligentPointer& operator=(const CIntelligentPointer& other) { CThing* item = ((CThing*)other.GetPItem()); SetPItem((CBaseObject*)item); return *this; }
};
class CTCTavernBar { public:                                  // interface 0xb9
    unsigned char _pad0[0x18];
    CIntelligentPointer<CThingAICreature> Barman;      // +0x18
    CIntelligentPointer<CThingAICreature> GetBarman() const { return Barman; }
};
class CCreatureActionBase { public:
    virtual void v00();
    unsigned char _body[0xa4];
    virtual ~CCreatureActionBase();                            // 0x00693EF0
};
class CCreatureAction_PlayAnimation : public CCreatureActionBase { public:
    unsigned char _anim[0x0c];
    CCreatureAction_PlayAnimation(CThingCreatureBase& creature, const CCharString& animation,
        const CSoundPair& sound, bool a, bool b, bool c, long d, long e);   // 0x008424F0
};
class CMessageEvent;
class CMessageEventManager { public:
    CMessageEvent* AddMessage(EMessageEventType type, unsigned long distance, const C3DVector& pos, CThing* source, CThing* target, float a, float b, long index);   // 0x00687540
    void RemoveMessage(const CMessageEvent* message);   // 0x00493B5B
};
class CWorld { public:
    unsigned char _pad0[0x60];
    CMessageEventManager* MessageEventManager;         // +0x60
    static long __fastcall GetFrame();            // 0x0049D870
};
class CMainGameComponent {
protected:
    static long ConstantFPS;                             // 0x01375550 ?ConstantFPS@CMainGameComponent@@1JA (protected static)
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }   // Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline)
};
class CAIBrain { public:
    unsigned char _pad[0x18];
    CThingCreatureBase* PCreature;                     // +0x18
};
enum EAIActionReturn { };
class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    CAIBrain* PBrain;                                  // +0x04
    unsigned char _pad08[0x0c];
    CThingCreatureBase* GetCreature() const { return PBrain->PCreature; }
protected:
    CWorld& GetWorld() const;                               // 0x008FCFC0 ?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ (Ego_r/FableWin, protected; agentNF16: was GetPWorld)
public:
protected:
    bool IsStopping() const;                                 // 0x008FD010 (Ego_r.pdb protected const)
    EAIActionReturn AIAction_PerformActionAndWait(const CCreatureActionBase& action, bool wait); public:   // 0x0097DB70
};
struct CAIStateGroup_GoToPub : CAIStateGroupBase {
    CIntelligentPointer<CThingBuilding> PPub;          // +0x14
    CIntelligentPointer<CThingObject> PBar;            // +0x1c
    CIntelligentPointer<CThingObject> PTable;          // +0x24
    CIntelligentPointer<CThingAICreature> PBarman;     // +0x2c
    unsigned char _pad34[0x9c - 0x34];
    long BarIndex;                                     // +0x9c
    protected:
    void FreeBarPoint();
    public:
                               // 0x00949320
    protected:
    bool GetPaymentRequestReplyMessage();
    public:
              // 0x00947E20
    protected:
    bool PayMoney();
    public:
};

bool CAIStateGroup_GoToPub::PayMoney()
{
    if (((CThing*)PBarman.GetPItem()) == 0) {
        CTCTavernBar* bar;
        ((CThing*)PBar.GetPItem())->GetTC(TCI_TAVERN_BAR, &bar);
        PBarman = bar->GetBarman();
        if (((CThing*)PBarman.GetPItem()) == 0) {
            FreeBarPoint();
            return false;
        }
    }
    CMessageEvent* request;
    {
        CThing* barman = ((CThing*)PBarman.GetPItem());
        CThingCreatureBase* creature = GetCreature();
        C3DVector pos(0.0f, 0.0f, 0.0f);
        CMessageEventManager* messages = GetWorld().MessageEventManager;
        request = messages->AddMessage((EMessageEventType)(0x30), 1000, pos, creature, barman, 0.0f, 0.0f, BarIndex);
    }
    long fps = CMainGameComponent::GetConstantFPS();
    long timeout = CWorld::GetFrame() + fps * 20;
    while (!GetPaymentRequestReplyMessage()) {
        if (CWorld::GetFrame() > timeout || IsStopping()) {
            {
                CWorld* world = &GetWorld();
                world->MessageEventManager->RemoveMessage(request);
            }
            CThing* barman = ((CThing*)PBarman.GetPItem());
            CThingCreatureBase* creature = GetCreature();
            C3DVector pos(0.0f, 0.0f, 0.0f);
            CWorld* world = &GetWorld();
            world->MessageEventManager->AddMessage((EMessageEventType)(0x31), 1000, pos, creature, barman, 0.0f, 0.0f, BarIndex);
            FreeBarPoint();
            return false;
        }
    }
    AIAction_PerformActionAndWait(CCreatureAction_PlayAnimation(*GetCreature(), "PAY_AT_BAR", CSoundPair(), false, true,
                                                                 false, 0, 0), false);
    {
        CThingCreatureBase* creature = GetCreature();
        C3DVector pos(0.0f, 0.0f, 0.0f);
        CMessageEventManager* messages = GetWorld().MessageEventManager;
        messages->AddMessage((EMessageEventType)(0x30), 1000, pos, creature, ((CThing*)PBarman.GetPItem()), 0.0f, 0.0f, 0);
    }
    FreeBarPoint();
    return true;
}