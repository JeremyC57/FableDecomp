// CTCAssassinRush::CreateTrailingEffect() -- start the rush's effects from the special-effects sub-def: the startup trail (scaled by the spell level over the ability's maximum) and the displacement trail, both attached to the rusher and kept updating, then fade in the radial blur centred above the rusher
// Leaf: ?CreateTrailingEffect@CTCAssassinRush@@AAEXXZ
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail 0x007A9FE0, 912 bytes, `ret`. Callees: CDefClassBase::GetSubDef 0x00669580, CCharString 0x0099EBF0 / dtor
// 0x0099EAE0, CCRC::CalcAndLookup 0x00669D30, LowerBound const 0x004365B0 (interface 0x6F) and 0x0040F020 (0x4B),
// CTCInventoryAbilities::GetAbilityMaximumLevel 0x005EDEA3, CThing::GetPos 0x004C73D0, the scaled effect
// CTCDParticleEmitter::Create 0x006E11F0 (__fastcall), CreateSpecialEffect 0x006E0880 (__fastcall), CBaseIntelligentPointer ctor 0x00A01B10 /
// SetPItem 0x00A01B90 / GetPItem 0x00A01B50 / dtor 0x00A01C10, CTCDParticleEmitter::SetAlwaysUpdate 0x006E0590 and
// AttachToThing 0x006E0BE0, CTCBase::GetWorld 0x00686A70, RadialBlurFadeTo 0x006B8730, RadialBlurSetCenterWorldPos
// 0x006B8310. Literals 0x0126CFB0, 0x0126BC64, 0x0126CF9C, 0x0122D70E (""); CIntelligentPointer<CThing> vtable 0x01238C6C.
// Layout: Ego_r.pdb CTCAssassinRush less 4 past the 12-byte vector (PDef +0x14, AssassinTrail +0x18,
// AssassinDisplacementTrail +0x20, SpellLevel +0x8c, RadialBlurFadeKey +0x98); retail def blur block +0x44..+0x64.
#include "fable_compiler.h"
// NF49 (round 7): the def classes come from the shared headers (were local CCharString / CDefPointer / CSpecialEffectsDef models with same-TU stand-in bodies over made-up FindDef_CDefClassBase_GetSubDef_0 / Lookup_CSpecialEffectsDef_CalcAndLookup callees): the call at
// 0x00669580 is the member template ??$GetSubDef@VCSpecialEffectsDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCSpecialEffectsDef@@@@@Z
// (Ego_r.pdb / FableWin.pdb), its body visible and kept out of line (FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE, the 0x0066BC10
// idiom), and CSpecialEffectsDef::GetEffectFromString 0x00669D30 is the header's same-TU noinline body
// (FABLE_RETAIL_CSPECIALEFFECTSDEF_GETEFFECT_BODY, the 0x007941D0 idiom).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_TYPENAME
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_GETEFFECT_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#include "fable_string.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CSpecialEffectsDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
class CTCBase;
#include "engine/C3DVector.h"
struct CAssassinRushDef : CDefClassBase {               // NF49: the ability def (no shared header) on the shared CDefClassBase
    unsigned char _pad25[0x44 - 0x25];
    float         BlurHeight;                           // +0x44
    float         BlurStrength;                         // +0x48
    float         BlurFadeTime;                         // +0x4c
    float         Blur[6];                              // +0x50..+0x64
};
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CThing { public:
    unsigned char _pad00[0x20];
    unsigned long m_presentBits[9];                     // +0x20
    CInterfaceMap m_interfaces;                         // +0x44
    unsigned char _pad54[0x3d];
    unsigned char m_stateFlags;                         // +0x91 (bit 0: dead)
    const C3DVector& GetPos() const;               // 0x004C73D0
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
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType) const
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            const CInterfaceMap* map = &m_interfaces;
            const CInterfaceMap::value_type* it = map->LowerBound(type);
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
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {   // vtable 0x01238C6C
public:
    CIntelligentPointer(T* item) { SetPItem(item); }
    CIntelligentPointer& operator=(const CIntelligentPointer& other) { T* item = other.GetPItem(); SetPItem(item); return *this; }

public:
    T* GetPItem() const { return reinterpret_cast<T*>(CBaseIntelligentPointer::GetPItem()); }
public:
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem(reinterpret_cast<CBaseObject*>(item)); }
};
inline bool IS_THING_ALIVE(const CIntelligentPointer<CThing>& p)
{
    if (p.GetPItem() != 0) {
        if (!(p.GetPItem()->m_stateFlags & 1))
            return true;
    }
    return false;
}
enum EHeroAbility { };
class CTCInventoryAbilities { public: long GetAbilityMaximumLevel(EHeroAbility ability) const; };   // 0x005EDEA3 (interface 0x6F)
class CTCDParticleEmitter {
public:
    static CThing* __fastcall Create(long a0, C3DVector const&a1, bool a2);   // 0x006E0880 (Ego_r.pdb ?Create@CTCDParticleEmitter@@SIPAVCThing@@JABVC3DVector@@_N@Z)
    // NF122 (2026-11-20, q6226): Ego_r.pdb / FableWin.pdb ?Create@CTCDParticleEmitter@@SIPAVCThing@@JJMABVC3DVector@@_N@Z (Ego_r 0x00535970,
    //   FableWin 0x01D62B20); was the free stand-in CreateScaledEffect(long, long, float, const C3DVector&, bool).
    static CThing* __fastcall Create(long lowEffect, long effect, float scale, const C3DVector& pos, bool attached);   // 0x006E11F0
private: public:                            // interface 0x4B
    void SetAlwaysUpdate(bool on);                      // 0x006E0590
    void AttachToThing(CThing& thing, long attachType, const CCharString& helperName, long helperIndex, float offset);   // 0x006E0BE0
};
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_FULL
#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERPOLATOR_SCRIPTFORWARDS   // RadialBlurSetCenterWorldPos 0x006B8310
#define FABLE_RETAIL_BATTLECHARGE_RADIAL_FLOAT_PASS27                     // RadialBlurFadeTo 0x006B8730
#include "engine/CEnvironmentSpellEffectInterpolator.h"
class CEnvironment { public:
    unsigned char _pad00[0x1964];
    CEnvironmentSpellEffectInterpolator* SpellEffects;             // +0x1964
};
class CWorld { public:
    unsigned char _pad00[0x18];
    CEnvironment* PEnvironment;                         // +0x18
};
class CTCBase
{
protected:
    CWorld& GetWorld() const;   // 0x00686A70
};

