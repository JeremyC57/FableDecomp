// CGameScriptInterface::CGameScriptInterface(CMainGameComponent&, const CGameDefinitionManager&, CWorld&,
// CPlayerManager&, CDisplayEngine&) -- the script API object: store the engine services, reset the script state, build
// the empty hero script thing and timer map, and publish itself
// Leaf: ??0CGameScriptInterface@@QAE@AAVCMainGameComponent@@ABVCGameDefinitionManager@@AAVCWorld@@AAVCPlayerManager@@AAVCDisplayEngine@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006E7740, length 176 bytes, `ret 14h`.
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable @ 0x0099A2F0, CBaseClass::CBaseClass @ 0x0099A2D0 (the hero
// CScriptThing's base; CScriptThing vtable 0x01238C8C), malloc @ 0x00BFEA0E (the timer map's 0x18-byte header node),
// the `__fastcall` global setter @ 0x00CBE0C0 (stores the interface in 0x0143E8F8, read by the quest scripts).
// Vtable 0x01260F0C. The interface is also stored in the global 0x0143E8F0.
// Layout (engine/CGameScriptInterface.h agrees up to +0x3C; the PDB map is 16 bytes, retail STLport 12, so
// CameraResetToViewBehindHeroCount is +0x48 and CreateCreatureDelayFrames +0x4C, size 0x50): World +4, Component +8,
// DisplayEngine +0xC, DefinitionManager +0x10, PlayerManager +0x14, ThingSearchTools +0x18 (the world's +0x20),
// CurrentPlayer +0x1C (-1), CurrentLevelID/CurrentScriptLevelID/CurrentScriptID +0x20..+0x28, InMovieSequence +0x2C,
// AllowScreenFadingIfAlreadyFaded +0x2D, HeroSThing +0x30, ScriptTimers +0x3C.
// The engine header is all opaque bytes for the members that need constructors, so `this` is modelled locally with
// its member names.
// Shape: init list in declaration order (VC7.1 interleaves the argument stores around the vtable store); the
// ThingSearchTools initialiser reads the world argument, not the member; the CScriptThing default ctor is inline here;
// the STLport map is the landed CRetailMap model (`_M_header` zeroed, malloc, empty-initialise).
// NF181 (2026-11-20, q11902): the local CBaseClassNonCopyable default ctor is protected (Ego_r.pdb / FableWin.pdb
//   ??0CBaseClassNonCopyable@@IAE@XZ, engine/CBaseClassNonCopyable.h); access only, was public (QAE).

extern "C" void* __cdecl malloc(unsigned int size);   // 0x00BFEA0E

class CMainGameComponent;
class CGameDefinitionManager;
class CPlayerManager;
class CDisplayEngine;
class CThingSearchTools;
class CWorld { public:
    unsigned char _pad00[0x20];
    CThingSearchTools* ThingSearchTools;  // +0x20
};
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31

#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
struct CBaseClassNonCopyable : CBaseClass {
    protected: CBaseClassNonCopyable(); public:              // 0x0099A2F0
    virtual ~CBaseClassNonCopyable();     // 0x0099A300
};

#include "engine/CCountedPointer.h"
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
// Retail expands these at this row's sites (the local model had them in class): defined inline after the header.
inline CScriptThing::CScriptThing() {}
inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }
inline CScriptThing& CScriptThing::operator=(const CScriptThing& other) { PImp = other.PImp; return *this; }

struct _Rb_tree_node_base {
    char                _M_color;
    _Rb_tree_node_base* _M_parent;
    _Rb_tree_node_base* _M_left;
    _Rb_tree_node_base* _M_right;
};
template <unsigned int NodeSize> struct _Rb_tree_base {
    _Rb_tree_node_base* _M_header;
    _Rb_tree_base() : _M_header(0) { _M_header = (_Rb_tree_node_base*)malloc(NodeSize); }
};
template <unsigned int NodeSize> struct CRetailMap : _Rb_tree_base<NodeSize> {   // STLport map<long, long>
    unsigned long _M_node_count;
    unsigned char _M_key_compare;
    CRetailMap() : _M_node_count(0) { _M_empty_initialize(); }
    void _M_empty_initialize()
    {
        this->_M_header->_M_color = 0;
        this->_M_header->_M_parent = 0;
        this->_M_header->_M_left = this->_M_header;
        this->_M_header->_M_right = this->_M_header;
    }
};

class CGameScriptInterface;
extern CGameScriptInterface* g_pGameScriptInterfaceInstance;      // 0x0143E8F0

class CGameScriptInterface : public CBaseClassNonCopyable {
public:
    CGameScriptInterface(CMainGameComponent& component, const CGameDefinitionManager& definitions, CWorld& world,
                         CPlayerManager& players, CDisplayEngine& display);
    virtual ~CGameScriptInterface();

    CWorld*                       World;                            // +0x04
    CMainGameComponent*           Component;                        // +0x08
    CDisplayEngine*               DisplayEngine;                    // +0x0c
    const CGameDefinitionManager* DefinitionManager;                // +0x10
    CPlayerManager*               PlayerManager;                    // +0x14
    CThingSearchTools*            ThingSearchTools;                 // +0x18
    long                          CurrentPlayer;                    // +0x1c
    long                          CurrentLevelID;                   // +0x20
    long                          CurrentScriptLevelID;             // +0x24
    long                          CurrentScriptID;                  // +0x28
    bool                          InMovieSequence;                  // +0x2c
    bool                          AllowScreenFadingIfAlreadyFaded;  // +0x2d
    CScriptThing                  HeroSThing;                       // +0x30
    CRetailMap<0x18>              ScriptTimers;                     // +0x3c
    long                          CameraResetToViewBehindHeroCount; // +0x48
    long                          CreateCreatureDelayFrames;        // +0x4c
};

// Naming (NF438 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x00CBE0C0 ?SetDSTGame@@YIXAAVCGameScriptInterfaceBase@@@Z (was ?SetGameScriptInterface@@YIXPAVCGameScriptInterface@@@Z)
class CGameScriptInterfaceBase;
void __fastcall SetDSTGame(CGameScriptInterfaceBase&);
CGameScriptInterface::CGameScriptInterface(CMainGameComponent& component, const CGameDefinitionManager& definitions,
                                           CWorld& world, CPlayerManager& players, CDisplayEngine& display)
    : World(&world),
      Component(&component),
      DisplayEngine(&display),
      DefinitionManager(&definitions),
      PlayerManager(&players),
      ThingSearchTools(world.ThingSearchTools),
      CurrentPlayer(-1),
      CurrentLevelID(0),
      CurrentScriptLevelID(0),
      CurrentScriptID(0),
      InMovieSequence(false),
      AllowScreenFadingIfAlreadyFaded(false),
      CameraResetToViewBehindHeroCount(-1),
      CreateCreatureDelayFrames(0)
{
    g_pGameScriptInterfaceInstance = this;
    SetDSTGame(*reinterpret_cast<CGameScriptInterfaceBase*>(this));
}