// CCreatureAction_BriarRoseInvulnerableTeleport::Initialise() -- animation "INVULNERABLE_OUT_OF", base Initialise; push a teleport-intangible mode (living enemy); pop the TELEPORT_POP special effect at the creature and play its TELEPORT_AWAY_WANK sound
// Leaf: ?Initialise@CCreatureAction_BriarRoseInvulnerableTeleport@@UAEXXZ
// Naming (PLAN7 Q2, 2026-12-18): the mode class now sits in NCreatureMode and its constructor takes references, the PDB spelling
//   ??0CModeBriarRoseTeleportIntangible@NCreatureMode@@QAE@AAVCThing@@AAVCThingCreatureBase@@@Z of 0x008C3700 (was the global pointer form).
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pCount->Info are the header CCountedPointer's (same offsets).
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) @ 0x008C1F70, 712 bytes (+ int3 padding), virtual Initialise, plain `ret`.
// Callees: CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0, CCombatActionBase::SetCombatAnimation
//   0x008574D0, CCombatActionBase::Initialise 0x00857520 (direct), CBaseIntelligentPointer::GetPItem 0x00A01B50 (PCreature
//   +8, PEnemy +0x114), CVectorMap::LowerBound 0x0040F020 (inlined GetInterface: 0x31 CTCCreatureModeManager bit 17 of
//   +0x24, 0x10 CTCSoundPlayer bit 16 of +0x20), operator new 0x00BFEA1A (0x80 bytes), CModeBriarRoseTeleportIntangible
//   (CThing& owner, CThingCreatureBase& enemy) 0x008C3700, CCountedPointer<CModeBase>(CModeBase*) 0x00718A00,
//   CTCCreatureModeManager::AddMode 0x0073ACC0, CDefClassBase::GetSubDef<CSpecialEffectsDef> 0x00669580 and
//   <CEntitySoundDef> 0x0065F604, CSpecialEffectsDef::CalcAndLookup 0x00669D30, CThing::GetPos 0x004C73D0,
//   CreateSpecialEffect 0x006E0880 (__fastcall), CSoundMap::GetPSound(Pair) 0x0065FBA4 (manifest
//   "CVectorMap_LowerBound_Faction" is propagated), CTCSoundPlayer::PlaySound(long, const CSoundInit&, long, long)
//   0x0066ACE0 (manifest "AI_PlaySoundAtCreatureWithStateGroup" is propagated). Strings "INVULNERABLE_OUT_OF" 0x01280374,
//   "TELEPORT_POP" 0x01280364, "TELEPORT_AWAY_WANK" 0x01280350.
// Layout: retail CCombatActionBase is 0x114 bytes (Ego_r.pdb 0x12c): PCreature +0x08; PEnemy +0x114 (PDB +0x12c), so `this`
//   is modelled locally (the engine header carries PDB offsets). CThing: interface bitset +0x20, map +0x44, def +0x70, dead
//   bit +0x91. CEntitySoundDef::SoundMap +0x28.
// Shape: the sound player out-slot is declared first and left uninitialised (its frame word is shared with the 0x31
//   lookup key); the two def lookups are `&&` conditions on CDefClassReference temporaries (AddRef/Release, flag bits in
//   ebx) with zeroed CDefPointer locals released by their inline dtors; GetSubDef / CalcAndLookup have same-TU out-only
//   stand-ins (non-template) so VC7.1 keeps the defs in registers. CSoundInit's default ctor sets PlaybackType in its
//   body after the list (retail stores OverrideID -1 before PlaybackType 1).
// Naming (NF144, 2026-11-20; q6408): the local empty `struct CModeBase { };` and the local CTCCreatureModeManager replaced by the shared
//   engine/CTCCreatureModeManager.h (ADDMODEPOINTER, nested CModeBase); 0x0073ACC0 now binds the Ego_r.pdb
//   ?AddMode@CTCCreatureModeManager@@QAE_NV?$CCountedPointer@VCModeBase@CTCCreatureModeManager@@@@@Z (was ...QAE_NV?$CCountedPointer@UCModeBase@@@@@Z) and
//   0x00718A00 the FableWin.pdb ??0?$CCountedPointer@VCModeBase@CTCCreatureModeManager@@@@QAE@PAVCModeBase@CTCCreatureModeManager@@@Z (was
//   ??0?$CCountedPointer@UCModeBase@@@@QAE@PAUCModeBase@@@Z). The header-less mode class keeps its token and its constructor spelling, now on
//   the shared CModeBase (the landed 0x0096DBC0 shape), its pad resized so sizeof stays the retail allocation.
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_ADDMODEPOINTER
#include "fable_compiler.h"
class CTCBase;
#include "engine/C3DVector.h"
class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length = -1);    // 0x0099EBF0
    ~CCharString();                                     // 0x0099EAE0
};
#include "engine/ETCInterfaceType.h"                        // the shared enum (CTCCreatureModeManager.h needs TCI_ENTITY_MODE_MANAGER)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
struct CDefBase {
    virtual void v00();
    virtual void Destroy();                             // slot 1
    long RefCount;                                      // +0x04
};
template<class T> class CDefPointer { public:
    T* Object;
    CDefPointer() : Object(0) { }
    ~CDefPointer() { if (Object) { if (--Object->RefCount == 0) Object->Destroy(); } }
    T* operator->() const { return Object; }
};
class CSpecialEffectsDef : public CDefBase { public:
    bool GetEffectFromString(const CCharString& name, long& value) const;   // 0x00669D30 // agentNF16: Ego_r/FableWin ?GetEffectFromString@CSpecialEffectsDef@@QBE_NABVCCharString@@AAJ@Z
};
// Naming (NF438 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x0065FBA4 ?GetPSoundPair@CSoundMap@@QBEPBVCSoundPair@@ABVCCharString@@@Z (was ?GetPSound@CSoundMap@@QBEPBJABVCCharString@@@Z)
class CSoundPair;
class CSoundMap { public:
 public: CSoundPair const* GetPSoundPair(CCharString const&) const; };
