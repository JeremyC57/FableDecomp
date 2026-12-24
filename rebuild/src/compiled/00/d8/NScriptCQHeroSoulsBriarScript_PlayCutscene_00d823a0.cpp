// NScript::CQ_HeroSoulsBriarScript::PlayCutscene(CCharString name) -- play a Briar Rose cut-scene: take the hero under scripted control, cast him as HERO and the quest's Briar Rose handle as ROSE, then run the named cut-scene inside a paused movie sequence with the movie camera fixed, and clear the cut-scene arguments
// Leaf: ?PlayCutscene@CQ_HeroSoulsBriarScript@NScript@@QAEXVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00D823A0, 667 bytes (`ret 4`; the by-value name is destroyed by the callee).
//   Catalog label CWomanToAttract::DoLeavingCutscene is propagated and wrong: the callers are CQ_HeroSoulsBriarScript::Main
//   0x00D80E40 and CBriarRose::Main 0x00D82640, `this` holds the CGameScriptInterface at +0x40 (a quest script, not an
//   entity script), and FableWin.pdb names ?PlayCutscene@CQ_HeroSoulsBriarScript@NScript@@QAEXVCCharString@@@Z.
// Callees: CBaseObject ctor/dtor/operator= 0x0099A380 / 0x0099A430 / 0x0099A3B0, CCharString 0x0099EBF0 / 0x0099EAE0, CRT
//   malloc 0x00BFEA0E / free 0x00BFEA14 (cast-map header), operator delete 0x00BFE9BC, cast map operator[] 0x00CD3D2E and
//   _M_erase 0x00CD344A, argument map clear 0x009AACE0, movie PImp dtor 0x006E7AB0, cut-scene runner 0x00CBFB7D (__fastcall);
//   CGameScriptInterface slots 8 StartScriptingEntity, 70 GetHero, 370 StartMovieSequence, 371 FixMovieSequenceCamera,
//   379 PauseAllNonScriptedEntities. Literals "HERO" 0x01255174, "ROSE" 0x012CC604, "" 0x0122D70E.
// Layout (retail = Ego_r.pdb - 0x14, 12-byte STLport maps): Game +0x40, PlayedBriarCS +0x48, seh_BriarRose +0x4c (PDB +0x60),
//   csargs +0x5c (PDB +0x70).
// Shape: the landed CQ_WaspBossScript::WaspIntro 0x00E12F20 model (local cast map with malloc'd header, implicit-literal
//   movie name, one named copy of Game for the pause pair); here the cast map's destructor is inline (free of the header).
// Pick-any: ?clear@?$_Rb_tree@VCCharString@@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@U?$_Select1st@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@U?$less@VCCharString@@@3@V?$allocator@U?$pair@$$CBVCCharString@@VCScriptGameResourceObjectScriptedThingBase@@@std@@@3@@std@@QAEXXZ (the cast map's tree clear() (home 0x00CD3699, a size copy)) is emitted here but not referenced; the copy is the one the landed 0x00D32630 emits (PK_DEBT).
#include "fable_compiler.h"
extern "C" void* __cdecl malloc(unsigned int size);     // 0x00BFEA0E
extern "C" void __cdecl free(void* block);              // 0x00BFEA14
class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length = -1);    // 0x0099EBF0
    ~CCharString();                                     // 0x0099EAE0
};
void operator delete(void* p);                          // 0x00BFE9BC (MSVCR71)
enum EScriptAIPriority { SCRIPT_AI_PRIORITY_NONE };

#include "engine/CCountedPointer.h"


struct CScriptThingImp;
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
// Retail expands these at this row's sites (the local model had them in class): defined inline after the header.
inline CScriptThing::~CScriptThing() {}

#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"                       // : CBaseClass, vtable 0x0129A7D8 (~ slot 0, Validate slot 1)
class CScriptGameResourceObjectBase : public CBaseObject { public:    // vtable 0x0126008C
    virtual ~CScriptGameResourceObjectBase() {}
};
class CScriptGameResourceObjectScriptedThingBase : public CScriptGameResourceObjectBase { public:   // vtable 0x0127094C
    CCountedPointer<CScriptThingImp> PImp;
    // implicit destructor; out of line: 0x007E74D0
    FABLE_FORCEINLINE CScriptGameResourceObjectScriptedThingBase& operator=(const CScriptGameResourceObjectScriptedThingBase& other)
    {                                                   // out of line: 0x008ABD10
        CBaseObject::operator=(other);
        PImp = other.PImp;
        return *this;
    }
};
struct CMovieImpPointer {
    void* Data;
    void* Info;
    CMovieImpPointer() : Data(0), Info(0) {}
    ~CMovieImpPointer();                                // 0x006E7AB0
};
class CScriptGameResourceObjectMovieBase : public CScriptGameResourceObjectBase { public:   // vtable 0x01260EF4
    CMovieImpPointer PImp;
};

#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_INDEX_DECL_ONLY            // operator[] 0x00CD3D2E
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY          // _M_erase 0x00CD344A
#include "stlport/fable_map.h"
extern template void std::map<CCharString, CCharString>::clear();   // 0x009AACE0
typedef std::map<CCharString, CScriptGameResourceObjectScriptedThingBase> CCutsceneCastMap;
typedef std::map<CCharString, bool> CCutsceneFlagMap;
typedef std::map<CCharString, CCharString> CCutsceneArgMap;
void __fastcall RunCutsceneMacro(const CCharString& name, CCutsceneCastMap& cast, CCutsceneFlagMap* flags, CCutsceneArgMap* args, bool a5, bool a6);   // 0x00CBFB7D

// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"

namespace NScript {
// CScriptBase: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40).
#include "engine/CScriptBase.h"

class CQ_HeroSoulsBriarScript : public CScriptBase { public:
    CGameScriptInterface* Game;                         // +0x40
    void*                 PMasterData;                  // +0x44
    bool                  PlayedBriarCS;                // +0x48
    CScriptGameResourceObjectScriptedThingBase seh_BriarRose;   // +0x4c
    CCutsceneArgMap       csargs;                       // +0x5c
    void PlayCutscene(CCharString name);
};

void CQ_HeroSoulsBriarScript::PlayCutscene(CCharString name)
{
    CScriptGameResourceObjectScriptedThingBase hero;
    Game->StartScriptingEntity(Game->GetHero(), hero, (EScriptAIPriority)4);
    CCutsceneCastMap cast;
    cast["HERO"] = hero;
    cast["ROSE"] = seh_BriarRose;
    CScriptGameResourceObjectMovieBase movie;
    Game->StartMovieSequence("", movie);
    CGameScriptInterface* game = Game;
    game->PauseAllNonScriptedEntities(true);
    Game->FixMovieSequenceCamera(true);
    RunCutsceneMacro(name, cast, 0, &csargs, false, true);
    Game->FixMovieSequenceCamera(false);
    csargs.clear();
    game->PauseAllNonScriptedEntities(false);
}
}