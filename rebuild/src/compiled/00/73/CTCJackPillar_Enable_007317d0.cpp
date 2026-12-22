// CTCJackPillar::Enable(bool enable) -- switch the pillar's physics and its switchable navigation; enabling plays the RISE animation, spawns the def's RISE_UP_EFFECT at the pillar and shows it, disabling hides it unless the game is loading
// Leaf: ?Enable@CTCJackPillar@@QAEX_N@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). By-value members re-padded to the header layout (re-padded by-value maps +8).
// Naming wave 18: the global stand-in g_pMainGameComponent (0x013B86A0) is the protected static CMainGameComponent::PMainGameComponent, read through the
//   inline static accessor Get() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007317D0, 413 bytes (+int3), `ret 4`, esp frame (speed TU).
// Callees: the physics' slots 36/43/44 (+0x90 / +0xAC / +0xB0; names descriptive), CVectorMap::LowerBound @ 0x0040F020
//   (inline GetInterface 0x79 / 0x83 over the bitset words +0x2C / +0x30), CTCSwitchableNavigation 0x00787580 (manifest
//   "InitialActivate"; takes the bool), CCharString(const char*, long) @ 0x0099EBF0 / ~CCharString @ 0x0099EAE0,
//   CTCAnimatingObject::PlayAnimation @ 0x007F90B0, CDefClassBase::GetSubDef<CSpecialEffectsDef> @ 0x00669580,
//   CSpecialEffectsDef::GetEffectFromString @ 0x00669D30, CThing::GetPos @ 0x004C73D0, CreateEffectThing @ 0x006E0880
//   (`__fastcall`), the thing's slot 28 (+0x70), the main game component's slot 9 (+0x24) (engine 0x013B86A0).
// Shape: the navigation lookup is the out-parameter GetInterface (one bitset test); the animating component is a named local
//   taken from GetTC before the "RISE" temporary (miss path reads the dead key slot); the effect type
//   shares the frame word left by the first push; the sub-def is released after SetVisible(true).
// Strings: "RISE" @ 0x01266F98, "RISE_UP_EFFECT" @ 0x01266F88.
// NF95 (2026-11-19, q11263): GetSubDef 0x00669580 is the PDB member template
//   ??$GetSubDef@VCSpecialEffectsDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCSpecialEffectsDef@@@@@Z (Ego_r.pdb 0x00526490 / FableWin.pdb
//   0x01DA97D0; engine/CDefClassBase_GetSubDef.h): const, the out slot a CDefPointer<const T>*; was a non-const reference form.
#include "fable_compiler.h"
class CTCBase;
#include "engine/C3DVector.h"
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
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
struct CPhysics {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void SetCollisionEnabled(bool enabled);   // slot 36 (+0x90) (name descriptive)
    virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42();
    virtual void Deactivate(long flags);              // slot 43 (+0xAC) (name descriptive)
    virtual void Activate();                          // slot 44 (+0xB0) (name descriptive)
};
class CThing {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void SetVisible(bool visible);           // slot 28 (+0x70) (name descriptive)
    unsigned char  _pad04[0x20 - 0x04];
    unsigned long  m_presentBits[9];                  // +0x20 interface-present bitset
    CInterfaceMap  m_interfaces;                      // +0x44
    unsigned char  _pad54[0xc];
    CPhysics*      PPhysics;                          // +0x60
    unsigned char  _pad64[0x70 - 0x64];
    CDefPointer<const CDefClassBase> m_pDef;   // +0x70
    CDefPointer<const CDefClassBase> GetDef() const { return m_pDef; }
    const C3DVector& GetPos() const;             // 0x004C73D0
    FABLE_FORCEINLINE bool HasTC(long type) const
    {
        if (m_presentBits[type >> 5] & (1UL << (type & 31)))
            return true;
        return false;
    }
    template <class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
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
    template <class T> FABLE_FORCEINLINE T* GetTC(long interfaceType)
    {
        T* component;
        GetInterface(&component, interfaceType);
        return component;
    }
};
class CTCDParticleEmitter { public:
    static CThing* __fastcall Create(long a0, C3DVector const&a1, bool a2);   // 0x006E0880 (Ego_r.pdb ?Create@CTCDParticleEmitter@@SIPAVCThing@@JABVC3DVector@@_N@Z)
};
class CTCSwitchableNavigation { public:                      // interface 0x79
public:
    void SetAsBlockingNavigation(bool);   // 0x00787580
};
class CTCAnimatingObject { public:                           // interface 0x83
    void PlayAnimation(const CCharString& name, long a, bool b);   // 0x007F90B0
};
class CMainGameComponent {
protected:
    static CMainGameComponent* PMainGameComponent;      // 0x013B86A0 ?PMainGameComponent@CMainGameComponent@@1PAV1@A (protected static; ESTABLISHED_SPELLINGS)
public:
    static CMainGameComponent* __fastcall Get() { return PMainGameComponent; }   // Ego_r / FableWin ?Get@CMainGameComponent@@SIPAV1@XZ (inline)
private: public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08();
    virtual bool IsLoading();                         // slot 9 (+0x24) (name descriptive)
};

class CTCJackPillar { public:
    virtual void v00();
    CThing* ParentThing;                              // +0x04
    void Enable(bool enable);
};

void CTCJackPillar::Enable(bool enable)
{
    ParentThing->PPhysics->SetCollisionEnabled(enable);
    if (enable)
        ParentThing->PPhysics->Activate();
    else
        ParentThing->PPhysics->Deactivate(0);
    CTCSwitchableNavigation* navigation;
    if (ParentThing->GetInterface(&navigation, 0x79))
        navigation->SetAsBlockingNavigation(enable);
    if (enable) {
        CTCAnimatingObject* animating = ParentThing->GetTC<CTCAnimatingObject>(0x83);
        animating->PlayAnimation("RISE", 0, false);
        CDefPointer<const CSpecialEffectsDef> effectsSlot;
        long effectType = 0;
        ParentThing->GetDef()->GetSubDef(&effectsSlot);
        const CSpecialEffectsDef* effects = effectsSlot.Get();
        if (effects) {
            effects->GetEffectFromString("RISE_UP_EFFECT", effectType);
            if (effectType)
                CTCDParticleEmitter::Create(effectType, *(&ParentThing->GetPos()), false);
        }
        ParentThing->SetVisible(true);
    } else {
        if (!CMainGameComponent::Get()->IsLoading())
            ParentThing->SetVisible(false);
    }
}