class CTCAssassinRush : public CTCBase { public:
    void*                    __vftable;                 // +0x00
    CThing*                  ParentThing;               // +0x04
    unsigned char            _pad08[0x14 - 0x08];
    CAssassinRushDef*        PDef;                      // +0x14
    CIntelligentPointer<CThing> AssassinTrail;             // +0x18
    CIntelligentPointer<CThing> AssassinDisplacementTrail; // +0x20
    unsigned char            _pad28[0x8c - 0x28];
    long                     SpellLevel;                // +0x8c
    unsigned char            _pad90[0x98 - 0x90];
    void*                    RadialBlurFadeKey;         // +0x98
    private:
    void CreateTrailingEffect();
    public:
};

void CTCAssassinRush::CreateTrailingEffect()
{
    CDefPointer<const CSpecialEffectsDef> effects;
    long lowEffect = 0;
    CThing* parent = ParentThing;
    if (PDef->GetSubDef(&effects)) {
        if (effects->GetEffectFromString("STARTUP_EFFECT_LOW", lowEffect)) {
            long startEffect = 0;
            effects->GetEffectFromString("STARTUP_EFFECT", startEffect);
            float scale = 0.0f;
            const CThing* constParent = parent;
            CTCInventoryAbilities* abilities;
            if (constParent->GetInterface(&abilities, 0x6f)) {
                long maxLevel = abilities->GetAbilityMaximumLevel((EHeroAbility)13);
                scale = (float)SpellLevel / maxLevel;
            }
            AssassinTrail = CIntelligentPointer<CThing>(CTCDParticleEmitter::Create(lowEffect, startEffect, scale, ParentThing->GetPos(), false));
            if (IS_THING_ALIVE(AssassinTrail)) {
                CTCDParticleEmitter* emitter = 0;
                AssassinTrail.GetPItem()->GetInterface(&emitter, 0x4b);
                emitter->SetAlwaysUpdate(true);
                emitter->AttachToThing(*ParentThing, 8, "", 0, 0.0f);
            }
        }
        long displacement = 0;
        if (effects->GetEffectFromString("DISPLACEMENT_EFFECT", displacement)) {
            AssassinDisplacementTrail = CIntelligentPointer<CThing>(CTCDParticleEmitter::Create(displacement, ParentThing->GetPos(), false));
            if (IS_THING_ALIVE(AssassinDisplacementTrail)) {
                CTCDParticleEmitter* emitter = 0;
                AssassinDisplacementTrail.GetPItem()->GetInterface(&emitter, 0x4b);
                emitter->AttachToThing(*ParentThing, 8, "", 0, 0.0f);
                emitter->SetAlwaysUpdate(true);
            }
        }
    }
    CEnvironmentSpellEffectInterpolator* spellEffects = GetWorld().PEnvironment->SpellEffects;
    RadialBlurFadeKey = spellEffects->RadialBlurFadeTo(PDef->BlurStrength, (NScreenEffect::ScreenEffectPriority)2, PDef->Blur[0], PDef->Blur[1], PDef->Blur[2],
                                                      PDef->Blur[3], PDef->Blur[4], PDef->Blur[5]);
    C3DVector pos = parent->GetPos();
    spellEffects->RadialBlurSetCenterWorldPos(RadialBlurFadeKey, C3DVector(pos.X, pos.Y, pos.Z + PDef->BlurHeight));
}