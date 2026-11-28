// NScript::CQ_TraderEscortScript::CBanditCronies::Main() -- bandit crony: register itself with the parent script, wait a frame, then wait until the hero is within 13m, shout a random crony sound, target the hero and idle until the script is done
// Leaf: ?Main@CBanditCronies@CQ_TraderEscortScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E03810, length 339 bytes (plain `ret`; vtable slot 1 = Main of the entity
//          script contract).
// Callees: CScriptThing copy ctor @ 0x004ABE90 and ~CScriptThing @ 0x004AA840 (the CIsThingAlive filter's member; the
//          filter vtable 0x012C32F0 is stored inline), CEntityScriptBase::SetPredicate @ 0x00F35B10 (manifest
//          "CWorldMap::AllocateMapThingUID" is propagated; landed CHTEPrisoner_Main / CSUMMONEDCREATURE_Main model),
//          CEntityScriptBase::IsDone @ 0x00F35B30, the game interface's slots 7 NewScriptFrame, 70 GetHero,
//          451 GiveThingBestEnemyTarget, 690 PlaySoundOnThing (cgsi_slots_aligned.tsv), IsDistanceBetweenThingsUnder
//          @ 0x00CBE2FF (__fastcall), rand @ 0x00BFEB16, CDefString::GetString() 0x00415D70, CCharString copy
//          ctor @ 0x0099EC30, ~CCharString @ 0x0099EAE0; data: pGlobalScriptDef @ 0x0143E90C (sound-name vector +0x3ac/+0x3b0).
// Shape: the alive filter is a scoped 16-byte frame object (landed CHTEPrisoner::Main model); `NewScriptFrame; if (((const CEntityScriptBase*)this)->IsActiveThreadTerminating())
//          return;` precedes the rotated `while (!near) { frame; if done return; }`; the sound is a CCharString LOCAL (operator
//          CCharString temp + copy ctor), destroyed after the final `do frame while (!done)` loop; ebx = &Me for the whole body.
// Layout: CEntityScriptBase {vptr, Game +4, CScriptThing Me +8}; CScriptThing per the landed script model (12 bytes).
// Naming wave 35: identity reg 00e011fd "BanditCronies" in 00e00db0; Alloc 00e03730; vtable 012df618 slot 1; PDB ?Main@CBanditCronies@CQ_TraderEscortScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CBanditCronies::Main (wave3/labels_alloc.tsv); PDB ?Main@CBanditCronies@CQ_TraderEscortScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CBanditCronies@@UAEXXZ`; this source now defines the PDB member (class model unchanged); same bytes.
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"                              // CCharString (agentNF60: was a local stand-in)
extern "C" int __cdecl rand();                           // 0x00BFEB16 (MSVCR71)

class CCPPointerInfo;                                   // CCountedPointer's shared block
#include "engine/CCountedPointer.h"
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
// CScriptThing: the retail model from engine/CScriptThing.h (: CBaseClass, vtable 0x01238C8C, 79 slots, 0xc).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CScriptThing.h"
// Retail expands these at this row's sites (the local model had them in class): defined inline after the header.
inline bool CScriptThing::IsAlive() const { return PImp.Data && PImp.Data->IsAlive(); }
bool __fastcall IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE2FF

// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"

// agentNF60: BC_ShoutSoundsBegin / End (+0x3ac / +0x3b0) -> AssassinScreamSoundIds (std::vector<CDefString>, +0x3ac) through size() / operator[].
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_OUTOFLINE_GETSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/fable_script_def_global.h"          // pGlobalScriptDef 0x0143E90C (CDefPointer<const CScriptDef>; agentNF60: was a local CScriptDef model and `CScriptDef* pGlobalScriptDef`)

// NScript predicates: the retail models from the shared headers (CPredicateBase: operator() / Clone / ~ slots 0-2; CIsThingAlive: CScriptThing Thing +0x04, 0x10).
#include "engine/CIsThingAlive.h"
// Retail expands these at this row's sites (the local model had them in class): defined inline after the header.
inline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) { }
inline NScript::CIsThingAlive::~CIsThingAlive() { }
namespace NScript {
}
using NScript::CIsThingAlive;

// Naming (NF481 gen): 0x00F35B10 ?SetPredicate@CEntityScriptBase@@QAEXABVCPredicateBase@NScript@@@Z (was ?RegisterFilter@CBanditCronies@CQ_TraderEscortScript@NScript@@QAEXAAVCIsThingAlive@3@@Z, MEMBER)
namespace NScript { class CPredicateBase; }  // NF481: forward declaration
class CEntityScriptBase { public:   // the PDB class the accessor belongs to
    bool IsActiveThreadTerminating() const;   // 0x00F35B30 (Ego_r.pdb CEntityScriptBase, const)
public: void SetPredicate(NScript::CPredicateBase const &);  /* NF481: PDB member added to the row's model */ };
namespace NScript {
class CQ_TraderEscortScript {    // the PDB owner script; only its nested entity class is modelled here
public:
    class CBanditCronies;
};
}
using NScript::CQ_TraderEscortScript;
namespace NScript {
class CQ_TraderEscortScript::CBanditCronies {
public:
    virtual ~CBanditCronies();
    CGameScriptInterface* Game;                          // +0x04
    CScriptThing Me;                                     // +0x08
    void RegisterFilter(CIsThingAlive& filter);          // 0x00F35B10 (CEntityScriptBase::SetPredicate)
private:
    virtual void Main();                          // PDB ?Main@CBanditCronies@CQ_TraderEscortScript@NScript@@EAEXXZ
};
}

void NScript::CQ_TraderEscortScript::CBanditCronies::Main()
{
    {
        CIsThingAlive filter(Me);
        reinterpret_cast<CEntityScriptBase*>(this)->SetPredicate(reinterpret_cast<NScript::CPredicateBase const &>(filter));
    }
    Game->NewScriptFrame();
    if (((const CEntityScriptBase*)this)->IsActiveThreadTerminating())
        return;
    while (!IsDistanceBetweenThingsUnder(Me, Game->GetHero(), 13.0f)) {
        Game->NewScriptFrame();
        if (((const CEntityScriptBase*)this)->IsActiveThreadTerminating())
            return;
    }
    if (((const CEntityScriptBase*)this)->IsActiveThreadTerminating())
        return;
    unsigned long count = pGlobalScriptDef->AssassinScreamSoundIds.size();
    unsigned long index = rand() % count;
    CCharString sound = pGlobalScriptDef->AssassinScreamSoundIds[index];
    Game->PlaySoundOnThing(Me, sound);
    Game->GiveThingBestEnemyTarget(Me, Game->GetHero());
    do {
        Game->NewScriptFrame();
    } while (!((const CEntityScriptBase*)this)->IsActiveThreadTerminating());
}