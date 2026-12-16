// CTCTeleporter::FrameUpdate() -- finish a teleport held back for a tutorial; otherwise, while the hero is in the teleporter's region, activate the teleporter for named guild markers, start teleporting (or a tutorial) when the hero steps inside the radius, keep the active particle effect alive, and kill it when teleporting is disabled
// Leaf: ?FrameUpdate@CTCTeleporter@@UAEXXZ
// NF179 (PRIORITY q12048): CTCBase::GetWorldMap 0x00686D30 declared in place on the row's existing local CTCBase model under the
//   Ego_r.pdb 0x006B2120 / FableWin.pdb 0x02191500 spelling ?GetWorldMap@CTCBase@@IAEAAVCWorldMap@@XZ (protected, returns CWorldMap&; the
//   other 32 landed referencers bind it); was the derived stand-in ?GetWorldMap@CTCTeleporter@@QAEPAVCWorldMap@@XZ.
// NF167 (2026-11-20, q11926): 0x00686D20 respelt from the stand-in CTCTeleporter::GetRegionManager (CRegionManager*) to the protected const
//   ?PeekWorldMap@CTCBase@@IBEABVCWorldMap@@XZ in place on the row's own local CTCBase model; the slot-10 call is CWorldMap::IsMapLoaded
//   (Ego_r ?IsMapLoaded@CWorldMap@@UBE_NJ@Z), now on the row's own local CWorldMap model (the CRegionManager stand-in struct is gone).
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 2 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). By-value members re-padded to the header layout (re-padded by-value maps +8).
// Naming wave 18: the global stand-in g_pPlayerGui (0x013B8790) is the private static CCountedPointer<CPlayerGui>
//   CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) @ 0x007E00D0, 858 bytes, plain `ret`.
// Naming wave 25 (DECISIONS_W24_RESOLVED item 7): 0x00686A80 is ?PeekWorld@CTCBase@@IBEABVCWorld@@XZ (Ego_r / FableWin), declared on
//   the CTCBase base (was CTCTeleporter::GetWorld returning CWorld*); the two reads (Paused, TeleportingEnabled) go through the const CWorld&.
// Callees: CTCBase getters 0x00686A80 (world) / 0x00686D30 (world map) / 0x00686D20 / 0x00686D40 / 0x00686D50 (labels
//   "CViewBase::GetDisplayEngine" are propagated); CPlayerManager getters 0x00449960 / 0x00449970; CPlayer::GetPControlledCreature
//   0x00487DC0; CTCTeleporter::StartTeleporting 0x007DFF90; CWorldMap::GetRegionNumberMapIsIn 0x004FC190 / the current
//   region 0x004FB150; CCharString::operator!= 0x0099E960; the player GUI refresh 0x004378C0 on (&CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get()) 0x013B8790;
//   IS_THING_ALIVE<CThingPlayerCreature*> 0x0043DBD0 / IS_THING_ALIVE<CIntelligentPointer<CThing> > 0x004CC340 (`__fastcall`);
//   CThing::GetPos 0x004C73D0 / Kill 0x004C9B80; LowerBound 0x0040F020 (interfaces 0x29 hero, 0x4B emitter);
//   CTCHero::GiveTutorialForCategory 0x006C9FA0; particle Create 0x006E0880 (`__fastcall`); CIntelligentPointer<CThing>
//   (CThing*) 0x004A96F0 / operator= 0x004A9760 / ~ 0x00A01C10 / GetPItem 0x00A01B50; CTCDParticleEmitter::AttachToThing
//   0x006E0BE0 / SetAlwaysUpdate 0x006E0590; CCharString 0x0099EBF0 / ~ 0x0099EAE0.
// Layout (retail CTCTeleporter = Ego_r.pdb, packed): PDef +0x0c, Active +0x10, Activated +0x11, HeroInsideRadius +0x12,
//   PParticle +0x13, WaitingForTutorialToFinish +0x1b; CTeleporterDef Radius +0x28, ParticleEffect +0x2c, flag +0x30.
// Layout (supersedes any local-model note above): engine/CWorld.h now has the retail STLport 4.6 offsets, so the data
//   members come from the shared header; the class below keeps only the declarations this body needs.
#include "fable_compiler.h"
#define CWorld CWorldDonor
#include "engine/CWorld.h"
#undef CWorld
#include "engine/C3DVector.h"
class CTCBase;
class CBaseObject;
class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length = -1);   // 0x0099EBF0
    ~CCharString();                                     // 0x0099EAE0
    bool operator!=(const char* text) const;            // 0x0099E960
};
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CThing { public:
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];                     // +0x20
    CInterfaceMap m_interfaces;                         // +0x44
    unsigned char _pad54[0x20];
    CCharString ScriptName;                             // +0x74 (descriptive)
    unsigned char _pad78[0x8e - 0x78];
    short RegionMapIndex;                               // +0x8e (descriptive)
    unsigned char _pad90;
    unsigned char m_flags;                              // +0x91 bit 0: dead
    unsigned long HasTC(long t) const { return m_presentBits[t >> 5] & (1UL << (t & 31)); }
    template<class T> FABLE_FORCEINLINE T* GetInterface(long wanted)
    {
        if (HasTC(wanted)) {
            ETCInterfaceType type = (ETCInterfaceType)(wanted);
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound(type);
            return (T*)((it == map->end() || wanted < it->first) ? map->end() : it)->second;
        }
        return 0;
    }
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
    {
        if (HasTC(interfaceType)) {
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
    const C3DVector& GetPos() const;               // 0x004C73D0
    void Kill(bool immediately);                        // 0x004C9B80
};
class CThingPlayerCreature : public CThing { public: };
template <class T> __declspec(noinline) bool __fastcall IS_THING_ALIVE(const T& thing)   // 0x0043DBD0 (T = CThingPlayerCreature*: fed by GetPControlledCreature 0x00487DC0 at 25 of 32 retail call sites)
{
    // HP15 (R502-2): engine/ThingAlive.h's body shape (two returns: retail `mov al,1 ; ret` / `xor al,al ; ret`), so the copy is EQ
    // at 0x0043DBD0; CThing's dead bit +0x91 (IsDead) read through the row's local model.
    if (thing != 0) {
        if (!(reinterpret_cast<const unsigned char*>(thing)[0x91] & 1))
            return true;
    }
    return false;
}

#pragma pack(push, 1)
struct CBaseIntelligentPointer {
    virtual void v00();
    void* m_pData;
    virtual ~CBaseIntelligentPointer();                         // 0x00A01C10
    CBaseObject* GetPItem() const;                           // 0x00A01B50
};
template <class T> class CIntelligentPointer;
template <> class CIntelligentPointer<CThing> : public CBaseIntelligentPointer { public:
    CIntelligentPointer(CThing* item);                  // 0x004A96F0
    CIntelligentPointer& operator=(const CIntelligentPointer& other);   // 0x004A9760
};
#pragma pack(pop)
template <> bool __fastcall IS_THING_ALIVE<CIntelligentPointer<CThing> >(const CIntelligentPointer<CThing>& p);   // 0x004CC340 (Ego_r/FableWin ??$IS_THING_ALIVE@V?$CIntelligentPointer@VCThing@@@@@@YI_NABV?$CIntelligentPointer@VCThing@@@@@Z)

class CTCDParticleEmitter {
public:
    static CThing* __fastcall Create(long a0, C3DVector const&a1, bool a2);   // 0x006E0880 (Ego_r.pdb ?Create@CTCDParticleEmitter@@SIPAVCThing@@JABVC3DVector@@_N@Z)
private: public:                            // interface 0x4B
    void AttachToThing(CThing& thing, long attachType, const CCharString& helperName, long helperIndex, float offset);   // 0x006E0BE0
    void SetAlwaysUpdate(bool always);                  // 0x006E0590
};
#define FABLE_RETAIL_TUTORIAL_CATEGORIES_PASS26   // NF315: the shared ETutorialCategory enum (Ego_d TPI 0xCE58) for the PDB parameter type
#include "engine/ETutorialCategory.h"
class CTCHero { public:                                        // interface 0x29
    bool GiveTutorialForCategory(ETutorialCategory category, bool force);   // 0x006C9FA0 (NF315: ?GiveTutorialForCategory@CTCHero@@QAE_NW4ETutorialCategory@@_N@Z, Ego_r + FableWin)
};
class CPlayer { public:
    CThingPlayerCreature* GetPControlledCreature() const;         // 0x00487DC0
};
class CPlayerManager { public:
    const CPlayer& GetMainPlayer() const;                // 0x00449960 ?GetMainPlayer@CPlayerManager@@QBEABVCPlayer@@XZ (Ego_r / FableWin; NF153: was the stand-in GetPlayer_00449960)
    CPlayer& GetMainPlayer();                           // 0x00449970
};
class CWorld : public CWorldDonor {
 public:
};
class CWorldMap { public:
    long GetRegionNumberMapIsIn(long mapIndex) const;         // 0x004FC190
    long GetLoadedRegion() const;                            // 0x004FB150
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual bool IsMapLoaded(long mapIndex) const;      // slot 10 (+0x28) ?IsMapLoaded@CWorldMap@@UBE_NJ@Z (Ego_r; engine/CWorldMap.h)
};
#include "engine/CCountedPointer.h"
template <class T> class CTBaseSingletonNoDefaultAlloc {              // the CRTP singleton base of CPlayerGui
    static CCountedPointer<T> PClass;                                // 0x013B8790 ?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A (private static)
public:
    static T& __fastcall Get() { return *PClass; }                   // Ego_r / FableWin ?Get@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@SIAAVCPlayerGui@@XZ (inline)
};
class CPlayerGui { public:
    unsigned char _pad00[0xfd];
    bool TutorialShowing;                               // +0xfd (descriptive)
    void UpdateMiniMapMarkers(bool a);                  // 0x004378C0
};

class CTeleporterDef { public:
    unsigned char _pad00[0x28];
    float Radius;                                       // +0x28
    long ParticleEffect;                                // +0x2c
    bool GuildMarkerOnly;                               // +0x30 (descriptive)
};
struct CTeleporterDefPointer {
    CTeleporterDef* Object;
    CTeleporterDef* operator->() const { return Object; }
    bool IsGuildMarkerOnly() const { return Object->GuildMarkerOnly; }
};

#pragma pack(push, 1)
class CTCBase { public:
    virtual void v00();
protected:
    const CWorld& PeekWorld() const;                    // 0x00686A80 ?PeekWorld@CTCBase@@IBEABVCWorld@@XZ (Ego_r / FableWin)
    CPlayerManager& GetPlayerManager();                 // 0x00686D40 ?GetPlayerManager@CTCBase@@IAEAAVCPlayerManager@@XZ (Ego_r / FableWin)
    const CWorldMap& PeekWorldMap() const;              // 0x00686D20 ?PeekWorldMap@CTCBase@@IBEABVCWorldMap@@XZ (Ego_r 0x006B2110 / FableWin 0x021914E0; NF167 q11926)
    const CPlayerManager& PeekPlayerManager() const;    // 0x00686D50 ?PeekPlayerManager@CTCBase@@IBEABVCPlayerManager@@XZ (Ego_r / FableWin, engine/CTCBase.h; NF153: was the stand-in CTCTeleporter::GetPlayerManager2)
    CWorldMap& GetWorldMap();                           // 0x00686D30 ?GetWorldMap@CTCBase@@IAEAAVCWorldMap@@XZ (Ego_r / FableWin, protected; NF179 q12048)
};
class CTCTeleporter : public CTCBase { public:
    CThing* ParentThing;                                // +0x04
    unsigned char _pad08[4];
    CTeleporterDefPointer PDef;                         // +0x0c
    bool Active;                                        // +0x10
    bool Activated;                                     // +0x11
    bool HeroInsideRadius;                              // +0x12
    CIntelligentPointer<CThing> PParticle;                      // +0x13
    bool WaitingForTutorialToFinish;                    // +0x1b
private:
    void StartTeleporting(CThingPlayerCreature& player);  // 0x007DFF90 (Ego_r + FableWin: private)
public:
    virtual void FrameUpdate();
};
#pragma pack(pop)

void CTCTeleporter::FrameUpdate()
{
    if (WaitingForTutorialToFinish) {
        if (CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().TutorialShowing || PeekWorld().Paused)
            return;
        WaitingForTutorialToFinish = false;
        CThingPlayerCreature* hero = PeekPlayerManager().GetMainPlayer().GetPControlledCreature();
        if (hero && !(hero->m_flags & 1))
            StartTeleporting(*hero);
        return;
    }
    long mapIndex = ParentThing->RegionMapIndex;
    long region = GetWorldMap().GetRegionNumberMapIsIn(mapIndex);
    if (GetWorldMap().GetLoadedRegion() == region) {
    if (!Activated) {
        if (!PDef.IsGuildMarkerOnly()) {
            CThing* parent = ParentThing;
            if (parent->ScriptName != "HERO_GUILD_TELEPORT_MARKER" && Active != true) {
                Active = true;
                Activated = true;
                CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().UpdateMiniMapMarkers(false);
            }
        }
    }
    if (!PDef.Object)
        return;
    if (!PeekWorldMap().IsMapLoaded(ParentThing->RegionMapIndex))
        return;
    if (PeekWorld().TeleportingEnabled) {
    CThingPlayerCreature* hero = GetPlayerManager().GetMainPlayer().GetPControlledCreature();
    if (IS_THING_ALIVE(hero)) {
        const C3DVector& myPos = ParentThing->GetPos();
        const C3DVector& heroPos = hero->GetPos();
        float dx = heroPos.X - myPos.X;
        float dy = heroPos.Y - myPos.Y;
        float radius = PDef->Radius;
        if (dx * dx + dy * dy < radius * radius) {
            if (!Activated) {
                if (PDef->GuildMarkerOnly) {
                    CThing* parent = ParentThing;
                    if (parent->ScriptName != "HERO_GUILD_TELEPORT_MARKER" && Active != true) {
                        Active = true;
                        Activated = true;
                        CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().UpdateMiniMapMarkers(false);
                    }
                }
            }
            if (!Active)
                return;
            if (!HeroInsideRadius) {
                HeroInsideRadius = true;
                CTCHero* heroTC = hero->GetInterface<CTCHero>(0x29);
                if (heroTC && heroTC->GiveTutorialForCategory(TUTORIAL_CATEGORY_TELEPORTING, false)) {
                    WaitingForTutorialToFinish = true;
                    return;
                }
                StartTeleporting(*hero);
            }
        } else
            HeroInsideRadius = false;
    }
    if (!Active)
        return;
    if (((CThing*)PParticle.GetPItem()))
        return;
    {
        CIntelligentPointer<CThing> particle(CTCDParticleEmitter::Create(PDef->ParticleEffect, *(&ParentThing->GetPos()), false));
        PParticle = particle;
    }
    if (!((CThing*)PParticle.GetPItem()))
        return;
    CTCDParticleEmitter* emitter = 0;
    ((CThing*)PParticle.GetPItem())->GetInterface(&emitter, 0x4b);
    emitter->AttachToThing(*ParentThing, 1, "", 0, 0.0f);
    emitter->SetAlwaysUpdate(true);
    } else {
        if (IS_THING_ALIVE(PParticle)) {
            ((CThing*)PParticle.GetPItem())->Kill(true);
            CIntelligentPointer<CThing> none(0);
            PParticle = none;
        }
    }
    } else
        HeroInsideRadius = true;
}