// NScript::CQ_AwakeningTheOracleScript::CNecropolisGhost::Main() -- a Necropolis grave ghost in Awakening the Oracle: live while alive; take the next grave number and the next free digging point, teleport to its GhostPos marker (marked SpotTaken); then, each round, while the digging spot is enabled flash Ghost_Appear_01 every 8 s and, every 16 s when the hero is within 15 m and the grave number is below 13, add a ghost HLStyleConversationIndex line TEXT_QST_B03_GHOST_(MALE_)NEAR_GRAVE<n>; once it is dug, flash again and move to the first digging point whose GhostPos is not taken (new grave number, face the point) or remove itself
// Revisit: inline-depth -- reached through the overlay opt-in FABLE_RETAIL_NECROPOLIS_GHOST_ALIVE_PREDICATE (#pragma inline_depth(0) around the CIsThingAlive dtor); redo pragma-free once the retail mechanism is found (owner 2026-11-02)
// Grade: DIFFER(2306v2317) -- 7 hunks: ebx goes to the DiggingFlash piece from its SetTimer (0xCFC06B) to the loop test instead of the ConvDelay piece (GetTimer 0xCFC086 + return-path Deregister 0xCFC613); the missing 0x11-byte exit copy is the size gap
// Grade: DIFFER(2278v2317) -- 303 masked difflines, one cause: the chunk 822 nested predicate-dtor case. Retail expands ~CIsThingAlive (filter vtable hoisted in ebx, stored by the ctor and the dtor) and calls the nested ~CScriptThing 0x004AA840; VC7.1 with the row-local inline ~CScriptThing (needed: retail expands ~CScriptThing at the DiggingPoint / GhostStandsHere / GetNearestWithScriptName temporaries) declines the whole outer dtor (calls 0x00E241B0-style COMDAT), so ebx is free and every later register / frame choice shifts (tail pads short). Diagnostic meter only: /d2inlT60 brings it to 54 difflines (2306v2317).
// Next idea: none in plain C++ known; chunk 836 tried __forceinline ~CIsThingAlive (a2: both levels expand, md247; a row-local forceinline is not allowed anyway), definition order of the inline ~CScriptThing / ~CIsThingAlive after Main (a3/a4: identical), dropping the inline ~CScriptThing (a5: predicate right, the other ~CScriptThing sites become calls, 223 bytes short)
// Leaf: ?Main@CNecropolisGhost@CQ_AwakeningTheOracleScript@NScript@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CFBDF0, 2317 bytes, thiscall, plain `ret` (seven epilogue copies), frame 0x94.
// Identity (proven): Ego_r.pdb ?Main@CNecropolisGhost@CQ_AwakeningTheOracleScript@NScript@@EAEXXZ; slot 1 of the CNecropolisGhost
//   entity vtable stored by Alloc 0x00CFBCE0.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CSCRIPTTHING_IMPLICIT_ASSIGNMENT
#define FABLE_RETAIL_CQ_AWAKENINGTHEORACLESCRIPT_CNECROPOLISGHOST
#define FABLE_RETAIL_NECROPOLIS_GHOST_ALIVE_PREDICATE
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CQ_AwakeningTheOracleScript.h"
#include "engine/CGameScriptInterfaceBase.h"
#include "engine/CTimer.h"
#include "engine/CIsThingAlive.h"
extern CGameScriptInterfaceBase* pDSTGame;               // 0x0143E8F8
inline CTimer::CTimer() { TimerIndex=pDSTGame->RegisterTimer(); }
inline CTimer::~CTimer() { pDSTGame->DeregisterTimer(TimerIndex); }
FABLE_FORCEINLINE CTimer& CTimer::operator=(long time) { pDSTGame->SetTimer(TimerIndex,time); return *this; }
inline long CTimer::GetTime() const { return pDSTGame->GetTimer(TimerIndex); }
FABLE_FORCEINLINE bool CTimer::operator==(long time) const { return GetTime()==time; }
template<> CCountedPointer<CScriptThing>& CCountedPointer<CScriptThing>::operator=(const CCountedPointer<CScriptThing>&);   // 0x00704580
inline CScriptThing::CScriptThing() { }
inline CScriptThing::~CScriptThing() { }
inline void CScriptThing::SetDataString(const CCharString& text) { if (PImp.Data) PImp.Data->SetDataString(text); }
bool FABLE_FASTCALL IsDistanceBetweenThingsUnder(const CScriptThing& a, const CScriptThing& b, float distance);   // 0x00CBE2FF
CCharString FABLE_FASTCALL GFIntToCharString(long);                                                              // 0x0099F830
CCharString FABLE_FASTCALL operator+(const char*, const CCharString&);                                           // 0x0099F690

