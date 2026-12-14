// CGameScriptInterface::AddTattooToHero(const CCharString& tattooDefName) const -- create the named tattoo object just ahead of the live hero (position + 2 x physics vector), hand it to the hero morph (TC 3) and re-upload the hero's texture morphs, then kill the temporary object
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008981C0, length 382 bytes (`ret 4`).
// Callees: CEngine::PeekDefinitionManager @ 0x00415FBC (a jmp thunk; manifest "GFGetPreMainMemoryUsed") on the engine
//   singleton 0x013B86A0, CDefinitionManager::GetDefGlobalIndexFromName @ 0x009AD410, CPlayerManager::GetMainPlayer
//   @ 0x00449970, CPlayer::GetPControlledCreature @ 0x00487DC0, the hero physics' slot 70 (+0x118, a C3DVector by value),
//   CThing::GetPos @ 0x004C73D0, CCharString ctor/dtor @ 0x0099EBF0 / 0x0099EAE0, CThingObject::Create @ 0x00703210
//   (static __fastcall), the component-map LowerBound @ 0x0040F020, CTCHeroMorph::AddTattoo(CThing*) @ 0x0071D7C0,
//   CTCAppearanceMorphBase::UploadTextureMorphsToEngine(CIEngine*, set<long>*, bool, float) @ 0x006CA7F0, CThing::Kill
//   @ 0x004C9B80.
// Layout: CThing player byte +0x90, dead flags +0x91 bit 0, UsingComponents +0x20 (TC 3 = word 0 bit 3), component map
//   +0x44, physics +0x60; the engine singleton's +0x28 object holds the CIEngine at +0x2C.
// Shape: the scratch script name is a named local in its own block around Create (destroyed right after it).
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Naming (NF439 gen, 2026-11-25): callee 0x0071D7C0 binds its PDB spelling ?AddTattoo@CTCHeroMorph@@QAEXABVCThing@@@Z (T1 target; was ?AddTattoo@CTCHeroMorph@@QAEXPAUCThing_Retail@@@Z).
//   CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
//   0x00449970
//   CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
//   Naming (NF442 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3):
//   0x00415FBC ?PeekDefinitionManager@CMainGameComponent@@QBEABVCGameDefinitionManager@@XZ (was ?PeekDefinitionManager@CEngine_Retail@@QBEABUCDefinitionManager_Retail@@XZ)
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/008981c0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?AddTattooToHero@CGameScriptInterface@@UBEXABVCCharString@@@Z
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHINGOBJECT_CREATE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_DISPLAYENGINE
#define FABLE_RETAIL_CDISPLAYENGINE_GET3DENGINE
#define FABLE_RETAIL_CTCHEROMORPH
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_HERO_MORPH_SERIALISE_PASS29
#define FABLE_RETAIL_SCRIPT_HERO_TATTOO_PASS33
#include "engine/CGameScriptInterface.h"
#include "fable_string.h"
#include "stlport/fable_map.h"
#include "engine/CPlayerManager.h"
#include "engine/CPlayer.h"
#include "engine/CThing.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CThingObject.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CDisplayEngine.h"
#include "engine/CTCHeroMorph.h"

void CGameScriptInterface::AddTattooToHero(const CCharString& name) const
{
    long index = CMainGameComponent::Get()->PeekDefinitionManager().GetDefGlobalIndexFromName(name);
    if (index <= 0)
        return;
    CThing* hero = PlayerManager->GetMainPlayer().GetPControlledCreature();
    if (!hero || hero->IsDead())
        return;
    C3DVector offset = hero->GetPhysicsTC()->GetFacingVector() * 2.0f;
    C3DVector position = hero->GetPos() + offset;
    CThingObject* tattoo;
    {
        CCharString scriptName("");
        tattoo = CThingObject::Create(index, position, hero->GetPlayerNumber(), 0, 0, scriptName);
    }
    if (!tattoo || tattoo->IsDead())
        return;
    CTCHeroMorph* morph;
    if (hero->GetTC(TCI_APPEARANCE_MORPH, &morph)) {
        morph->AddTattoo(*tattoo);
        if (!hero->IsDead() && hero->GetTC(TCI_APPEARANCE_MORPH, &morph))
            morph->UploadTextureMorphsToEngine(CMainGameComponent::Get()->GetDisplayEngine().Get3DEngine(), 0, false, 0.0f);
    }
    tattoo->Kill(false);
}
