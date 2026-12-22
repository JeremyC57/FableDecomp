// CCreatureAction_NymphTeleportLimboBase::DoEffect() -- spawn the creature's TELEPORT_POS special effect at its position and attach its particle emitter to the creature's DUMMY_CENTRE
// Leaf: ?DoEffect@CCreatureAction_NymphTeleportLimboBase@@IAEXXZ
// Link-first (strong-copy rows, 2026-12-22): 0x00669D30 is CSpecialEffectsDef::GetEffectFromString (Ego_r.pdb, FableWin.pdb) from the shared header,
//   where the row defined a strong made-up CalcAndLookup; GetSubDef<CSpecialEffectsDef> 0x00669580 is the shared template too.
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
//   miss path reuses retail's zero register), and the CDefPointer is declared before the zero-initialised effect index
// Retail: Fable.exe (TLC, VC7.1) @ 0x008C9FE0, 296 bytes (304 with padding).
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50 (PCreature +0x08), CDefClassBase::GetSubDef<CSpecialEffectsDef>
//   0x00669580, CCharString ctor 0x0099EBF0 / dtor 0x0099EAE0 ("TELEPORT_POS" 0x012821D0, "DUMMY_CENTRE" 0x0126F110),
//   CCRC::CalcAndLookup 0x00669D30, CThing::GetPos 0x004C73D0, the special-effect Create(long, const C3DVector*, bool)
//   0x006E0880 (__fastcall, returns the effect thing), CVectorMap::LowerBound 0x0040F020 (inlined lookup of 0x4B =
//   CTCDParticleEmitter, bit 11 of +0x28), CTCDParticleEmitter::AttachToThing(CThing*, long, const CCharString&, long, float)
//   0x006E0BE0.
// Shape: the JackDeathInto 0x008C0EA0 model: `found = GetSubDef(&def) && def->CalcAndLookup("TELEPORT_POS", &effect)` (the
//   conditionally built string tracked by a flag in ebx, the bool kept in a frame byte); the emitter pointer is a
//   zero-initialised local filled by an unchecked lookup; the visible GetSubDef body carries retail's LTCG knowledge.
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_TYPENAME
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_GETEFFECT_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CThingBaseDef.h"
#include "engine/CSpecialEffectsDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/C3DVector.h"
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CThing { public:
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];                   // +0x20
    CInterfaceMap m_interfaces;                       // +0x44
    unsigned char _pad54[0x1c];
    const CThingBaseDef* m_pDef;                            // +0x70
    unsigned char _pad74[0x91 - 0x74];
    unsigned char m_flags91;                          // +0x91 bit 0: dead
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
    template<class T> FABLE_FORCEINLINE T* FindInterface(long interfaceType)
    {
        T* result = 0;
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->end() || interfaceType < it->first)
                it = map->end();
            result = (T*)it->second;
        }
        return result;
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

class CTCDParticleEmitter {
public:
    static CThing* __fastcall Create(long a0, C3DVector const&a1, bool a2);   // 0x006E0880 (Ego_r.pdb ?Create@CTCDParticleEmitter@@SIPAVCThing@@JABVC3DVector@@_N@Z)
private: public:                          // interface type 0x4B
    void AttachToThing(CThing& thing, long attachType, const CCharString& helperName, long helperIndex, float offset);   // 0x006E0BE0
};
class CCombatActionBase { public:                            // retail sizeof 0x114
    virtual void v00();
    unsigned char _pad04[4];
    CIntelligentPointer<CThing> PCreature;                // +0x08
    unsigned char _pad10[0x114 - 0x10];
};
class CCreatureAction_NymphTeleportLimboBase : public CCombatActionBase { public:
    protected: void DoEffect(); public:
};

extern "C" int StandInSink(int, int);
#pragma auto_inline(off)
void CTCDParticleEmitter::AttachToThing(CThing& out0_ref, long, const CCharString& c2, long, float)
{ CThing* out0 = &out0_ref;
    int hc = 0;
    { const unsigned char* b = (const unsigned char*)&c2; for (unsigned i = 0; i < sizeof(CCharString); ++i) hc += b[i]; }
    *(int*)out0 = StandInSink(hc, 3);
}
#pragma auto_inline(on)
void CCreatureAction_NymphTeleportLimboBase::DoEffect()
{
    CDefPointer<const CSpecialEffectsDef> effects;
    long effect = 0;
    const CThingBaseDef* thingDef = PCreature.GetPItem()->m_pDef;
    bool found = thingDef->GetSubDef(&effects) && effects->GetEffectFromString("TELEPORT_POS", effect);
    if (found) {
        CThing* fx = CTCDParticleEmitter::Create(effect, *(&PCreature.GetPItem()->GetPos()), false);
        if (fx && !(fx->m_flags91 & 1)) {
            CTCDParticleEmitter* emitter = fx->FindInterface<CTCDParticleEmitter>(0x4B);
            emitter->AttachToThing(*PCreature.GetPItem(), 10, "DUMMY_CENTRE", 0, 0);
        }
    }
}