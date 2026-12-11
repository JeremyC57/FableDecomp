// Leaf: ?FrameUpdate@CTCTavernGameCoinGolf@@UAEXXZ
// Flags: /O2 /Oy /W3 /Gr
// Inline-budget: The retail arc tangent and rounding sequence at 007D30E1 is expanded through the existing C2DVector::GetAngleXY opt-in.
// Inferred: FableWin 042CE924 and retail 0126F428 contain the same binary32 arrow offset 3DA8F5C2.
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_LANDSCAPE_DEBUG_REPORT_PASS32
#define FABLE_RETAIL_CARRAY_DEBUG_MESSAGE_PASS29
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_SHOVE_FRAME_PASS23
#define FABLE_RETAIL_CTAVERNGAMECOINGOLFDEF_SUBDEF
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_CTCTAVERNGAME_POSITIONMESH
#define FABLE_RETAIL_CTCTAVERNGAME_HIDEMESH
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_CTCTAVERNGAME_GETGAMESTATE
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COMPONENT_CTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_NORMALISE
#define FABLE_RETAIL_CRIGHTHANDEDSET
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CTavernGameDef.h"
#include "engine/CTavernGameCoinGolfDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CTCTavernGame.h"
#include "engine/CTCTavernGameCoinBase.h"
#include "engine/CTCTavernGameCoinGolf.h"
#include "fable_game.h"
#include "engine/CThingObject.h"
#include "engine/CDebugManager.h"
#include "engine/CSystemManager.h"
#include "fable_assert.h"
#ifdef _MSC_VER
#pragma intrinsic(sqrt, atan2, fmod)
#endif

void CTCTavernGameCoinGolf::FrameUpdate()
{
    CTCTavernGame::FrameUpdate();
    if (!IsBeingPlayed)
        return;
    CDefPointer<const CTavernGameCoinGolfDef> pdef;
    if (!GetParentThing().PeekBaseDef().GetSubDef(&pdef))
        FABLE_RETAIL_ASSERT(false);
    switch (GetGameState()) {
    case ETGS_AIM_COIN:
#if defined(_MSC_VER) && !defined(FABLE_PORTABLE)
        if (false && !Held && GFGetSystemManager()->GetDebugManager()->DoErrorMessage(
                CCharString("Held != NULL"), CCharString(""), CWideString(L"tc_tavern_game_coin_golf.cpp"),
                204, NDebugManager::ERROR_TYPE_CRITICAL) && IsDebuggerPresent())
            __debugbreak();
#endif
        if (Held->Vel.GetMagnitude() < pdef->JoystickMagBelow) {
            HideMesh(Arrow);
        } else {
            C2DVector arrow_pos = Held->Pos + Held->Vel * pdef->TargetDistanceScale
                + (Held->Vel / Held->Vel.GetMagnitude()) * 0.082499996f;
            PositionMesh(Arrow, BoardPos, BoardRHSet, C3DVector(arrow_pos.X, arrow_pos.Y, 0.0f),
                         0.0f, Held->Vel.GetAngleXY() + 0.5f);
        }
        break;
    default:
        HideMesh(Arrow);
        break;
    }
    switch (GetGameState()) {
    case ETGS_WATCH_COINS: {
        float time_delta = 1.0f / CMainGameComponent::GetConstantFPS();
        long physics_frames = 5;
        for (long n = 0; n < physics_frames; ++n)
            UpdateCoins(time_delta / physics_frames);
        if (Held && Held->Pos.GetMagnitude() > 0.9f)
            Held->Vel = C2DVector(0.0f, 0.0f);
        UpdateCoinSounds(false);
        CDefPointer<const CTavernGameDef> base_pdef;
        if (!GetParentThing().PeekBaseDef().GetSubDef(&base_pdef))
            FABLE_RETAIL_ASSERT(false);
        if (Held && Held->Pos.GetMagnitude() > 0.9f) {
            GameWon = false;
            PlaySoundW("TAVERN_GAME_LOSE_GAME");
            SetStateAfterOK(GetText(base_pdef->LosePhrase), GetText(base_pdef->Continue), ETGS_END_ROUND);
        } else if (AtRest(pdef->RestSpeed)) {
            ++Score;
            if (Held && (Held->Pos - GoalPos).GetMagnitude() < GoalRadius) {
                if (CurrentCourse + 1 == pdef->Courses) {
                    GameWon = true;
                    PlaySoundW("TAVERN_GAME_WIN_GAME");
                    SetStateAfterOK(GetText(base_pdef->WinPhrase), GetText(base_pdef->Continue), ETGS_END_ROUND);
                } else {
                    PlaySoundW("TAVERN_GAME_CORRECT");
                    ++CurrentCourse;
                    SetupForNewRound();
                    SetState(ETGS_AIM_COIN);
                }
            } else if (Score >= TargetRound) {
                GameWon = false;
                PlaySoundW("TAVERN_GAME_LOSE_GAME");
                SetStateAfterOK(GetText(base_pdef->LosePhrase), GetText(base_pdef->Continue), ETGS_END_ROUND);
            } else {
                AverageJoystickPos = C2DVector(0.0f, 0.0f);
                MousePosEffect = C2DVector(0.0f, 0.0f);
                SetState(ETGS_AIM_COIN);
            }
        }
        break;
    }
    }
    if (GetGameState() == ETGS_WAIT_FOR_YES_NO && YesState == ETGS_QUIT_MID_GAME)
        UpdateCoinSounds(true);
    UpdateMeshes();
}
