// CAtmosProcess::CAtmosProcess() -- construct the atmosphere process (day/night state, the atmos block map, rain flags, the rain player pointer, building/reverb state) and, when the sound system exists, hand it the atmos map with the MAIN_SOUND_SETUP listener damping, then load the atmos themes
// Leaf: ??0CAtmosProcess
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006B1960, length 185 bytes, `ret`, returns `this`.
// Sound manager (agentSND2, 2026-11-10): PSoundManager is the shared engine/CASoundManager.h one; the local CSoundSystem model is gone and its slots carry the header names (SetAtmosMap_slot36 -> InitAtmos slot 36).
// Label correction: the catalog/manifest name "CThingCreatureBase::GetCombatAnimationSet" is propagated; the body is a
//   constructor (`mov eax,esi`) storing vtable 0x0125D47C = CAtmosProcess::CMyAtmosMap at +4 (rtti-vtables.tsv; its
//   landed slots 0x006B1580/0x006B15C0) and CIntelligentPointer vtable 0x0125A860 at +0xa; the single caller is
//   CWorld's init code at 0x004A65B3.
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, CCharString(const char*, long) @ 0x0099EBF0 /
//   ~CCharString @ 0x0099EAE0, CDefinitionManager::Get @ 0x0044C6B0 (static `__fastcall`), CDefinitionManager::
//   GetDef<CSoundDef> (const, out by pointer) @ 0x004196B2, the sound system's virtual slot 36 (+0x90: atmos map, damping min, damping
//   range, flags 0x8010; name unproven), a CAtmosProcess theme loader @ 0x006B16B0 (name unproven) and ApplyReverbSettings @ 0x006B1600,
//   the def's virtual Destroy (slot 1).
// Globals: g_pSoundSystem @ 0x013B8394; literal "MAIN_SOUND_SETUP" @ 0x0122EF98.
// Layout: Ego_r.pdb CAtmosProcess is 28 bytes without the map; retail inserts the 4-byte CMyAtmosMap at +4, so
//   DayNightState +0, AtmosMap +4, RainCurrentlyPlaying +8, AtmosSoundsMuted +9, PRainPlayer +0xa (an 8-byte
//   CIntelligentPointer at an odd offset: pack(1) on the pointer classes only), InsideBuilding +0x14 (-1), ReverbType
//   +0x18, ReverbLevel +0x1c. Retail CSoundDef AtmosListenerDampingMin +0x78, AtmosListenerDampingRange +0x7c (PDB
//   +0x90/+0x94: five 12-byte vectors over a 0x3c base).
// Shape: all members in the initialiser list (one zero register); the def lookup is the landed CMusicManager ctor's
//   block-scoped "MAIN_SOUND_SETUP" string with the chained `Get().GetDef(name, &def)`; the def is released by hand
//   without a null test after the two loaders.
class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length);   // 0x0099EBF0
    ~CCharString();                               // 0x0099EAE0
};

class CDefPointeeBase { public:
    virtual void Destroy0();
    virtual void Destroy();                     // slot 1 (+0x04)
    long RefCount;                              // +0x04
};
template <class T> class CDefPointer { public:
    T* Object;
    CDefPointer() : Object(0) { }
};
class CSoundDef : public CDefPointeeBase { public:
    unsigned char _pad08[0x78 - 0x08];
    float AtmosListenerDampingMin;              // +0x78
    float AtmosListenerDampingRange;            // +0x7c
};

class CDefinitionManager { public:
    // Ego_r.pdb: ??$GetDef@VCSoundDef@@@CDefinitionManager@@QBE_NABVCCharString@@PAV?$CDefPointer@$$CBVCSoundDef@@@@@Z (const, out by pointer)
    template <class T> bool GetDef(const CCharString& name, CDefPointer<const T>* out) const;   // 0x004196B2 for T = CSoundDef
};
class CGameDefinitionManager : public CDefinitionManager { public: static CGameDefinitionManager& __fastcall Get(); };   // 0x0044C6B0

class C2DCoordI;
#define FILL10(n) virtual void v##n##0(); virtual void v##n##1(); virtual void v##n##2(); virtual void v##n##3(); \
    virtual void v##n##4(); virtual void v##n##5(); virtual void v##n##6(); virtual void v##n##7(); \
    virtual void v##n##8(); virtual void v##n##9();
#define FABLE_RETAIL_CASOUNDMANAGER_ATMOSMAP
#include "engine/CASoundManager.h"

class CBaseObject;
#pragma pack(push, 1)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#pragma pack(pop)

class CThingMarker;
class CAtmosProcess {
public:
    class CMyAtmosMap : public CASoundManager::CAtmosMap {   // RTTI CAtmosProcess::CMyAtmosMap : CASoundManager::CAtmosMap, vtable 0x0125D47C
    public:
        virtual long GetBlockValue(const C2DCoordI& block);     // 0x006B1580
        virtual float GetBlockHeight(const C2DCoordI& block);   // 0x006B15C0
    };
    long DayNightState;                         // +0x00 EDayNightState
    CMyAtmosMap AtmosMap;                       // +0x04
    bool RainCurrentlyPlaying;                  // +0x08
    bool AtmosSoundsMuted;                      // +0x09
    CIntelligentPointer<CThingMarker> PRainPlayer;   // +0x0a
    long InsideBuilding;                        // +0x14
    long ReverbType;                            // +0x18 EReverbEnvironmentType
    float ReverbLevel;                          // +0x1c
    CAtmosProcess();
    void RegisterAtmosPalette();                // 0x006B16B0 (Ego_r.pdb + FableWin.pdb)
private:
    void ApplyReverbSettings();                 // 0x006B1600 (Ego_r ?ApplyReverbSettings@CAtmosProcess@@AAEXXZ)
public:
};

CAtmosProcess::CAtmosProcess()
    : DayNightState(0), RainCurrentlyPlaying(false), AtmosSoundsMuted(false), InsideBuilding(-1), ReverbType(0), ReverbLevel(0)
{
    if (PSoundManager) {
        CDefPointer<const CSoundDef> soundDef;
        {
            CCharString name("MAIN_SOUND_SETUP", -1);
            CGameDefinitionManager::Get().GetDef(name, &soundDef);
        }
        CSoundDef* def = const_cast<CSoundDef*>(soundDef.Object);
        PSoundManager->InitAtmos(&AtmosMap, def->AtmosListenerDampingMin, def->AtmosListenerDampingRange, 0x8010);
        RegisterAtmosPalette();
        ApplyReverbSettings();
        if (--def->RefCount == 0)
            def->Destroy();
    }
}

#ifdef _MSC_VER
#pragma optimize("s", on)   // mode at the end of the file = mode of the template copies: size
#endif
