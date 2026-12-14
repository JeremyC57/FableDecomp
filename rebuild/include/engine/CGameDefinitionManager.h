#ifndef FABLE_ENGINE_CGAMEDEFINITIONMANAGER_H
#define FABLE_ENGINE_CGAMEDEFINITIONMANAGER_H
#include "engine/CDefinitionManager.h"
#ifdef FABLE_RETAIL_CGAMEDEFINITIONMANAGER_SET_OWNER_PASS30
#include "engine/CCountedPointer.h"
#endif
// Original class V and public CDefinitionManager base: both PDB name sets,
// native RTTI. Native ctor0044c6c2 constructs that base and zeroes d0..dc.
// Both donor TPI sets retain only a forward record for this class; therefore
// the extra native storage is deliberately unnamed until its fields are proven.
#ifdef FABLE_RETAIL_CGAMEDEFINITIONMANAGER_HEROSTATSDEF
class CHeroStatsDef;
#endif
#if defined(FABLE_RETAIL_CGAMEDEFINITIONMANAGER_GLOBALDEF) || defined(FABLE_RETAIL_CGAMEDEFINITIONMANAGER_GLOBAL)
class CGlobalDef;
#endif
#ifdef FABLE_RETAIL_CGAMEDEFINITIONMANAGER_ENVIRONMENTDEF
class CEnvironmentDef;
#endif
#ifdef FABLE_RETAIL_CGAMEDEFINITIONMANAGER_DEFPOINTERS
class CGlobalDef;
class CEngineDef;
class CEnvironmentDef;
class CHeroStatsDef;
#endif
class CGameDefinitionManager : public CDefinitionManager {
#ifdef FABLE_RETAIL_CGAMEDEFINITIONMANAGER_SET_OWNER_PASS30
protected:
    static CCountedPointer<CGameDefinitionManager> PClass;
#endif
public:
    static CGameDefinitionManager& __fastcall Get();
#if defined(FABLE_RETAIL_CMAINGAMECOMPONENT_INIT_PASS30) || defined(FABLE_RETAIL_CGAMEDEFINITIONMANAGER_SET_OWNER_PASS30)
    static bool FABLE_FASTCALL IsAllocated();
    static void FABLE_FASTCALL Set(CGameDefinitionManager*);
#endif
    CGameDefinitionManager();
    virtual ~CGameDefinitionManager();
    virtual void InitAndCompile();
#ifndef FABLE_RETAIL_CGAMEDEFINITIONMANAGER
    template<class T> bool GetDef(long,CDefPointer<T>&) const;
#endif // retail: no CGameDefinitionManager::GetDef in Ego_r.pdb / FableWin.pdb; callers reach CDefinitionManager::GetDef(long,CDefPointer<const T>*) (0x008EDFF0)
#ifdef FABLE_RETAIL_CGAMEDEFINITIONMANAGER_GLOBAL
    // Original FW01aa0c60 returns *CDefPointer<const CGlobalDef> at donor118/nativeD0.
    const CGlobalDef& PeekGlobalDef()const{return *PGlobalDef;}
#endif
#ifdef FABLE_RETAIL_CGAMEDEFINITIONMANAGER_DEFPOINTERS
    // Retail opt-in (wfE11, row 0x0044C72B CGameDefinitionManager::InitAndCompile): the four cached def pointers d0..dc the native
    // ctor 0x0044C6C2 zeroes, typed CDefPointer<const T> as InitAndCompile fills them through CDefinitionManager::GetDef<T>(name, 1, &p)
    // (0x0044E98D GetDef<CGlobalDef> 0x0043FEB0 +0xD0, GetDef<CEngineDef> 0x00430096 +0xD4, GetDef<CEnvironmentDef> 0x00451354 +0xD8,
    // GetDef<CHeroStatsDef> 0x004513B9 +0xDC). Names descriptive (both manager records are forward-only). No layout change.
public:
#ifdef FABLE_RETAIL_CONTROL_SCHEME_PASS32
    CDefPointer<const CGlobalDef> GetPGlobalDef() const {return PGlobalDef;}
#endif
    CDefPointer<const CGlobalDef> PGlobalDef;                           // +0xd0 (descriptive name)
    CDefPointer<const CEngineDef> PEngineDef;                           // +0xd4 (descriptive name)
    CDefPointer<const CEnvironmentDef> PEnvironmentDef;                 // +0xd8 (descriptive name)
    CDefPointer<const CHeroStatsDef> PHeroStatsDef;                     // +0xdc (descriptive name)
#ifdef FABLE_RETAIL_HUD_STAMINA_PASS30
    // FableWin 01E64AF0 returns a counted copy of the cached definition.
    CDefPointer<const CHeroStatsDef> GetPHeroStatsDef() const { return PHeroStatsDef; }
#endif
#else
#ifdef FABLE_RETAIL_CGAMEDEFINITIONMANAGER_HEROSTATSDEF
    // Nested opt-in (chunk 794, row 0x007039A0 CThingObject::OnHit): the hero-stats definition the native ctor zeroes in the d0..dc block,
    // read at +0xDC by CTCHeroStats::ApplyPenaltyForDeath 0x0057DE14 (landed) and by OnHit (`mov edx,[eax+0DCh]` off PeekDefinitionManager).
    // No PDB layout records this class (forward record only), so the member name is descriptive. No layout change.
#ifdef FABLE_RETAIL_CGAMEDEFINITIONMANAGER_GLOBALDEF
    // Nested opt-in (chunk 1023, row 0x006E3EC0 NSpeechGainManager::Initialise): the global definition read at +0xD0 (`mov ecx,
    // [eax+0D0h]` off the world's definition manager, then CGlobalDef::DialogueLayers +0x10C); Ego_r / FableWin
    // ?PeekGlobalDef@CGameDefinitionManager@@QBEABVCGlobalDef@@XZ (inline: no call in retail). Member name descriptive (forward
    // record only; the accessor pair GetPGlobalDef / PeekGlobalDef names it). No layout change.
public:
    const CGlobalDef& PeekGlobalDef()const{return *PGlobalDef;}
    const CGlobalDef* PGlobalDef;                                        // +0xd0 (descriptive name)
private:
    unsigned char _pad_0xd4[8];
#else
private:
    unsigned char _pad_0xd0[12];
#endif
public:
#ifdef FABLE_RETAIL_CGAMEDEFINITIONMANAGER_PEEKHEROSTATSDEF
    // Retail opt-in (Codex pass 17): FableWin01d87170 returns the object at nativeDC.
    const CHeroStatsDef& PeekHeroStatsDef()const{return *PHeroStatsDef;}
#endif
    const CHeroStatsDef* PHeroStatsDef;                                  // +0xdc (descriptive name)
#elif defined(FABLE_RETAIL_CGAMEDEFINITIONMANAGER_GLOBALDEF)
public:
    const CGlobalDef& PeekGlobalDef()const{return *PGlobalDef;}          // see the nested opt-in above
    const CGlobalDef* PGlobalDef;                                        // +0xd0 (descriptive name)
private:
    unsigned char _pad_0xd4[12];
#else
private:
#ifdef FABLE_RETAIL_CGAMEDEFINITIONMANAGER_GLOBAL
    // PGlobalDef is descriptive: both original manager records are forward-only.
    CDefPointer<const CGlobalDef> PGlobalDef;
    unsigned char _pad_0xd4[12];
#elif defined(FABLE_RETAIL_CGAMEDEFINITIONMANAGER_ENVIRONMENTDEF)
    // Opt-in (row 0x006B3FF0 CEnvironment::Update): FableWin.pdb ?PeekEnvironmentDef@CGameDefinitionManager@@QBEABVCEnvironmentDef@@XZ
    // (0x02455340; Ego_r 0x0178FAAA), inline in retail: Update reads `mov eax,[ecx+0D8h]` off the environment's manager, then the def's
    // RainSplashParticle +0x100 (the landed CEnvironment::BuildThemes 0x006B3350 / ctor 0x006B4900 read the same word). Member name
    // descriptive (forward record only). No layout change.
    unsigned char _pad_0xd0[8];
public:
    const CEnvironmentDef& PeekEnvironmentDef() const { return *PEnvironmentDef; }
    const CEnvironmentDef* PEnvironmentDef;                               // +0xd8 (descriptive name)
private:
    unsigned char _pad_0xdc[4];
#else
    unsigned char _pad_0xd0[16];
#endif
#endif
#endif // FABLE_RETAIL_CGAMEDEFINITIONMANAGER_DEFPOINTERS
};
FABLE_STATIC_ASSERT_AT(82, sizeof(CGameDefinitionManager)==0xe0);
#ifdef FABLE_RETAIL_CGAMEDEFINITIONMANAGER_SET_OWNER_PASS30
// Both donors and retail 0044C725 call the out-of-line 00450142 specialization.
template<> void CCountedPointer<CGameDefinitionManager>::Reset(CGameDefinitionManager*);
#endif
#endif
