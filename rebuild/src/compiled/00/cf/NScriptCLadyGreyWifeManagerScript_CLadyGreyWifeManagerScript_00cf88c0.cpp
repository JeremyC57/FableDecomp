// NScript::CLadyGreyWifeManagerScript::CLadyGreyWifeManagerScript(CScriptDataBase* data, CGameScriptInterfaceBase& game) -- quest-script ctor: script base, interface/data pair, vtable 0x012C6C10, five CScriptThing handles and the two region names
// Leaf: ??0CLadyGreyWifeManagerScript@NScript@@QAE@PAVCScriptDataBase@@AAVCGameScriptInterfaceBase@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Naming wave 18: landed with the (void*, CGameScriptInterface*) parameter pair (unnested); respelled on the PDB constructor
//   (CScriptDataBase*, CGameScriptInterfaceBase&) -- name-only (one pushed pointer each, Game = Ego_r CLevelScriptBase<T>::Game).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CF88C0, length 172 bytes (`ret 8`).
// Callees: CScriptBase::CScriptBase @ 0x00CB8110, CBaseClass::CBaseClass @ 0x0099A2D0 (each CScriptThing), CCharString::CCharString() @ 0x0099E4B0.
// Layout: Ego_r.pdb CLadyGreyWifeManagerScript (0xA8) with retail = PDB - 0x14 (the 0x40-byte retail script base): LadyGrey +0x48,
// BowerstoneNorthVillage +0x54, MayorsBedroomVillage +0x60, MayorsBedroom +0x6C, AppearPoint +0x78, CurrentTime +0x84 (no ctor),
// NewRegionEntered +0x88 (no ctor), InteriorRegion +0x8C, ExteriorRegion +0x90. Model shared with the landed quest-script ctors
// (CQ_HangingTreeEvilScript 0x00D68F00): the two argument stores before the vtable store are the inlined `__declspec(novtable)`
// argument-carrying intermediate base; each CScriptThing is CBaseClass + vtable 0x01238C8C + an embedded zeroed CCountedPointer.
class CGameScriptInterface;
class CGameScriptInterfaceBase;
// CScriptBase: the retail NScript model from the shared headers (FABLE_RETAIL_NSCRIPT: CScriptBase :
//   CBaseClassNonCopyable : CBaseClass, vtable 0x012C1648, 5 slots, 0x40).
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptBase.h"
class CScriptDataBase;
struct __declspec(novtable) CQuestScriptObject : CScriptBase {   // the argument-carrying intermediate base
    CGameScriptInterfaceBase* Game;                         // +0x40 (second argument)
    CScriptDataBase*                 Data;                         // +0x44 (first argument, the script data)
    CQuestScriptObject(CScriptDataBase* data, CGameScriptInterfaceBase& game) : CScriptBase(), Game(&game), Data(data) { }
};
class CCharString { public: void* PStringData; CCharString(); };   // default ctor 0x0099E4B0
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
#include "engine/CCountedPointer.h"
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#include "engine/CScriptThing.h"
// Retail expands these at this row's sites (the local model had them in class): defined inline after the header.
inline CScriptThing::CScriptThing() : CBaseClass(), PImp() { }
namespace NScript {
class CLadyGreyWifeManagerScript : public CQuestScriptObject { public:
    CScriptThing LadyGrey;                              // +0x48
    CScriptThing BowerstoneNorthVillage;                // +0x54
    CScriptThing MayorsBedroomVillage;                  // +0x60
    CScriptThing MayorsBedroom;                         // +0x6c
    CScriptThing AppearPoint;                           // +0x78
    long CurrentTime;                                   // +0x84
    bool NewRegionEntered;                              // +0x88
    CCharString InteriorRegion;                         // +0x8c
    CCharString ExteriorRegion;                         // +0x90
    virtual ~CLadyGreyWifeManagerScript();
    CLadyGreyWifeManagerScript(CScriptDataBase* data, CGameScriptInterfaceBase& game);
public:
    virtual void RegisterMain();
    virtual void Main();
    virtual void Init();
};
}
using NScript::CLadyGreyWifeManagerScript;
NScript::CLadyGreyWifeManagerScript::CLadyGreyWifeManagerScript(CScriptDataBase* data, CGameScriptInterfaceBase& game)
    : CQuestScriptObject(data, game)
{
}