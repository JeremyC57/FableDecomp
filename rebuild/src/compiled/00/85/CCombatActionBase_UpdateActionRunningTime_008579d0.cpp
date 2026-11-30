// CCombatActionBase::UpdateActionRunningTime() -- while a scripted camera runs on a camera point, advance the running time scaled by the point's speed and drive bullet time; otherwise the base update
// Leaf: ?UpdateActionRunningTime@CCombatActionBase@@UAEXXZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local stand-in map class (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 004365b0: ?LowerBound@CInterfaceMap@@QBEPAUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QBEPBU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Naming wave 18: the global stand-in g_framesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) @ 0x008579D0, 416 bytes, plain `ret` (virtual).
// Callees: CCreatureActionBase::GetPWorld @ 0x00692940, the current game camera (world +0x34) slot 9 (+0x24, its camera
//   manager by out pointer), CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CGameCameraManager::IsUsingScriptedCameraMode
//   @ 0x00697AE0, CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound (const copy) @ 0x004365B0, the interface-0x3F component
//   slot 28 (+0x70, its point type), virtual GetAnimDelayTime (slot 6) / GetAnimIndex (slot 7),
//   CTCAnimationComplex::GetAnimDuration(long) @ 0x006627F0 (result dropped), CBulletTimeManager::IsTimeForFullUpdate
//   @ 0x004C6060, SetBulletTimeSlowdownMultiplier(long, CCombatActionBase*, float) @ 0x004C6170, __ftol2 @ 0x00BFEA70,
//   CCreatureActionBase::UpdateActionRunningTime @ 0x00692480.
// Globals: frames per second @ 0x01375550; float pool 1.0f @ 0x0122DED8, 1e-4f @ 0x0129BA3C.
// Layout (retail): CCreatureActionBase is 0xA8 bytes: PCreature +0x08, RunningTimeSeconds +0x40,
//   LastRunningTimeSeconds +0x44; CCombatActionBase PCameraPoint +0xB0 (PDB 0xBC - 0x0C), the strike-interrupt time
//   +0xC4 (PDB StrikeEventInterruptTime 0xD8 - 0x14); CWorld PCurrentGameCamera +0x34, bullet-time manager +0x68;
//   CThing dead flag byte +0x91 bit 0, interface bitset +0x20, interface map +0x44.
// Shape: the point component is fetched through an out-parameter GetInterface left unset when absent; the scripted
//   point is a second uninitialised local in the same frame word.
// Shape (LowerBound): the CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound instantiation is defined in this TU (noinline),
//   as retail compiled it in the caller's TU; with its body visible VC7.1 packs the lookup keys and temporaries as retail.
// agentNF164 (q5102): CCreatureActionBase::GetWorld 0x00692940 takes its PDB spelling ?GetWorld@CCreatureActionBase@@IAEAAVCWorld@@XZ (Ego_r.pdb +
//   FableWin.pdb protected, CWorld& return; engine/CCreatureActionBase.h FABLE_RETAIL_CCREATUREACTIONBASE_ACCESSORS), respelled in place on this
//   row's local CCreatureActionBase (was ?GetPWorld@CCreatureActionBase@@QAEPAVCWorld@@XZ).
// NF514 (R513-3 step 0, with the base self 0x00692480): the local CCreatureActionBase declares UpdateActionRunningTime virtual (its
//   PDB letter, slot 53), so the qualified base call binds ?UpdateActionRunningTime@CCreatureActionBase@@UAEXXZ (was the non-virtual
//   QAE stand-in) and this override's self becomes its PDB ?UpdateActionRunningTime@CCombatActionBase@@UAEXXZ (R507-1: two selves).
//   The local model emits no vftable (no constructor or destructor in this TU). Bytes unchanged.
#include "fable_compiler.h"
class CTCBase;

enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;


class CThing { public:
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];                 // +0x20
    CInterfaceMap m_interfaces;                     // +0x44
    unsigned char _pad54[0x3d];
    unsigned char m_flags91;                        // +0x91 bit 0: dead
    template <class T> FABLE_FORCEINLINE void GetInterface(long type, T** out)
    {
        if (m_presentBits[type >> 5] & (1UL << (type & 31))) {
            long key = type;
            const CInterfaceMap* map = &m_interfaces;
            const CInterfaceMap::value_type* it = map->LowerBound((const ETCInterfaceType&)key);
            *out = (T*)(it == map->end() || type < it->first ? map->end() : it)->second;
        }
    }
};

struct CTCCameraPoint {                             // interface 0x3F component
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27();
    virtual long GetPointType();                    // slot 28 (+0x70)
    unsigned char _pad04[0xbc - 4];
    float m_speed;                                  // +0xbc
};

class CGameCameraManager { public:
public:
    bool IsUsingScriptedCameraMode() const;   // 0x00697AE0
};

struct CGameCamera {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08();
    virtual bool GetCameraManager(CGameCameraManager** out);   // slot 9 (+0x24)
};

