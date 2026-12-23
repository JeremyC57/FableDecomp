// CCreatureAction_DragonFlyInto::Initialise() -- animation FLY_INTO, base Initialise, restart the running time; when the
// action has a single animation set, start it at the fraction of the delay-to-total window already run; when the dragon
// has a creature-mode manager, add a CModeDragonFlying over MovementPoints from PreviousPoint (or the first point) at Speed
// Leaf: ?Initialise@CCreatureAction_DragonFlyInto@@UAEXXZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Naming wave 18: the global stand-in g_framesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Naming (NF144, 2026-11-20; q6408): the local CModeBase / CCountedModePointer / CTCCreatureModeManager stand-ins replaced by the shared
//   engine/CTCCreatureModeManager.h (ADDMODEPOINTER, nested CModeBase) + engine/CCountedPointer.h (CALLED_CTOR); 0x0073ACC0 now binds the Ego_r.pdb
//   ?AddMode@CTCCreatureModeManager@@QAE_NV?$CCountedPointer@VCModeBase@CTCCreatureModeManager@@@@@Z (was ...QAE_NUCCountedModePointer@@@Z) and
//   0x00718A00 the FableWin.pdb ??0?$CCountedPointer@VCModeBase@CTCCreatureModeManager@@@@QAE@PAVCModeBase@CTCCreatureModeManager@@@Z (was
//   ??0CCountedModePointer@@QAE@PAUCModeBase@@@Z). The header-less mode class keeps its token and its constructor spelling, now on the shared
//   CModeBase (the landed 0x0096DBC0 shape).
#define FABLE_RETAIL_CCOUNTEDPOINTER_CALLED_CTOR
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_ADDMODEPOINTER
class CTCBase;
#include "engine/C3DVector.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
struct CTCPhysicsBase {                                 // the thing's physics body at +0x60
#define VF(n) virtual void v##n();
#define VF10(p) VF(p##0) VF(p##1) VF(p##2) VF(p##3) VF(p##4) VF(p##5) VF(p##6) VF(p##7) VF(p##8) VF(p##9)
    VF10(0) VF10(1) VF10(2) VF(30)
    virtual void SetPosition(const C3DVector& position);   // slot 31 (+0x7c)
    VF(32) VF(33) VF(34) VF(35)
    virtual void SetFlying(bool flying);              // slot 36 (+0x90)
};

class CAnimSet { public:
    unsigned char _pad[0x1c];
    float StartFraction;                              // +0x1c
    float CurrentFraction;                            // +0x20
};
class CThingCreatureBase;
namespace { CAnimSet* __fastcall GetPActionAnimSet(CThingCreatureBase& creature, long action); }   // 0x008F4AA0 (file-local)
class CAnimationEntry { public: long BankIndex; };
class CMainGameComponent {
protected:
    static long ConstantFPS;                             // 0x01375550 ?ConstantFPS@CMainGameComponent@@1JA (protected static)
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }   // Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline)
};

struct C3DVectorVector {                              // STLport vector<C3DVector>, 12 bytes in retail
    C3DVector* _M_start;
    C3DVector* _M_finish;
    C3DVector* _M_end_of_storage;
    C3DVector* begin() { return _M_start; }
    C3DVector& operator[](long i) { return _M_start[i]; }
    C3DVector* insert(C3DVector* where, const C3DVector& value);   // 0x007653B0
};

struct SCountBlock {
    long m_references;
    void (__fastcall* m_pfnDestroy)(void*);
    void* m_pObject;
};
class CCreatureActionBase;
struct CCountedActionPointer {                        // CCountedPointer<CCreatureActionBase>
    CCreatureActionBase* m_pObject;
    SCountBlock* m_pCount;
    CCountedActionPointer(const CCountedActionPointer& other) : m_pObject(other.m_pObject), m_pCount(other.m_pCount)
    {
        if (m_pCount)
            ++m_pCount->m_references;
    }
    ~CCountedActionPointer();
};
#include "engine/CTCCreatureModeManager.h"
struct CModeDragonFlying : CTCCreatureModeManager::CModeBase {
    CModeDragonFlying(CThing* creature, const C3DVectorVector& path, const C3DVector& pos, float speed,
                      CCountedActionPointer action);  // 0x008E1150
    virtual unsigned long GetType() const;
    unsigned char _body[0x94 - 0x1c];                  // sizeof = 0x94
};

class CBaseObject;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CCombatActionBase { public:                            // retail sizeof 0x114
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual long GetAnimDelayTime();                  // slot 6 (+0x18)
    VF(07) VF(08) VF(09) VF10(1) VF10(2) VF10(3) VF10(4) VF10(5) VF(60) VF(61)
    virtual float GetStartRunningTimeSeconds();       // slot 62 (+0xf8)
    unsigned char _pad04[4];
    CBaseIntelligentPointer PCreature;                // +0x08
    long TotalTime;                                   // +0x10
    unsigned char _pad14[0x40 - 0x14];
    float RunningTimeSeconds;                         // +0x40
    unsigned char _pad44[0x74 - 0x44];
    CAnimationEntry* PAnimEntry;                      // +0x74
    unsigned char _pad78[0x114 - 0x78];
    void SetCombatAnimation(const CCharString& name);   // 0x008574D0
    virtual void Initialise();                                // 0x00857520
    CThing* GetCreature() const { return ((CThing*)PCreature.GetPItem()); }
};
struct CCreatureAction_DragonFlyInto : CCombatActionBase {
    C3DVector             Dest;                       // +0x114 (PDB +0x12C)
    C3DVector             StartPos;                   // +0x120
    C3DVector             PreviousPoint;              // +0x12C
    C3DVectorVector       MovementPoints;             // +0x138
    float                 Speed;                      // +0x144
    bool                  UsePreviousPoint;           // +0x148
    CCountedActionPointer PEndAction;                 // +0x14C
    void Initialise();
};

void CCreatureAction_DragonFlyInto::Initialise()
{
    {
        CCharString name("FLY_INTO");
        SetCombatAnimation(name);
    }
    CCombatActionBase::Initialise();
    RunningTimeSeconds = GetStartRunningTimeSeconds();
    CAnimSet* set = GetPActionAnimSet(*(CThingCreatureBase*)PCreature.GetPItem(), PAnimEntry->BankIndex);
    float fps = (float)CMainGameComponent::GetConstantFPS();
    if (set) {
        float delay = GetAnimDelayTime() / fps;
        float fraction = (RunningTimeSeconds - delay) / (TotalTime / fps - delay);
        if (fraction < 0.0f)
            fraction = 0.0f;
        else if (fraction > 1.0f)
            fraction = 1.0f;
        set->StartFraction = fraction;
        set->CurrentFraction = fraction;
    }
    CTCCreatureModeManager* modes;
    if (((CThing*)PCreature.GetPItem())->GetTC(TCI_ENTITY_MODE_MANAGER, &modes)) {
        if (!UsePreviousPoint)
            PreviousPoint = MovementPoints[0];
        modes->AddMode(CCountedPointer<CTCCreatureModeManager::CModeBase>(new CModeDragonFlying(GetCreature(), MovementPoints, PreviousPoint, Speed, PEndAction)));
    }
}
