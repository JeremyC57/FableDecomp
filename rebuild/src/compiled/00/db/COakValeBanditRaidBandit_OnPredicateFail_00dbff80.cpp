// NScript::CQ_OakValeBanditRaidScript::COakValeBanditRaidBandit::OnPredicateFail() -- the bandit was killed: note it, and unless the raid is over look for the next bandit near the hero
// Leaf: ?OnPredicateFail@COakValeBanditRaidBandit@CQ_OakValeBanditRaidScript@NScript@@EAEXXZ
// Name: slot 5 of the entity class table (Ego_r.pdb and FableWin.pdb name sets); the class body is the shared engine/CQ_OakValeBanditRaidScript.h (C_SCRIPTNAMES_1).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00DBFF80, 259 bytes (+ int3 padding), plain `ret` (virtual).
// Callees: CScriptThing slot 18 MsgIsKilledBy(const CCharString&) (+0x48) and slot 6 GetPos() (+0x18, const C3DVector&)
//   on the entity's own thing (+8); CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0; CGameScriptInterface
//   (ghidra_out/cgsi_slots_aligned.tsv) GetHero 70 (+0x118) 0x00891CA0 and GetNearestWithScriptName 77 (+0x134) 0x0089A510
//   (CScriptThing by value); the CScriptThing temporary's destructor ~CScriptThing 0x004AA840; operator delete 0x00BFE9BC
//   (the inline counted-pointer assignment); __fastcall IsDistanceFromThingToPositionUnder(const CScriptThing&, const
//   C3DVector&, float) 0x00CBE4B7.
// Layout: entity-script base as the landed COakValeBanditRaidBandit::Init 0x00DBFEA0 (Game +4, Me +8, ParentClass +0x14);
//   the raid script (retail): RaidOver +0x48, BanditKilled +0x61, BanditInRange +0x62, Bandit (CScriptThing) +0x64.
// Shape: the CScriptThing assignment is the inline CCountedPointer operator= (source words read first); the name string
//   is the implicit conversion temporary built before the nested GetHero call.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/C3DVector.h"
#include "engine/CQ_OakValeBanditRaidScript.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/fable_script_distance.h"
bool FABLE_FASTCALL IsDistanceFromThingToPositionUnder(const CScriptThing&, const C3DVector&, float);   // 0x00CBE4B7
FABLE_FORCEINLINE CScriptThing& CScriptThing::operator=(const CScriptThing& other) { PImp = other.PImp; return *this; }

void NScript::CQ_OakValeBanditRaidScript::COakValeBanditRaidBandit::OnPredicateFail()
{
    if (Me.MsgIsKilledBy("")) {
        ParentClass.BanditsKilled = true;
        if (!ParentClass.BanditsAwareOfPlayer) {
            ParentClass.BanditInRange = Game->GetNearestWithScriptName(Game->GetHero(), "OakValeBanditRaidBandit");
            if (IsDistanceFromThingToPositionUnder(ParentClass.BanditInRange, Me.GetPos(), 8.0f))
                ParentClass.IsBanditInRange = true;
        }
    }
}