class CBulletTimeManager { public:
    unsigned char _pad0[4];
    long m_active;                                  // +0x04
    unsigned char _pad8[4];
    bool m_slowing;                                 // +0x0c
    FABLE_FORCEINLINE bool IsRunning() const { return m_slowing || m_active != 0; }
    bool IsTimeForFullUpdate() const;               // 0x004C6060 ?IsTimeForFullUpdate@CBulletTimeManager@@QBE_NXZ (Ego_r / FableWin const; NF108 q4760)
    // NF108 (q5099 follow-up): Ego_r.pdb / FableWin.pdb ?SetBulletTimeSlowdownMultiplier@CBulletTimeManager@@QAEXJPAXM@Z (the key is a void*).
    void SetBulletTimeSlowdownMultiplier(long frames, void* source, float multiplier);   // 0x004C6170
};

class CWorld { public:
    unsigned char _pad0[0x34];
    CGameCamera* PCurrentGameCamera;                // +0x34
    unsigned char _pad38[0x68 - 0x38];
    CBulletTimeManager* PBulletTime;                // +0x68
    CGameCamera* GetCurrentGameCamera() const { return PCurrentGameCamera; }
    CBulletTimeManager* GetBulletTime() const { return PBulletTime; }
};

class CThingCreatureBase { public:
    float GetAnimDuration(long animIndex) const;    // 0x006627F0 (NF115, PRIORITY q3885: the PDB const member ?GetAnimDuration@CThingCreatureBase@@QBEMJ@Z)
};

class CBaseObject;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
struct CCreaturePointer : CBaseIntelligentPointer {
    CThingCreatureBase* GetPItem() const { return (CThingCreatureBase*)CBaseIntelligentPointer::GetPItem(); }   // inline over 0x00A01B50
};

class CMainGameComponent {
protected:
    static long ConstantFPS;                             // 0x01375550 ?ConstantFPS@CMainGameComponent@@1JA (protected static)
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }   // Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline)
};

class CCreatureActionBase { public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual long GetAnimDelayTime();                // slot 6 (+0x18)
    virtual long GetAnimIndex();                    // slot 7 (+0x1c)
    unsigned char _pad04[4];
    CCreaturePointer PCreature;                     // +0x08
    unsigned char _pad10[0x40 - 0x10];
    float RunningTimeSeconds;                       // +0x40
    float LastRunningTimeSeconds;                   // +0x44
    unsigned char _pad48[0xa8 - 0x48];
protected:
    CWorld& GetWorld();                             // 0x00692940 (Ego_r / FableWin protected IAE; NF164 q5102)
public:
    virtual void UpdateActionRunningTime();         // 0x00692480 slot 53 (Ego_r / FableWin ?UpdateActionRunningTime@CCreatureActionBase@@UAEXXZ)
};

class CCombatActionBase : public CCreatureActionBase { public:
    unsigned char _pada8[8];
    CBaseIntelligentPointer PCameraPoint;           // +0xb0
    unsigned char _padb8[0xc4 - 0xb8];
    float m_scriptedTime;                           // +0xc4
    virtual void UpdateActionRunningTime();         // slot 53 override (Ego_r / FableWin ?UpdateActionRunningTime@CCombatActionBase@@UAEXXZ)
};

void CCombatActionBase::UpdateActionRunningTime()
{
    CGameCameraManager* cameraManager;
    if (GetWorld().GetCurrentGameCamera()->GetCameraManager(&cameraManager)
        && PCameraPoint.GetPItem() != 0
        && !(((CThing*)PCameraPoint.GetPItem())->m_flags91 & 1)
        && cameraManager->IsUsingScriptedCameraMode()) {
        CTCCameraPoint* point;
        ((CThing*)PCameraPoint.GetPItem())->GetInterface(0x3f, &point);
        CTCCameraPoint* scripted;
        if (point->GetPointType() == 7)
            scripted = point;
        float speed = scripted->m_speed;
        long framesPerSecond = CMainGameComponent::GetConstantFPS();
        float fps = (float)framesPerSecond;
        float delay = (float)GetAnimDelayTime() / fps;
        CThingCreatureBase* creature = PCreature.GetPItem();
        creature->GetAnimDuration(GetAnimIndex());
        RunningTimeSeconds = (m_scriptedTime - delay) * speed + delay;
        float step = RunningTimeSeconds - LastRunningTimeSeconds;
        float frameTime = 1.0f / framesPerSecond;
        if (step > 0.0001f) {
            if (!GetWorld().PBulletTime->IsRunning() || GetWorld().PBulletTime->IsTimeForFullUpdate()) {
                long frames = (long)(1.0f / (step / frameTime));
                if (frames < 1)
                    frames = 1;
                GetWorld().GetBulletTime()->SetBulletTimeSlowdownMultiplier(frames, this, 0.5f);
            }
        }
        return;
    }
    CCreatureActionBase::UpdateActionRunningTime();
}