void NScript::CQ_AwakeningTheOracleScript::CNecropolisGhost::Main()
{
    SetPredicate(CIsThingAlive(Me));
    Game->NewScriptFrame();
    if (IsActiveThreadTerminating())
        return;
    CScriptThing DiggingPoint;
    ++ParentClass.GraveNumbersGivenOut;
    MyGraveNumber = ParentClass.GraveNumbersGivenOut;
    if (ParentClass.DiggingPoints.size() > (unsigned long)ParentClass.PositionTaken) {
        if (IsActiveThreadTerminating())
            return;
        DiggingPoint = ParentClass.DiggingPoints[ParentClass.PositionTaken];
        ++ParentClass.PositionTaken;
    }
    {
        CScriptThing GhostStandsHere = Game->GetNearestWithScriptName(DiggingPoint, "GhostPos");
        GhostStandsHere.SetDataString("SpotTaken");
        Game->EntityTeleportToThing(Me, GhostStandsHere, false);
    }
    if (false) {} else for (;; Game->NewScriptFrame()) {
        if (IsActiveThreadTerminating())
            return;
        CTimer DiggingFlash;
        CTimer ConvDelay;
        while (Game->IsDiggingSpotEnabled(DiggingPoint)) {
            Game->NewScriptFrame();
            if (IsActiveThreadTerminating())
                return;
            if (DiggingFlash == 0) {
                if (IsActiveThreadTerminating())
                    return;
                Game->CreateEffect("Ghost_Appear_01", Me.GetPos(), "", 0.0f, false, false);
                DiggingFlash = 8;
            }
            if (ConvDelay == 0 && IsDistanceBetweenThingsUnder(Me, Game->GetHero(), 15.0f) && MyGraveNumber < 13) {
                if (IsActiveThreadTerminating())
                    return;
                Game->CreateEffect("Ghost_Appear_01", Me.GetPos(), "", 0.0f, false, false);
                long HLStyleConversationIndex = Game->AddNewConversation(Me, false, false);
                Game->AddPersonToConversation(HLStyleConversationIndex, Game->GetHero());
                if (Game->EntityGetSex(Me) == 1) {
                    if (IsActiveThreadTerminating())
                        return;
                    Game->AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_B03_GHOST_MALE_NEAR_GRAVE" + GFIntToCharString(MyGraveNumber), false, Me, Game->GetHero());
                }
                else {
                    if (IsActiveThreadTerminating())
                        return;
                    Game->AddLineToConversation(HLStyleConversationIndex, "TEXT_QST_B03_GHOST_NEAR_GRAVE" + GFIntToCharString(MyGraveNumber), false, Me, Game->GetHero());
                }
                ConvDelay = 16;
            }
        }
        if (IsActiveThreadTerminating())
            return;
        Game->CreateEffect("Ghost_Appear_01", Me.GetPos(), "", 0.0f, false, false);
        if (ParentClass.DiggingPoints.size() != 0) {
            if (IsActiveThreadTerminating())
                return;
            for (long i = 0; i < ParentClass.DiggingPoints.size(); ++i) {
                if (IsActiveThreadTerminating())
                    return;
                DiggingPoint = ParentClass.DiggingPoints[i];
                if (Game->GetNearestWithScriptName(DiggingPoint, "GhostPos").GetDataString() != "SpotTaken") {
                    if (IsActiveThreadTerminating())
                        return;
                    break;
                }
                else {
                    if (IsActiveThreadTerminating())
                        return;
                }
            }
            if (IsActiveThreadTerminating())
                return;
            CScriptThing GhostStandsHere = Game->GetNearestWithScriptName(DiggingPoint, "GhostPos");
            if (GhostStandsHere.GetDataString() != "SpotTaken") {
                if (IsActiveThreadTerminating())
                    return;
                Game->EntityTeleportToThing(Me, GhostStandsHere, false);
                GhostStandsHere.SetDataString("SpotTaken");
                ++ParentClass.GraveNumbersGivenOut;
                MyGraveNumber = ParentClass.GraveNumbersGivenOut;
                Game->EntitySetFacingAngleTowardsThing(Me, DiggingPoint, false);
            }
            else {
                if (IsActiveThreadTerminating())
                    return;
                Game->RemoveThing(Me, false, true);
            }
        }
        else {
            if (IsActiveThreadTerminating())
                return;
            Game->RemoveThing(Me, false, true);
        }
    }
}
