// CTCKraken::CreateHeadEffect(const CCharString& name) -- replace the head effect: look the named effect up in the parent's special-effects sub-def, spawn it at the parent's position, keep it as the head effect and attach its particle emitter to the parent's "EFFECT_WATER" helper
// Leaf: ?CreateHeadEffect@CTCKraken@@AAEXABVCCharString@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007FBB00, length 297 bytes (+ int3 padding), `ret 4`. FableWin.pdb
// ?CreateHeadEffect@CTCKraken@@AAEXABVCCharString@@@Z (private).
// Callees: CTCKraken @ 0x007FB150 (no arguments, called first: drops the previous head effect; name descriptive),
// CDefClassBase::GetSubDef<CSpecialEffectsDef> @ 0x00669580, CSpecialEffectsDef::GetEffectFromString @ 0x00669D30 (result
// unused), CThing::GetPos @ 0x004C73D0, __fastcall CreateEffectThing(long, const C3DVector*, bool) @ 0x006E0880,
// CBaseIntelligentPointer ctor/SetPItem/GetPItem/dtor @ 0x00A01B10/0x00A01B90/0x00A01B50/0x00A01C10 (CIntelligentPointer<CThing>
// vtable 0x01238C6C), the component-map LowerBound @ 0x0040F020, CCharString @ 0x0099EBF0 / ~ @ 0x0099EAE0 ("EFFECT_WATER"
// @ 0x01271CF0), CTCDParticleEmitter::AttachToThing(CThing*, long, const CCharString&, long, float) @ 0x006E0BE0.
// Shape: the landed UndeadReturnToEarth::Initialise (0x008EC320) def lookup: the out-slot and the effect type zeroed from the
// ebx zero register, the def copied into a named pointer (ebp) and released by hand at the end; the new effect goes through
// an intelligent-pointer temporary and CIntelligentPointer::operator= (SetPItem(other.GetPItem())); IS_THING_ALIVE is the
// double-GetPItem helper; the emitter pointer is preloaded with 0 (it reuses ebx) and the 0x4b key and the helper-name
// temporary are homed in the dead `name` argument slot. The
// def class is split into a local, and the "EFFECT_WATER" name is a named local in its own block (its word and the 0x4b key
// temporary then share the dead argument slot).
// Layout: Ego_r.pdb CTCKraken: ParentThing +0x04, PHeadEffect +0x28 (CIntelligentPointer<CThing>); CThing PBaseDef +0x70,
// UsingComponents +0x20 (0x4b = word 2 bit 11), components map +0x44, dead bit +0x91. No engine header.
#include "fable_compiler.h"
#include "engine/C3DVector.h"
// The def classes come from the shared headers: the call at 0x00669580 is CDefClassBase::GetSubDef<CSpecialEffectsDef> (Ego_r.pdb, FableWin.pdb)
// with its shared body kept out of line; CSpecialEffectsDef::GetEffectFromString 0x00669D30 has its
// shared body visible and out of line, so VC7.1 knows that the effect index's address does not escape the call.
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
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_GETEFFECT_BODY
#include "engine/CSpecialEffectsDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CThing { public:
    unsigned char  _pad00[0x20];
    unsigned long  m_tcMask[8];                 // +0x20 UsingComponents
    unsigned char  _pad40[4];
    CInterfaceMap  m_tcs;                       // +0x44
    unsigned char  _pad54[0x70 - 0x54];
    CDefClassBase* m_pDef;                      // +0x70
    unsigned char  _pad74[0x91 - 0x74];
    unsigned char  m_flags91;                   // +0x91 bit 0: dead
    FABLE_FORCEINLINE unsigned long HasTC(long kind) const { return m_tcMask[kind >> 5] & (1UL << (kind & 31)); }
    template <class T> FABLE_FORCEINLINE T* GetTC(long kind)
    {
        CInterfaceMap* map = &m_tcs;
        CInterfaceMap::value_type* it = map->LowerBound((ETCInterfaceType)kind);
        return (T*)((it == map->end() || kind < it->first) ? map->end() : it)->second;
    }
    const C3DVector& GetPos() const;       // 0x004C73D0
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
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {   // CIntelligentPointer<CThing>, vtable 0x01238C6C
public:
    CIntelligentPointer(T* item) : CBaseIntelligentPointer() { SetPItem(item); }
    CIntelligentPointer& operator=(const CIntelligentPointer& other)
    {
        T* item = other.GetPItem();
        SetPItem(item);
        return *this;
    }

public:
    T* GetPItem() const { return reinterpret_cast<T*>(CBaseIntelligentPointer::GetPItem()); }
public:
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem(reinterpret_cast<CBaseObject*>(item)); }
};
inline bool IS_THING_ALIVE(const CIntelligentPointer<CThing>& p)
{
    if (p.GetPItem() != 0) {
        if (!(p.GetPItem()->m_flags91 & 1))
            return true;
    }
    return false;
}
class CTCDParticleEmitter {
public:
    static CThing* __fastcall Create(long a0, C3DVector const&a1, bool a2);   // 0x006E0880 (Ego_r.pdb ?Create@CTCDParticleEmitter@@SIPAVCThing@@JABVC3DVector@@_N@Z)
private: public:
    void AttachToThing(CThing& thing, long boneIndex, const CCharString& boneName, long flags, float scale);   // 0x006E0BE0
};

class CTCKraken {
public:
    void EndHeadEffects();   // 0x007FB150 (Ego_r.pdb ?EndHeadEffects@CTCKraken@@QAEXXZ)
private: public:
    void*   __vftable;                          // +0x00
    CThing* ParentThing;                        // +0x04 (CTCBase)
    unsigned char _pad08[0x28 - 0x08];
    CIntelligentPointer<CThing> PHeadEffect;            // +0x28
    private: void CreateHeadEffect(const CCharString& name); public:
};

void CTCKraken::CreateHeadEffect(const CCharString& name)
{
    ((CTCKraken*)this)->EndHeadEffects();
    CDefPointer<const CSpecialEffectsDef> effectsSlot;
    long effectType = 0;
    CDefClassBase* defClass = ParentThing->m_pDef;
    bool found = defClass->GetSubDef(&effectsSlot);
    const CSpecialEffectsDef* effects = effectsSlot.Get();
    if (found)
        effects->GetEffectFromString(name, effectType);
    PHeadEffect = CIntelligentPointer<CThing>(CTCDParticleEmitter::Create(effectType, *(&ParentThing->GetPos()), false));
    if (IS_THING_ALIVE(PHeadEffect)) {
        CTCDParticleEmitter* emitter = 0;
        CThing* effect = PHeadEffect.GetPItem();
        if (effect->HasTC(0x4b))
            emitter = effect->GetTC<CTCDParticleEmitter>(0x4b);
        {
        CCharString boneName("EFFECT_WATER");
        emitter->AttachToThing(*ParentThing, 0x4a, boneName, 0, 0.0f);
        }
    }
}
