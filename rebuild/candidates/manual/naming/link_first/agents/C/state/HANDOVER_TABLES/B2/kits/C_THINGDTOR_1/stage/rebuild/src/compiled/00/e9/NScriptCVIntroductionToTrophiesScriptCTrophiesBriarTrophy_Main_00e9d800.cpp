// NScript::CV_IntroductionToTrophiesScript::CTrophiesBriarTrophy::Main() -- the Briar trophy entity script: keep the game updating while BriarRose is alive; once she is gone (and the script is not done) remove the trophy thing (Me)
// Leaf: ?Main@CTrophiesBriarTrophy@CV_IntroductionToTrophiesScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E9D800, length 211 bytes (224 with padding).
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0, ~CCharString @ 0x0099EAE0, CBaseClass::~CBaseClass @ 0x0099A2E0,
// CScriptThing::~CScriptThing @ 0x004AA840 (the out-of-line copy), operator delete @ 0x00BFE9BC, IsDone @ 0x00F35B30 (on
// `this`), the game interface's slots 72 (+0x120, GetThingWithScriptName), 7 (+0x1c, Update) and 108 (+0x1b0,
// RemoveThing(thing, false, true)); the thing implementation's slot 75 (+0x12c, IsAlive) behind the inlined
// CScriptThing::IsAlive.
// Layout: the CEntityScriptBase family (as the landed CHTE_Executioner::Main 0x00D6A0D0): Game +4, CScriptThing Me +8.
// Shape: the BeardyBaldy (0x00E503D0) wait: the name is an implicit conversion; the handle has THREE destructor sites (the
// return inside the loop, a second `if (IsActiveThreadTerminating()) return;` after it, and the end): VC7.1 expands the inline destructor at
// the first site only and calls the out-of-line ~CScriptThing (0x004AA840) at the other two, which tail-merge.
// Naming wave 35: identity reg 00e9c5c3 "TrophiesBriarTrophy" in 00e9c4b0; Alloc 00e9d700; vtable 012ed644 slot 1; PDB ?Main@CTrophiesBriarTrophy@CV_IntroductionToTrophiesScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CTrophiesBriarTrophy::Main (wave3/labels_alloc.tsv); PDB ?Main@CTrophiesBriarTrophy@CV_IntroductionToTrophiesScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CTrophiesBriarTrophy@@QAEXXZ`; the PDB member since then.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_DTOR
#define FABLE_RETAIL_CSCRIPTTHING_INLINE_ISALIVE
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CV_IntroductionToTrophiesScript.h"
// The nested entity class, which the script's header only declares (Ego_r.pdb, 0x1c bytes)
class NScript::CV_IntroductionToTrophiesScript::CTrophiesBriarTrophy : public CEntityScriptBase {
protected:
    CV_IntroductionToTrophiesScript* ParentClass;       // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                // +0x18
private:
    virtual void Main();                                // slot 1
};

void NScript::CV_IntroductionToTrophiesScript::CTrophiesBriarTrophy::Main()
{
    CScriptThing briar = Game->GetThingWithScriptName("BriarRose");
    while (briar.IsAlive()) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    Game->RemoveThing(Me, false, true);
}