class CEntitySoundDef : public CDefBase { public:
    unsigned char _pad08[0x28 - 0x08];
    CSoundMap     SoundMap;                             // +0x28
};
class CDefClassBase : public CDefBase { public:
    bool GetSubDef(CDefPointer<CSpecialEffectsDef>* out);       // 0x00669580
    bool GetSubDef(CDefPointer<CEntitySoundDef>* out);          // 0x0065F604
};
void* FindSubDef_CSpecialEffectsDef(CDefClassBase* defClass);  // stand-in callees of the stand-in bodies below
void* FindSubDef_CEntitySoundDef(CDefClassBase* defClass);
long Lookup_CSpecialEffectsDef(CSpecialEffectsDef* def, const CCharString& name);
#pragma auto_inline(off)
__declspec(noinline) bool CDefClassBase::GetSubDef(CDefPointer<CSpecialEffectsDef>* out)
{
    void* def = FindSubDef_CSpecialEffectsDef(this);
    if (!def)
        return false;
    out->Object = (CSpecialEffectsDef*)def;
    return true;
}
__declspec(noinline) bool CDefClassBase::GetSubDef(CDefPointer<CEntitySoundDef>* out)
{
    void* def = FindSubDef_CEntitySoundDef(this);
    if (!def)
        return false;
    out->Object = (CEntitySoundDef*)def;
    return true;
}
__declspec(noinline) bool CSpecialEffectsDef::GetEffectFromString(const CCharString& name, long& value) const
{
    long found = Lookup_CSpecialEffectsDef(const_cast<CSpecialEffectsDef*>(this), name);
    if (found < 0)
        return false;
    value = found;
    return true;
}
#pragma auto_inline(on)
struct CDefClassReference {                             // a counted reference to the thing's def class
    CDefClassBase* m_p;
    CDefClassReference(CDefClassBase* p) : m_p(p) { if (m_p) ++m_p->RefCount; }
    ~CDefClassReference() { if (m_p) { if (--m_p->RefCount == 0) m_p->Destroy(); } }
    CDefClassBase* operator->() const { return m_p; }
};
class CSoundInit {
public:
    float Volume, Pitch, Pan;
    long NoPlays, PlaybackType;
    unsigned long GainFaderBits, PitchFaderBits;
    long OverrideID;
    CSoundInit() : Volume(1.0f), Pitch(1.0f), Pan(0.0f), NoPlays(1), GainFaderBits(0), PitchFaderBits(0), OverrideID(-1)
    {
        PlaybackType = 1;
    }
};
class CTCSoundPlayer { public:                                 // interface 0x10
    unsigned long PlayUnattachedSample(long sound, const CSoundInit& init, bool a, bool b);   // 0x0066ACE0 (NF306: Ego_r + FableWin QAEKJABVCSoundInit@@_N1; was PlaySound(long, const CSoundInit&, long, long))
};
class CThing { public:
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];                     // +0x20
    CInterfaceMap m_interfaces;                         // +0x44
    unsigned char _pad54[0x1c];
    CDefClassBase* m_pDef;                              // +0x70
    unsigned char _pad74[0x91 - 0x74];
    unsigned char m_flags91;                            // +0x91 bit 0: dead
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
};
class CThingCreatureBase : public CThing { public: };
class CTCDParticleEmitter { public:
    static CThing* __fastcall Create(long a0, C3DVector const&a1, bool a2);   // 0x006E0880 (Ego_r.pdb ?Create@CTCDParticleEmitter@@SIPAVCThing@@JABVC3DVector@@_N@Z)
};

