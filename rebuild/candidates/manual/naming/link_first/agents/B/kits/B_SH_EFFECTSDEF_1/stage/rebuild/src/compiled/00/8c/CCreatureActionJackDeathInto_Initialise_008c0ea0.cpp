// CCreatureAction_JackDeathInto::Initialise() -- base Initialise; swap creature mode 0x34 for 0x35; spawn the creature's DEATH special effect at its position when its special-effects def maps one
// Leaf: ?Initialise@CCreatureAction_JackDeathInto@@UAEXXZ
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) @ 0x008C0EA0, 268 bytes (272 with padding), virtual Initialise.
// Callees: CCombatActionBase::Initialise 0x00857520 (direct, first), CBaseIntelligentPointer::GetPItem 0x00A01B50, CVectorMap::
//   LowerBound 0x0040F020 (inlined lookup of 0x31 = CTCCreatureModeManager, bit 17 of +0x24), CTCCreatureModeManager::
//   IsModeActive 0x0073A8A0 / RemoveMode 0x0073ABA0 / AddMode 0x0073AE10, CDefClassBase::GetSubDef<CSpecialEffectsDef>
//   0x00669580, CCharString ctor 0x0099EBF0 / dtor 0x0099EAE0 ("DEATH" 0x01277C9C), CSpecialEffectsDef::GetEffectFromString(const
//   CCharString&, long*) 0x00669D30 (on the def), CThing::GetPos 0x004C73D0, the special-effect Create(long, const
//   C3DVector*, bool) 0x006E0880 (__fastcall).
// Shape: the mode manager is a zero-initialised out variable of the landed out-parameter GetInterface (one GetPItem, the
//   `xor esi,esi` preload; the result is not tested); the thing's def is
//   a by-value CDefPointer copy (addref, GetSubDef, release in the full expression); the sub-def and the looked-up
//   effect id are zero-initialised locals of their own `{}` block after the mode code (so the inlined lookup key shares
//   the effect id's frame word, not the sub-def's); the name string is a named local in its own block and shares
//   the sub-def's frame word (the def stays in esi); the shared GetSubDef body is visible, so VC7.1 knows that the def
//   pointer's address does not escape.
#include "fable_compiler.h"
#include "engine/C3DVector.h"
class CTCBase;
// The def classes come from the shared headers: the call at 0x00669580 is CDefClassBase::GetSubDef<CSpecialEffectsDef> (Ego_r.pdb, FableWin.pdb)
// with its shared body kept out of line; CSpecialEffectsDef::GetEffectFromString 0x00669D30 is declared only: this row emits no copy of it.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_TYPENAME
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CSpecialEffectsDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CThing { public:
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];                   // +0x20
    CInterfaceMap m_interfaces;                       // +0x44
    unsigned char _pad54[0x1c];
    CDefPointer<const CDefClassBase> m_pDef;   // +0x70
    const C3DVector& GetPos() const;             // 0x004C73D0
    unsigned long HasTC(long type) const { return m_presentBits[type >> 5] & (1UL << (type & 31)); }
    CTCBase* GetTC(long interfaceType)
    {
        ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
        CInterfaceMap* map = &m_interfaces;
        CInterfaceMap::value_type* it = map->LowerBound(type);
        if (it == map->end() || interfaceType < it->first)
            it = map->end();
        return it->second;
    }
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->end() || interfaceType < it->first)
                it = map->end();
            *ppOut = (T*)it->second;
            return true;
        }
        return false;
    }
    CDefPointer<const CDefClassBase> GetDef() const { return m_pDef; }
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
    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem((CBaseObject*)item); }
};
class CTCCreatureModeManager { public:
    void RemoveMode(unsigned long mode);              // 0x0073ABA0
    bool AddMode(unsigned long mode);                 // 0x0073AE10
public:
    bool IsModeActive(unsigned long) const;   // 0x0073A8A0
};
class CTCDParticleEmitter { public:
    static CThing* __fastcall Create(long a0, C3DVector const&a1, bool a2);   // 0x006E0880 (Ego_r.pdb ?Create@CTCDParticleEmitter@@SIPAVCThing@@JABVC3DVector@@_N@Z)
};

class CCombatActionBase { public:                            // retail sizeof 0x114
    virtual void v00();
    unsigned char _pad04[4];
    CIntelligentPointer<CThing> PCreature;                // +0x08
    unsigned char _pad10[0x114 - 0x10];
    virtual void Initialise();                                // 0x00857520
};
class CCreatureAction_JackDeathInto : public CCombatActionBase { public:
    void Initialise();
};

void CCreatureAction_JackDeathInto::Initialise()
{
    CCombatActionBase::Initialise();
    CTCCreatureModeManager* modes = 0;
    PCreature.GetPItem()->GetInterface(&modes, 0x31);
    if (modes->IsModeActive(0x34))
        modes->RemoveMode(0x34);
    modes->AddMode(0x35);
{
    CDefPointer<const CSpecialEffectsDef> effects;
    long effect = 0;
    PCreature.GetPItem()->GetDef()->GetSubDef(&effects);
    if (!effects.IsNull()) {
        bool found;
        {
            CCharString name("DEATH");
            found = effects->GetEffectFromString(name, effect);
        }
        if (found)
            CTCDParticleEmitter::Create(effect, *(&PCreature.GetPItem()->GetPos()), false);
    }
    }
}
