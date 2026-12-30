// NScript::CQ_TraderEscortScript::CRockTrollTrigger::Main() -- the trader-escort earth-troll trigger: register an alive-filter over Me, wait until the hero is within the script def's TE_EarthTrollTriggerDistance, then (once) play the Darkwood trader-troll cut-scene with the hero cast inside a paused movie sequence unless it was already shown, and remove Me
// Leaf: ?Main@CRockTrollTrigger@CQ_TraderEscortScript@NScript@@EAEXXZ
// Plan phase 4 (2026-11-05), CScriptThing wave: the local CScriptThing stand-in replaced by the shared engine/CScriptThing.h under FABLE_RETAIL_NSCRIPT (RTTI CScriptThing : CBaseClass, vtable 0x01238C8C, PImp +0x04; ~CScriptThing 0x004AA840 and the copy 0x004ABE90 declared out of line, as retail calls them here). Also: engine/CCountedPointer.h included first (the header's PImp is a by-value CCountedPointer<CScriptThing>, Data +0x04 / Info +0x08; the row never expands its members).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E0AD40, length 544 bytes, plain `ret`.
// Callees: CIsThingAlive filter (vtable 0x012C32F0) over CScriptThing copy ctor 0x004ABE90 / ~CScriptThing 0x004AA840,
// RegisterFilter 0x00F35B10, IsActiveThreadTerminating 0x00F35B30, IsDistanceBetweenThingsUnder 0x00CBE2FF and
// RunCutsceneMacro 0x00CBFB7D (both __fastcall), scripted-thing handle ctor 0x007E72A0 / dtor 0x007E74D0 / operator=
// 0x008ABD10, CCharString 0x0099EBF0 / 0x0099EAE0, cast map ctor 0x00CDBF70 / dtor 0x00CDBFB0 / operator[] 0x00CD3D2E,
// movie handle ctor 0x006E7B60 / dtor 0x006E7B80; CGameScriptInterface slots 7 NewScriptFrame, 8 StartScriptingEntity,
// 70 GetHero, 108 RemoveThing, 370 StartMovieSequence, 379 PauseAllNonScriptedEntities. Literals "HERO" 0x01255174,
// "" 0x0122D70E, "CS_DARKWOOD_TRADER_TROLL" 0x012DFD20.
// Layout: Ego_r.pdb CRockTrollTrigger (32 bytes): CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14
// (CQ_TraderEscortScript), PMasterData +0x18, RockTrollSpawned +0x1c. CQ_TraderEscortScript ShownEarthTroll PDB +0x85 =
// retail +0x71 (quest-script base 0x14 smaller); CScriptDef TE_EarthTrollTriggerDistance PDB +0xECC = retail +0xE1C.
// Shape: the landed CPrisonRaceWarden::Main 0x00DDD030 (handle / map / movie storage views) and CHTE_Prisoner::Main
// 0x00D69F50 (scoped alive-filter).
// Naming wave 35: identity reg 00e01059 "RockTrollTrigger" in 00e00db0; Alloc 00e03970; vtable 012df634 slot 1; PDB ?Main@CRockTrollTrigger@CQ_TraderEscortScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CRockTrollTrigger::Main (wave3/labels_alloc.tsv); PDB ?Main@CRockTrollTrigger@CQ_TraderEscortScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CRockTrollTrigger@@QAEXXZ`; this source now defines the PDB member (outer stand-in CQ_TraderEscortScript moved into NScript); same bytes.
namespace NScript { class CPredicateBase; }
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"                              // CCharString (agentNF60: was a local stand-in)
#define FABLE_RETAIL_NSCRIPT
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CPredicateBase.h"
namespace NScript {
class CIsThingAlive : public NScript::CPredicateBase { public:                                 // vtable 0x012C32F0: a filter holding a script thing
    CScriptThing m_thing;                              // +0x04
    CIsThingAlive(const CScriptThing& thing) : m_thing(thing) { }
    virtual bool operator()() const;
    virtual CPredicateBase* Clone() const;
    virtual ~CIsThingAlive() { }
};
}
using NScript::CIsThingAlive;
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_NONE };
class CScriptGameResourceObjectScriptedThingBase { public:    // vtable 0x0127094C, 0x10 bytes
    void* _body[3];
    CScriptGameResourceObjectScriptedThingBase();      // 0x007E72A0 (out-of-line ctor; Ego_r/FableWin ??0CScriptGameResourceObjectScriptedThingBase@@QAE@XZ)
    virtual ~CScriptGameResourceObjectScriptedThingBase();                                    // 0x007E74D0 (out-of-line dtor)
    CScriptGameResourceObjectScriptedThingBase& operator=(const CScriptGameResourceObjectScriptedThingBase& other);   // 0x008ABD10
};
class CScriptGameResourceObjectMovieBase { public:            // vtable 0x01260EF4, 0x10 bytes
    void* _body[3];
    CScriptGameResourceObjectMovieBase();              // 0x006E7B60 (out-of-line ctor; Ego_r/FableWin ??0CScriptGameResourceObjectMovieBase@@QAE@XZ)
    virtual ~CScriptGameResourceObjectMovieBase();                                    // 0x006E7B80
};
// Cast map: the shared STLport 4.6 map (stlport/fable_map.h, retail branch), Ego_r.pdb spelling map<CCharString, CScriptGameResourceObjectScriptedThingBase>:
//   no-argument ctor 0x00CDBF70, ~map 0x00CDBFB0 and operator[] 0x00CD3D2E (the last two declared only, as 0x00D29880).
#define FABLE_RETAIL_STLP_MAP
// The tree destructor, clear 0x00CD3699 and _M_erase 0x00CD344A are other rows' COMDATs: declaration only here (NF178b).
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY
#include "stlport/fable_map.h"
void __fastcall RunCutsceneMacro(const CCharString& name, std::map<CCharString, CScriptGameResourceObjectScriptedThingBase>& cast, std::map<CCharString, bool>* flags,
                                 std::map<CCharString, CCharString>* args, bool a5, bool a6);   // 0x00CBFB7D
