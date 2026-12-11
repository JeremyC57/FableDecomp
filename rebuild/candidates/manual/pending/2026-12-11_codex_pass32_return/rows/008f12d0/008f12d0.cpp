// Leaf: ?ProcessInput@CTCTavernGameCardBase@@UAEXABVCInputEvent@@AAVCProcessedInput@@PAVCInputProcessTavernGame@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_STATTYPE
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_DONOR_NAMES_PASS23
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGOBJECT
#define FABLE_RETAIL_CTHINGOBJECT_CREATE
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_CTAVERNGAMECARDBASEDEF
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCTAVERNGAME_GETGAMESTATE
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCTAVERNGAME_GETDEF_OUTOFLINE
#define FABLE_RETAIL_CTAVERNGAMECARDBASEDEF_TYPENAME
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CTCTAVERNGAME_POSITIONMESH
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CSUBTITLERENDERER
#define FABLE_RETAIL_CSUBTITLERENDERER_CLEAR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_INPUTPROCESS_ZTARGET
#define FABLE_RETAIL_INPUTPROCESS_MOVEMENT
#define FABLE_RETAIL_CINPUTPROCESSTAVERNGAME_PRESSED_ACCESS
#define FABLE_RETAIL_CPROCESSEDINPUT_PERFORMED
#define FABLE_RETAIL_CTAVERNGAMEDEF
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CTavernGameDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCTavernGame.h"
#include "engine/CPlayerGui.h"
#include "engine/CWorld.h"
#include "fable_game.h"
#include "engine/CRGBColour.h"
#include "engine/EGameAction.h"
#include "engine/CInputEvent.h"
#include "engine/CProcessedInput.h"
#include "engine/CInputProcessGameBase.h"
#include "engine/CInputProcessTavernGame.h"
#include "engine/CThingObject.h"
#include "engine/CTavernGameCardBaseDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CTCTavernGameCardBase.h"
#include "fable_assert.h"
#include "engine/CTCPhysicsBase.h"

inline void CTCTavernGameCardBase::GetCardDef(CDefPointer<const CTavernGameCardBaseDef>* pdef)
{
    CDefPointer<const CTavernGameCardBaseDef> new_pdef;
    GetParentThing().PeekBaseDef().GetSubDef(&new_pdef);
    *pdef = new_pdef;
}

void CTCTavernGameCardBase::ProcessInput(const CInputEvent& event, CProcessedInput& processed_input,
                                        CInputProcessTavernGame* input_process)
{
    switch (GetGameState()) {
    case ETGS_CARDS_MAIN_GAME:
        if (input_process->IsEventButtonPressed(event)) {
            if (input_process->IsEventGameAction(GAME_ACTION_ANSWER_QUESTION_YES, event)) {
                if (!SelectCard()) {
                    CDefPointer<const CTavernGameDef> pdef;
                    GetDef(&pdef);
                    if (GameWon)
                        PlaySoundW("TAVERN_GAME_WIN_GAME");
                    else
                        PlaySoundW("TAVERN_GAME_LOSE_GAME");
                    SetStateAfterOK(GetText(GameWon ? pdef->WinPhrase : pdef->LosePhrase),
                                    GetText(pdef->Continue), ETGS_TURN_CARDS_BACK);
                } else if (SelectedCard && !SelectedCard->FaceDown && !SelectedCard->Turning) {
                    PlaySoundW("TAVERN_GAME_CARD_PICK");
                    PlaySoundW("TAVERN_GAME_CARD_FLIP");
                    SelectedCard->Turn();
                }
                processed_input.SetAsPerformedEvent();
            }
            if (input_process->IsEventGameAction(GAME_ACTION_ANSWER_QUESTION_THIRD, event) ||
                input_process->IsEventGameAction(GAME_ACTION_TAVERN_GAME_QUIT, event)) {
                CPlayerGui::Get().GetSubtitleRenderer().Clear(false);
                CDefPointer<const CTavernGameDef> pdef;
                GetDef(&pdef);
                SetStateAfterYesNo(GetTextWithNarrator(pdef->Quit), GetText(pdef->Yes), ETGS_QUIT_MID_GAME,
                                   GetText(pdef->No), GetGameState());
                processed_input.SetAsPerformedEvent();
            }
        }
    case ETGS_CARDS_MOVING_OUT:
    case ETGS_CARDS_TURNING_UP:
    case ETGS_CARDS_TURNING_BACK:
    case ETGS_CARDS_MOVING_BACK:
        if (input_process->IsEventGameAction(GAME_ACTION_TAVERN_GAME_MOVEMENT, event)) {
            C2DVector joy_pos;
            input_process->GetControlMovementFromGameActionEvent(GAME_ACTION_TAVERN_GAME_MOVEMENT, event, joy_pos);
            CTCPhysicsBase* physics = 0;
            if (!Pointer->GetTC(&physics))
                FABLE_RETAIL_ASSERT(false);
            CDefPointer<const CTavernGameCardBaseDef> pdef;
            GetCardDef(&pdef);
            C3DVector new_pos_relative_global;
            ETavernGameControlType control_type = ETGCT_RELATIVE;
            switch (control_type) {
            case ETGCT_ABSOLUTE:
                new_pos_relative_global = C3DVector(0.0f, 0.0f, pdef->PointerHeightOffset);
                break;
            case ETGCT_RELATIVE:
                new_pos_relative_global = Pointer->GetPos() - GamePositionPos;
                break;
            }
            C3DVector new_pos;
            float impulse_scale = pdef->ImpulseScalePC;
            new_pos.X = new_pos_relative_global.Dot(GamePositionRHSet.GetRight()) + joy_pos.X * impulse_scale;
            new_pos.Y = new_pos_relative_global.Dot(GamePositionRHSet.GetForward()) + joy_pos.Y * impulse_scale;
            new_pos.Z = pdef->PointerHeightOffset;
            if (new_pos.X < MinX) new_pos.X = MinX;
            else if (new_pos.X > MaxX) new_pos.X = MaxX;
            if (new_pos.Y < MinY) new_pos.Y = MinY;
            else if (new_pos.Y > MaxY) new_pos.Y = MaxY;
            PositionMesh(Pointer, GamePositionPos, GamePositionRHSet, new_pos, 0.0f, 0.0f);
            processed_input.SetAsPerformedEvent();
        }
        break;
    default:
        CTCTavernGame::ProcessInput(event, processed_input, input_process);
        break;
    }
}
