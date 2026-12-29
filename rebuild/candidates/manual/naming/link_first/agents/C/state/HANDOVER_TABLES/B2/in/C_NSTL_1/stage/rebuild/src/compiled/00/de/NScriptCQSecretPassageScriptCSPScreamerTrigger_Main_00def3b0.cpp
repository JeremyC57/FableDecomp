// NScript::CQ_SecretPassageScript::CSP_ScreamerTrigger::Main() -- the secret-passage screamer trigger: wait until the hero is within 10 units of Me, then spawn as many undead sword soldiers as Me's data string says (each near a random "SP_ScreamerSpawnPoint", named "EnemySeekingHero" and set on the hero), and wait until every "EnemySeekingHero" is dead
// Leaf: ?Main@CSP_ScreamerTrigger@CQ_SecretPassageScript@NScript@@EAEXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the non-template local CCountedPointer holds a CScriptThingImp* (its first member): it is CCountedPointer<CScriptThingImp>.
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00DEF3B0, length 616 bytes, plain `ret`.
// Callees: IsDistanceBetweenThingsUnder 0x00CBE2FF and AreAllThingsInVectorDead 0x00CBED00 (both __fastcall),
// GFCharStringToInt 0x0099E7F0 (__fastcall), IsActiveThreadTerminating 0x00F35B30, CCharString 0x0099EBF0 / 0x0099EAE0,
// CBaseClass() 0x0099A2D0, ~CScriptThing 0x004AA840, operator delete 0x00BFE9BC, vector<CScriptThing> dtor 0x008AC970
// (manifest label ~vector<CConversation> is propagated across byte-identical bodies); CScriptThing slot 3
// GetDataString (virtual on Me) and the inline slot 6 GetPos; CGameScriptInterface slots 7 NewScriptFrame, 70 GetHero,
// 74 GetRandomThingWithScriptName, 75 GetAllThingsWithScriptName, 92 CreateCreatureNearby, 451 GiveThingBestEnemyTarget.
// Literals "SP_ScreamerSpawnPoint" 0x012DDF24, "EnemySeekingHero" 0x012DDD98, "CREATURE_OK_UNDEAD_SOLDIER_SWORD"
// 0x0127D594; the zero vector 0x0143E8E0.
// Layout: Ego_r.pdb CSP_ScreamerTrigger: CEntityScriptBase {vptr, Game +4, Me +8}, ParentClass +0x14, PMasterData +0x18.
// Shape: the landed CHTG_AmbushPointBackup::Main 0x00D73C70 (CScriptThing with the inline CCountedPointer copy-assign and
// inline GetPos); the loop counter starts at 0 and doubles as the zero source of the two default constructions.
// Naming wave 35: identity reg 00decd7c "SP_ScreamerTrigger" in 00decad0; Alloc 00ded1a0; vtable 012ddd44 slot 1; PDB ?Main@CSP_ScreamerTrigger@CQ_SecretPassageScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was under-qualified CSP_ScreamerTrigger::Main (wave3/labels_alloc.tsv); PDB ?Main@CSP_ScreamerTrigger@CQ_SecretPassageScript@NScript@@EAEXXZ in Ego_r.pdb / FableWin.pdb.
//   Was `?Main@CSP_ScreamerTrigger@@QAEXXZ`; this source now defines the PDB member (vptr placeholder dropped (own, base CEntityScriptBase made polymorphic)); same bytes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE           // ~vector<CScriptThing> 0x008AC970 is called
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_ASSIGNMENT
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DVector.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CEntityScriptBase.h"
#include "engine/fable_script_distance.h"
#include "engine/NScript_CQ_SecretPassageScript.h"

long FABLE_FASTCALL GFCharStringToInt(const CCharString& text);                             // 0x0099E7F0
bool FABLE_FASTCALL AreAllThingsInVectorDead(const std::vector<CScriptThing>& things);      // 0x00CBED00

// Retail expands both here.
inline CScriptThing::CScriptThing() { }
inline const C3DVector& CScriptThing::GetPos() const { const CScriptThing* imp = PImp.Data; if (imp == 0) return NullCoord; return imp->GetPos(); }

class NScript::CQ_SecretPassageScript::CSP_ScreamerTrigger : public CEntityScriptBase {
public:
    virtual CScriptBase* GetParentScript() const;
protected:
    CQ_SecretPassageScript& ParentClass;                // +0x14
    CQ_SunnyvaleMasterData* PMasterData;                // +0x18
private:
    virtual void Main();                                // PDB ?Main@CSP_ScreamerTrigger@CQ_SecretPassageScript@NScript@@EAEXXZ
};

void NScript::CQ_SecretPassageScript::CSP_ScreamerTrigger::Main()
{
    while (!IsDistanceBetweenThingsUnder(Game->GetHero(), Me, 10.0f)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    if (IsActiveThreadTerminating())
        return;
    long count = GFCharStringToInt(Me.GetDataString());
    CScriptThing spawnPoint;
    std::vector<CScriptThing> enemies;
    for (long i = 0; i < count; ++i) {
        if (IsActiveThreadTerminating())
            return;
        spawnPoint = Game->GetRandomThingWithScriptName("SP_ScreamerSpawnPoint");
        CScriptThing enemy = Game->CreateCreatureNearby("CREATURE_OK_UNDEAD_SOLDIER_SWORD", spawnPoint.GetPos(), 5.0f, "EnemySeekingHero", true);
        Game->GiveThingBestEnemyTarget(enemy, Game->GetHero());
    }
    if (IsActiveThreadTerminating())
        return;
    Game->GetAllThingsWithScriptName("EnemySeekingHero", enemies);
    while (!AreAllThingsInVectorDead(enemies)) {
        Game->NewScriptFrame();
        if (IsActiveThreadTerminating())
            return;
    }
    IsActiveThreadTerminating();
}
