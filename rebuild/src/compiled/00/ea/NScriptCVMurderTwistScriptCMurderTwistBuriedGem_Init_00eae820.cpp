// NScript::CV_MurderTwistScript::CMurderTwistBuriedGem::Init() -- unless the murder-twist event is 7 the buried gem is removed; the gem joins the magic-rune rumble list
// Leaf: ?Init@CMurderTwistBuriedGem@CV_MurderTwistScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00EAE820, 103 bytes, thiscall, plain `ret` (private virtual, entity vtable slot 2).
// Identity (proven): slot 2 (Init) of the RTTI-less entity vtable 0x012EF7C8, which the landed
//   NScript::CV_MurderTwistScript::CMurderTwistBuriedGem::Alloc 0x00EAD730 stores (site 0x00EAD766); Ego_r.pdb has ?Init@CMurderTwistBuriedGem@CV_MurderTwistScript@NScript@@EAEXXZ.
//   Entity slot order (landed Init / OnPredicateFail rows, Ego_r.pdb CEntityScriptBase): 0 dtor, 1 Main, 2 Init,
//   3 GetParentScript, 4 OnPersist, 5 OnPredicateFail, 6 OnInterrupted.
// Layout: Ego_r.pdb CMurderTwistBuriedGem (entity offsets equal retail): ParentClass +0x14, PMasterData +0x18, members from +0x1c;
//   the parent level script's members sit at Ego_r offset - 0x14 (retail CScriptBase is 0x40).
// Callees: interface slot 108 RemoveThing; std::vector<CScriptThing>::_M_insert_overflow 0x008AD5F0 (push_back inline:
//   the in-place implicit copy stores only CScriptThing's vtable 0x01238C8C, then add-refs PImp).
// Model: STLport's vector, the script bases and the script's classes are the shared headers' now; no class of its own.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_COPY
#include "engine/CV_MurderTwistScript.h"
#include "engine/CGameScriptInterfaceBase.h"
template <> void std::vector<CScriptThing>::_M_insert_overflow(CScriptThing* position, const CScriptThing& x, const __false_type&, size_type fillLength, bool atEnd);   // 0x008AD5F0
inline CScriptThing::~CScriptThing() { }   // 0x004AA840
// Fidelity: scaffolding, not retail. In Fable.exe's object other functions destroyed a thing before this one; here this helper does.
namespace {
void DestroyThing(CScriptThing* thing) { thing->CScriptThing::~CScriptThing(); }
}
void NScript::CV_MurderTwistScript::CMurderTwistBuriedGem::Init()
{
    if (ParentClass.MurderTwistEvent != MTE_FIND_HIDDEN_GEM)
        Game->RemoveThing(Me, false, false);
    ParentClass.MagicRuneRumbleList.push_back(Me);
}