bool __fastcall IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE2FF
#define VPAD1(a) virtual void a() const;
#define VPAD2(a) VPAD1(a##0) VPAD1(a##1)
#define VPAD4(a) VPAD2(a##0) VPAD2(a##1)
#define VPAD8(a) VPAD4(a##0) VPAD4(a##1)
#define VPAD16(a) VPAD8(a##0) VPAD8(a##1)
#define VPAD32(a) VPAD16(a##0) VPAD16(a##1)
#define VPAD64(a) VPAD32(a##0) VPAD32(a##1)
#define VPAD128(a) VPAD64(a##0) VPAD64(a##1)
#define VPAD256(a) VPAD128(a##0) VPAD128(a##1)
// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/fable_script_def_global.h"          // pGlobalScriptDef 0x0143E90C (CDefPointer<const CScriptDef>; agentNF60: was a local CScriptDef model and `CScriptDef* pGlobalScriptDef`)
namespace NScript {
class CQ_TraderEscortScript {
public:
    unsigned char _pad[0x71];
    bool ShownEarthTroll;                              // +0x71 (PDB +0x85)
public:
    class CRockTrollTrigger;         // the entity class below (naming wave 35)
};
}
using NScript::CQ_TraderEscortScript;
class CEntityScriptBase { public:
    virtual void e00();
    CGameScriptInterface* Game;                        // +0x04
    CScriptThing          Me;                          // +0x08
    bool IsActiveThreadTerminating() const;            // 0x00F35B30
public:
    void SetPredicate(const NScript::CPredicateBase&);   // 0x00F35B10
};
namespace NScript {
class CQ_TraderEscortScript::CRockTrollTrigger : public CEntityScriptBase {
public:
    CQ_TraderEscortScript* ParentClass;                // +0x14
    void*                  PMasterData;                // +0x18
    bool                   RockTrollSpawned;           // +0x1c
private:
    virtual void Main();                          // PDB ?Main@CRockTrollTrigger@CQ_TraderEscortScript@NScript@@EAEXXZ
};
}

void NScript::CQ_TraderEscortScript::CRockTrollTrigger::Main()
{
    {
        CIsThingAlive filter(Me);
        SetPredicate(filter);
    }
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    long distance = pGlobalScriptDef->TE_EarthTrollTriggerDistance;
    while (!IsDistanceBetweenThingsUnder(Me, Game->GetHero(), (float)distance)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    if (!RockTrollSpawned) {
        if (IsActiveThreadTerminating())
            return;
        RockTrollSpawned = true;
        if (!ParentClass->ShownEarthTroll) {
            if (IsActiveThreadTerminating())
                return;
            CScriptGameResourceObjectScriptedThingBase hero;
            Game->StartScriptingEntity(Game->GetHero(), hero, (EScriptAIPriority)4);
            {   // Inferred: scope of the cast map; retail calls ~map 0x00CDBFB0 after the movie handle and before the hero handle's dtor (the old by-hand order)
            std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> cast;
            cast["HERO"] = hero;
            CScriptGameResourceObjectMovieBase movie;
            Game->StartMovieSequence("", movie);
            CGameScriptInterface* game = Game;
            game->PauseAllNonScriptedEntities(true);
            RunCutsceneMacro("CS_DARKWOOD_TRADER_TROLL", cast, 0, 0, false, true);
            ParentClass->ShownEarthTroll = true;
            game->PauseAllNonScriptedEntities(false);
            }
            // ~hero at the end of the block
        }
    }
    Game->RemoveThing(Me, false, true);
}