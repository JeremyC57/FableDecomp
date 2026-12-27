// NScript::CQ_OpeningGraveyardSecretPassageScript::CStartGravekeeperCutsceneMarker::Main() -- graveyard secret passage marker script: hold a conscious-thing predicate, then wait each frame until the hero comes within 5.0f of the marker and flag GravekeeperCutsceneStart on the parent quest
// Leaf: ?Main@CStartGravekeeperCutsceneMarker@CQ_OpeningGraveyardSecretPassageScript@NScript@@EAEXXZ
// Plan phase 4 (2026-11-05), CScriptThing wave: the local CScriptThing stand-in replaced by the shared engine/CScriptThing.h under FABLE_RETAIL_NSCRIPT (RTTI CScriptThing : CBaseClass, vtable 0x01238C8C, PImp +0x04; ~CScriptThing 0x004AA840 and the copy 0x004ABE90 declared out of line, as retail calls them here). Also: engine/CCountedPointer.h included first (the header's PImp is a by-value CCountedPointer<CScriptThing>, Data +0x04 / Info +0x08; the row never expands its members).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DC7100, 184 bytes (+ int3 padding); entity-script vtable 0x012DA890 slot 1 (Main).
// Identity: the factory 0x00DC7020 ("StartGravekeeperCutsceneMarker" at 0x012DA298, `push 1Ch` = Ego_r.pdb sizeof CStartGravekeeperCutsceneMarker 28) stores this vtable;
//   CStartGravekeeperCutsceneMarker {ParentClass +0x14 = CQ_OpeningGraveyardSecretPassageScript*, PMasterData +0x18}.
// Callees: CScriptThing(const CScriptThing&) 0x004ABE90 / ~CScriptThing 0x004AA840, CEntityScriptBase::SetPredicate 0x00F35B10,
//   CEntityScriptBase::IsActiveThreadTerminating 0x00F35B30, IsDistanceBetweenThingsUnder 0x00CBE2FF (`__fastcall`, the
//   distance on the stack), and the game interface (+4) NewScriptFrame (slot 7) / GetHero (slot 70).
// Shape: the CIsThingConscious predicate (vtable 0x012C2FE8) is a scoped frame object (ctor = vtable + CScriptThing copy,
//   inline dtor = vtable store + ~CScriptThing). The wait is the scripted `while (!cond) { yield; if (terminating) return; }`
//   after one leading yield; the `push 5.0f` before the GetHero virtual call is IsDistanceBetweenThingsUnder's stack argument
//   (the virtual takes none). The flag store sits behind a final terminating test.
// Retail layout: GravekeeperCutsceneStart +0x4e in CQ_OpeningGraveyardSecretPassageScript (Ego_r.pdb 0x62, retail = PDB - 0x14, as in the landed
//   InitializeVariables 0x00DC3CF0).
// Naming wave 35: identity reg 00dc2c14 "StartGravekeeperCutsceneMarker" in 00dc27c0; Alloc 00dc7020; vtable 012da890 slot 1; PDB ?Main@CStartGravekeeperCutsceneMarker@CQ_OpeningGraveyardSecretPassageScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CStartGravekeeperCutsceneMarker::Main (wave3/labels_alloc.tsv); PDB ?Main@CStartGravekeeperCutsceneMarker@CQ_OpeningGraveyardSecretPassageScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CStartGravekeeperCutsceneMarker@@QAEXXZ`; this source now defines the PDB member (outer stand-in CQ_OpeningGraveyardSecretPassageScript moved into NScript); same bytes.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CQ_OpeningGraveyardSecretPassageScript.h"
#include "engine/CIsThingConscious.h"
inline NScript::CIsThingConscious::CIsThingConscious(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingConscious::~CIsThingConscious() { }
#include "engine/fable_script_distance.h"

void NScript::CQ_OpeningGraveyardSecretPassageScript::CStartGravekeeperCutsceneMarker::Main()
{
    {
        CIsThingConscious predicate(Me);
        SetPredicate(predicate);
    }
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    while (!IsDistanceBetweenThingsUnder(Game->GetHero(), Me, 5.0f)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    ParentClass.GravekeeperCutsceneStart = true;
}
