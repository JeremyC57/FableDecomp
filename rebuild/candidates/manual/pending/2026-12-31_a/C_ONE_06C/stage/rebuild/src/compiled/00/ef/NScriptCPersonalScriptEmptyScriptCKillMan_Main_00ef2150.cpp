// NScript::CPersonalScript_EmptyScript::CKillMan::Main() -- register an alive-filter over the summoner's handle (+8) with the world map, tell the thing at +4 (virtual slot 7), and unless the summoner is already done attach the effect on the thing (virtual slot 517 with the handle, 0 and 1)
// Leaf: ?Main@CKillMan@CPersonalScript_EmptyScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00EF2150, length 96 bytes.
// Callees: CScriptThing::CScriptThing @ 0x004ABE90 (on the filter's member at +4; the filter's vtable 0x012C32F0 stored first), the registration @ 0x00F35B10 (on `this`,
// the filter by address; the manifest label "CWorldMap::AllocateMapThingUID" is propagated), CIsThingAlive::~CIsThingAlive @ 0x00E241B0, virtual slot 7 (+0x1c) of the thing, IsDone @ 0x00F35B30
// (on `this`; a bool in al; the label "CCreatureAction_TrollWhackGroundBase::Initialise" is propagated), the thing's virtual slot 517 (+0x814). Shape: a 0x10-byte frame for the
// filter (vptr + the 12-byte CScriptThing, built at the frame's top), the handle address kept in edi.
// Naming wave 35: identity reg 00ef0911 "KillMan" in 00ef0090; Alloc 00ef2070; vtable 012f61a4 slot 1; PDB ?Main@CKillMan@CPersonalScript_EmptyScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was CFadeinSummoner::Init_00ef2150 (wave3/labels_alloc.tsv); PDB ?Main@CKillMan@CPersonalScript_EmptyScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Init_00ef2150@CFadeinSummoner@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own, base CEntityScriptBase made polymorphic); class CFadeinSummoner renamed CKillMan); same bytes.
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/C3DVector.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/CIsThingAlive.h"
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/EScriptAIPriority.h"
#include "engine/ETextGroupSelectionMethod.h"
#define FABLE_RETAIL_CPERSONALSCRIPT_EMPTYSCRIPT_ENTITIES
#include "engine/CEmptyData.h"
#if defined(_MSC_VER) && _MSC_VER < 1400
#define for if(0){}else for
#endif
#include "engine/CPersonalScript_EmptyScript.h"
#if defined(_MSC_VER) && _MSC_VER < 1400
#undef for
#endif
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
void NScript::CPersonalScript_EmptyScript::CKillMan::Main()
{
    { NScript::CIsThingAlive alive(Me); SetPredicate(alive); }
    Game.NewScriptFrame();
    if (!IsActiveThreadTerminating())
        Game.EntitySetAsKillable(Me, false, true);
}
