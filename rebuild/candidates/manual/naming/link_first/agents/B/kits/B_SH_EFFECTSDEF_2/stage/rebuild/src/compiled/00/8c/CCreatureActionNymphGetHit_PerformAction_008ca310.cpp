// CCreatureAction_NymphGetHit::PerformAction() -- when the nymph's definition has a special-effects sub-def that maps "TELEPORT_POS" to an effect, spawn that effect at the nymph and attach its particle emitter to the nymph's "DUMMY_CENTRE" helper; then tell the CTCNymph component to fly around for the frames the action has left (TotalTime - FramesRunning)
// Leaf: ?PerformAction@CCreatureAction_NymphGetHit@@UAEXXZ
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008CA310, length 387 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (PCreature +8), CDefClassBase::GetSubDef<CSpecialEffectsDef> @ 0x00669580 on the
// thing's definition (+0x70), CCharString ctor/dtor @ 0x0099EBF0 / 0x0099EAE0, CSpecialEffectsDef::GetEffectFromString(const CCharString&,
// long&) @ 0x00669D30, CThing::GetPos @ 0x004C73D0, CreateEffectThing(long, const C3DVector*, bool) @ 0x006E0880 (`__fastcall`),
// CVectorMap::LowerBound @ 0x0040F020 (inlined lookups: 0x4B = CTCDParticleEmitter, bit 11 of +0x28, `p = 0; if (HasTC) p = GetTC`;
// 0xF5 = CTCNymph, bit 21 of +0x3c, tested), CTCDParticleEmitter::AttachToThing(CThing*, long, const CCharString&, long, float)
// @ 0x006E0BE0, CTCNymph::StartFlyingAround(long) @ 0x0080F5E0.
// Layout: CCreatureActionBase TotalTime +0x10, FramesRunning +0x1c (engine/CCreatureActionBase.h), PCreature +0x08.
// Shape: the landed CCreatureAction_TeleportIn 0x008B9F20 model -- the GetSubDef out-slot is a plain counted slot released by hand
// at the end (`dec [esi+4] ; call [edx+4]`); the lookup string is the implicit conversion inside a `found && ...` condition, so VC
// keeps a construction flag in bl and destroys the string before branching on the saved bool; the spawned effect is tested alive
// (null and bit 0 of +0x91) before the emitter lookup (`p = 0; if (HasTC) p = GetTC`). The nymph is found through the out-parameter
// GetInterface(T**, type) template (component left in eax, `mov ecx,eax` after the argument). The shared bodies of GetSubDef and GetEffectFromString
// are visible (they write only the out slot / the `long&`), so neither the def slot nor the effect-type word escapes.
#include "fable_compiler.h"
#include "engine/C3DVector.h"
// The def classes come from the shared headers: the call at 0x00669580 is CDefClassBase::GetSubDef<CSpecialEffectsDef> (Ego_r.pdb, FableWin.pdb)
// with its shared body kept out of line; CSpecialEffectsDef::GetEffectFromString 0x00669D30 has its shared body visible and out of line (pick-any).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_TYPENAME
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_GETEFFECT_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CSpecialEffectsDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CThing { public:
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];             // +0x20
    CInterfaceMap m_interfaces;                 // +0x44
    unsigned char _pad54[0x1c];
    CDefClassBase* m_pDef;                      // +0x70
    unsigned char _pad74[0x91 - 0x74];
    unsigned char m_flags91;                    // +0x91 bit 0: dead
    const C3DVector& GetPos() const;       // 0x004C73D0
    template<class T> FABLE_FORCEINLINE T* GetTC(long interfaceType)
    {
        ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
        CInterfaceMap* map = &m_interfaces;
        CInterfaceMap::value_type* it = map->LowerBound(type);
        return (T*)((it == map->end() || interfaceType < it->first) ? map->end() : it)->second;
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
    FABLE_FORCEINLINE unsigned long HasTC(long interfaceType) const
    {
        return m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31));
    }
};
class CTCDParticleEmitter {
public:
    static CThing* __fastcall Create(long a0, C3DVector const&a1, bool a2);   // 0x006E0880 (Ego_r.pdb ?Create@CTCDParticleEmitter@@SIPAVCThing@@JABVC3DVector@@_N@Z)
private: public:
    void AttachToThing(CThing& thing, long attachType, const CCharString& helperName, long helperIndex, float offset);   // 0x006E0BE0
};
class CTCNymph { public:
    void StartFlyingAround(long frames);        // 0x0080F5E0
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
class CCreatureActionBase { public:                    // retail sizeof 0xa8
    virtual void v00();
    unsigned char           _pad04[4];
    CIntelligentPointer<CThing> PCreature;          // +0x08
    long                    TotalTime;          // +0x10
    long                    ActionTime;         // +0x14
    long                    AnimDelayTime;      // +0x18
    long                    FramesRunning;      // +0x1c
    unsigned char           _pad20[0xa8 - 0x20];
};
class CCreatureAction_NymphGetHit : public CCreatureActionBase { public:
    virtual void PerformAction();   // virtual: RTTI slot, Ego_r / FableWin `U` (plan 3 kit SW1)
};

void CCreatureAction_NymphGetHit::PerformAction()
{
    CDefPointer<const CSpecialEffectsDef> effectsSlot;
    long effectType = 0;
    CDefClassBase* def = PCreature.GetPItem()->m_pDef;
    bool found = def->GetSubDef(&effectsSlot);
    if (found && effectsSlot->GetEffectFromString("TELEPORT_POS", effectType)) {
        CThing* effect = CTCDParticleEmitter::Create(effectType, *(&PCreature.GetPItem()->GetPos()), false);
        if (effect && !(effect->m_flags91 & 1)) {
            CTCDParticleEmitter* emitter = 0;
            if (effect->HasTC(0x4b))
                emitter = effect->GetTC<CTCDParticleEmitter>(0x4b);
            emitter->AttachToThing(*PCreature.GetPItem(), 10, "DUMMY_CENTRE", 0, 0.0f);
        }
    }
    CThing* creature = PCreature.GetPItem();
    CTCNymph* nymph;
    if (creature->GetInterface(&nymph, 0xf5))
        nymph->StartFlyingAround(TotalTime - FramesRunning);
}
