// CAIStateGroup_SeekEnemy::IsRunnable() -- runnable for a live enemy the creature is willing to attack: when it is the perceived thing the creature must be aware of it and have seen it within 15 seconds, otherwise the creature must be able to see it; latch the enemy
// Leaf: ?IsRunnable@CAIStateGroup_SeekEnemy@@UAE_NXZ
// Identity (P4A_E3C): self ?IsRunnable@CAIStateGroup_SeekEnemy@@UAE_NXZ, slot 11 of CAIStateGroup_SeekEnemy's vftable 0x0128B7C8, in the
//   Ego_r.pdb and FableWin.pdb name sets; declared by engine/CAIStateGroup_SeekEnemy.h FABLE_RETAIL_CAISTATEGROUP_SEEKENEMY_VIRTUAL_MODEL (as the
//   landed GetStateGroupType 0x008FF510). Was the row-local ?IsRunnable@CAIStateGroupSeekEnemyMethods@@QAE_NXZ; the row's other local models
//   stay (no callee spelling changes); PEnemy and the brain at +0x04 are read through the same views.
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Naming wave 18: the global stand-in FramesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0093B740, length 368 bytes (+ int3 padding).
// Callees: CVectorMap::LowerBound const @ 0x004365B0 (inlined GetInterface 8, bit 8 of +0x20, ternary pick into ecx for the
//          tracker's virtual slot 29 GetEnemy; 0x34 = CTCPerceiveThing, bit 20 of +0x24), IsWillingToAttackTarget
//          @ 0x008648A0 (__fastcall), CTCPerceiveThing::GetPerceivedThing @ 0x007446A0 / IsAwareOfThing @ 0x00643B3B,
//          CanCreatureSeeThing @ 0x008645E0 (__fastcall + a bool; manifest "CMainGameComponent::BeginInputLoading" is
//          wrong), CIntelligentPointer(CThing*) @ 0x004A96F0 and operator= @ 0x004A9760 (out of line at the first
//          site), CBaseIntelligentPointer GetPItem/SetPItem/dtor.
// Globals: CMainGameComponent::GetConstantFPS() @ 0x01375550, 15.0f @ 0x012925B8.
// Shape: the first assignment is an implicit conversion into the out-of-line operator=; the second site inlines it
//          (a __forceinline helper fed by an implicit conversion, so the temporary address is re-taken); the frame count is stored into the dead key slot for the fild.
// Layout: engine/CAIStateGroup_SeekEnemy.h (PEnemy +0x14); PBrain is the first dword at +0x04; the perception
//          component's +0x1c frame count is descriptive.
#include "fable_compiler.h"
#define FABLE_RETAIL_CAISTATEGROUP_SEEKENEMY_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#include "engine/CAIStateGroup_SeekEnemy.h"

class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CThing { public:
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];             // +0x20
    CInterfaceMap m_interfaces;                 // +0x44
    unsigned char _pad9[0x3d];
    unsigned char m_flags91;                    // +0x91 bit 0: dead
    FABLE_FORCEINLINE unsigned long HasTC(long interfaceType) const
    {
        return m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31));
    }
    template<class T> FABLE_FORCEINLINE bool GetInterfaceX(T** ppOut, long interfaceType) const
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            const CInterfaceMap* map = &m_interfaces;
            const CInterfaceMap::value_type* it = map->LowerBound(type);
            *ppOut = (T*)((it == map->end() || interfaceType < it->first) ? map->end() : it)->second;
            return true;
        }
        return false;
    }
    template<class T> FABLE_FORCEINLINE T* GetTC(long interfaceType) const
    {
        ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
        const CInterfaceMap* map = &m_interfaces;
        const CInterfaceMap::value_type* it = map->LowerBound(type);
        if (it == map->end() || interfaceType < it->first)
            it = map->end();
        return (T*)it->second;
    }
};
#define V4(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3();
#define V16(n) V4(n##a) V4(n##b) V4(n##c) V4(n##d)
struct CTCEnemyTracker {                        // interface 8
    V16(a) V4(b) V4(c)
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual CThing* GetEnemy();                 // slot 29 (+0x74)
};
class CTCPerceiveThing { public:                       // interface 0x34
    unsigned char _pad[0x1c];
    long FramesSinceSeen;                       // +0x1c (descriptive)
    const CThing* GetPerceivedThing() const;                // 0x007446A0 Ego_r/FableWin ?GetPerceivedThing@CTCPerceiveThing@@QBEPBVCThing@@XZ (agentNF16)
public:
    bool IsAwareOfThing() const;   // 0x00643B3B
};
bool __fastcall IsWillingToAttackTarget(CThing* creature, CThing* target);           // 0x008648A0
class CThingAICreature;
// 0x008645E0 Ego_r.pdb + FableWin.pdb ?IsAwareOfThing@NCreatureAI@@YI_NPBVCThingAICreature@@PBVCThing@@_N@Z (name-fix 2026-11-12)
namespace NCreatureAI { bool __fastcall IsAwareOfThing(const CThingAICreature* creature, const CThing* thing, bool flag); }
class CMainGameComponent {
protected:
    static long ConstantFPS;                             // 0x01375550 ?ConstantFPS@CMainGameComponent@@1JA (protected static)
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }   // Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline)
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
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {
public:
    CIntelligentPointer(T* item);     // 0x004A96F0
    CIntelligentPointer& operator=(const CIntelligentPointer& other);   // 0x004A9760
    FABLE_FORCEINLINE void AssignInline(const CIntelligentPointer& other) { SetPItem(other.GetPItem()); }

    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem((CBaseObject*)item); }
};
class CAIBrain { public:
    unsigned char _pad[0x18];
    CThing* PCreature;                          // +0x18
};

static FABLE_FORCEINLINE CThing* GetCreature(const CAIStateGroup_SeekEnemy* group) { return (*(CAIBrain* const*)((const char*)group + 0x04))->PCreature; }
bool CAIStateGroup_SeekEnemy::IsRunnable()
{
    CTCEnemyTracker* tracker;
    if (((const CThing*)GetCreature(this))->GetInterfaceX(&tracker, 8)) {
        CThing* enemy = tracker->GetEnemy();
        if (enemy && !(enemy->m_flags91 & 1) && IsWillingToAttackTarget(GetCreature(this), enemy)) {
            const CThing* self = GetCreature(this);
            if (self->HasTC(0x34)) {
                CTCPerceiveThing* perceive = self->GetTC<CTCPerceiveThing>(0x34);
                if (perceive->GetPerceivedThing() == enemy) {
                    if (perceive->IsAwareOfThing()) {
                        long frames = perceive->FramesSinceSeen;
                        if (frames != -1 && (float)frames < (float)CMainGameComponent::GetConstantFPS() * 15.0f) {
                            (*(CIntelligentPointer<CThing>*)PEnemy) = enemy;
                            return true;
                        }
                    }
                    return false;
                }
            }
            if (NCreatureAI::IsAwareOfThing((const CThingAICreature*)GetCreature(this), enemy, true)) {
                (*(CIntelligentPointer<CThing>*)PEnemy).AssignInline(enemy);
                return true;
            }
        }
    }
    return false;
}