class CBaseObject;
struct CBaseIntelligentPointer {
    void*   __vftable;
    CThing* m_pItem;                                    // +0x04
    CBaseObject* GetPItem() const;                           // 0x00A01B50
    operator CThing*() const { return ((CThing*)GetPItem()); }
};
struct CIntelligentPointerCreature : CBaseIntelligentPointer {
    CThingCreatureBase* GetPItem() const { return (CThingCreatureBase*)CBaseIntelligentPointer::GetPItem(); }
};
#include "engine/CTCCreatureModeManager.h"
#include "engine/CCountedPointer.h"
namespace NCreatureMode {
struct CModeBriarRoseTeleportIntangible : CTCCreatureModeManager::CModeBase {
    unsigned char _pad[0x80 - 0x1c];
    CModeBriarRoseTeleportIntangible(CThing& owner, CThingCreatureBase& enemy);   // 0x008C3700
    virtual unsigned long GetType() const;
};
}
class CCombatActionBase {
public:
    virtual void Initialise();                          // 0x00857520
    unsigned char           _pad04[4];
    CBaseIntelligentPointer PCreature;                  // +0x08
    unsigned char           _pad10[0x114 - 0x10];
    void SetCombatAnimation(const CCharString& name);     // 0x008574D0
};
class CCreatureAction_BriarRoseInvulnerableTeleport : public CCombatActionBase {
public:
    CIntelligentPointerCreature PEnemy;                 // +0x114 (PDB +0x12c)
    virtual void Initialise();
};

void CCreatureAction_BriarRoseInvulnerableTeleport::Initialise()
{
    CTCSoundPlayer* soundPlayer;
    {
        CCharString name("INVULNERABLE_OUT_OF");
        SetCombatAnimation(name);
    }
    CCombatActionBase::Initialise();
    CTCCreatureModeManager* modeManager;
    if (((CThing*)PCreature.GetPItem())->GetInterface(&modeManager, 0x31) && PEnemy.GetPItem() && !(PEnemy.GetPItem()->m_flags91 & 1))
        modeManager->AddMode(CCountedPointer<CTCCreatureModeManager::CModeBase>(new NCreatureMode::CModeBriarRoseTeleportIntangible(*(CThing*)PCreature, *PEnemy.GetPItem())));
    CDefPointer<CSpecialEffectsDef> effects;
    long effect = 0;
    if (CDefClassReference(((CThing*)PCreature.GetPItem())->m_pDef)->GetSubDef(&effects) && effects->GetEffectFromString("TELEPORT_POP", effect))
        CTCDParticleEmitter::Create(effect, ((CThing*)PCreature.GetPItem())->GetPos(), false);
    CDefPointer<CEntitySoundDef> sounds;
    if (((CThing*)PCreature.GetPItem())->GetInterface(&soundPlayer, 0x10) && CDefClassReference(((CThing*)PCreature.GetPItem())->m_pDef)->GetSubDef(&sounds)) {
        const long* sound = reinterpret_cast<long const*>(reinterpret_cast<const CSoundMap*>(&(sounds->SoundMap))->GetPSoundPair("TELEPORT_AWAY_WANK"));
        if (sound)
            soundPlayer->PlayUnattachedSample(*sound, CSoundInit(), false, false);
    }
}