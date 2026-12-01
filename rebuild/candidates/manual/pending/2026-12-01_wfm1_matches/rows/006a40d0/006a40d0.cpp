// Leaf: ?ProcessRolling@CInputProcessJumpingAndRolling@@AAEXABVCInputEvent@@AAVCProcessedInput@@@Z
// Flags: /GS
#define FABLE_RETAIL_PROCESS_ROLLING_PASS30
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR_NORMALISE
#define FABLE_RETAIL_C2DVECTOR_FROM3D
#define FABLE_RETAIL_C2DVECTOR_ASSIGN3D
#define FABLE_RETAIL_C2DVECTOR_ROTATE
#define FABLE_RETAIL_C2DVECTOR_ISNONZERO_DIRECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_ISDEAD_DIRECT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_PLAYER_ISSPELLMODE
#define FABLE_RETAIL_INPUTPROCESS
#define FABLE_RETAIL_CAINPUTPROCESS_ADDTOINTERFACE
#define FABLE_RETAIL_CAINPUTPROCESS_INIT
#define FABLE_RETAIL_INPUTPROCESS_VTABLE
#define FABLE_RETAIL_INPUTPROCESS_ZTARGET
#define FABLE_RETAIL_INPUTPROCESS_MOVEMENT
#define FABLE_RETAIL_COMBAT_INPUT_PASS26
#define FABLE_RETAIL_CINPUTPROCESSJUMPINGANDROLLING_PROCESSPARTS
#define FABLE_RETAIL_CINPUTEVENT_DEVICETYPE
#define FABLE_RETAIL_CINPUTEVENT_ACCESSORS
#define FABLE_RETAIL_CGAMEEVENT_INLINE
#define FABLE_RETAIL_EXPRESSION_FRAME
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_REVERSE
#define FABLE_RETAIL_STLP_LIST_PUSHBACK_DECL_PASS26
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "engine/CInputProcessJumpingAndRolling.h"
#include "engine/CInputEvent.h"
#include "engine/CProcessedInput.h"
#include "engine/CWorld.h"
#include "engine/CPlayer.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/ThingAlive.h"
#include "engine/NGlobalConsole.h"
#include "engine/EGameEventType.h"
#include "engine/GFSqr.h"

// Internal data symbols in the original release and debug input-process objects.
const float ROLL_MAGNITUDE_CUTOFF = 0.8f;
const long PULSE_LIFETIME = 7;

void CInputProcessJumpingAndRolling::ProcessRolling(const CInputEvent& event, CProcessedInput& processed_input)
{
    C2DVector vec;
    if (GetControlMovementFromGameActionEvent(GAME_ACTION_MOVEMENT, event, vec)) {
        bool roll = false;
        float mag = vec.GetMagnitude();
        if (IsEventButtonReleased(event))
            mag = 0.0f;
        long wf = CWorld::GetFrame();
        if (wf == WFLastRoll)
            roll = true;
        if (!roll) {
            if (mag > ROLL_MAGNITUDE_CUTOFF && !StickPulled) {
                StickPulled = true;
                if (PulseEndTimer == 0) {
                    PulseStartTimer = 5;
                    PulseEndTimer = 10;
                }
            }
            if (mag < ROLL_MAGNITUDE_CUTOFF)
                StickPulled = false;
            float current_recorded_mag = PulseVector.GetMagnitude();
            if (PulseStartTimer) {
                --PulseStartTimer;
                if (mag > current_recorded_mag - DELTA_NOTIONAL_ZERO) {
                    PulseVector = vec;
                    current_recorded_mag = mag;
                    CThing* pthing = MyPlayer->GetPControlledCreature();
                    if (IS_THING_ALIVE(pthing)) {
                        if (!MyPlayer->IsSpellMode()) {
                            if (IsGameActionEventInQueue(GAME_ACTION_BLOCK, INPUT_BUTTON_TYPE_HELD))
                                roll = true;
                            else if (IsGameActionEventInQueue(GAME_ACTION_BLOCK, INPUT_BUTTON_TYPE_PRESSED))
                                roll = true;
                        }
                        FacingDirection = pthing->GetPhysicsTC()->GetFacingVector();
                    }
                }
            }
            if (PulseEndTimer) {
                --PulseEndTimer;
                if (PulseEndTimer == 0)
                    PulseVector = C2DVector(0, 0);
                else if (mag < current_recorded_mag * 0.5f) {
                    CThing* pthing = MyPlayer->GetPControlledCreature();
                    if (IS_THING_ALIVE(pthing)) {
                        C3DVector facing_dir = pthing->GetPhysicsTC()->GetFacingVector();
                        Pulses.push_back(std::make_pair(PulseVector, PULSE_LIFETIME));
                        InitialFacingDirections.push_back(facing_dir);
                        PulseStartTimer = 0;
                        PulseEndTimer = 0;
                        PulseVector = C2DVector(0, 0);
                        StickPulled = false;
                    }
                }
            }
            if (!Pulses.empty() && PulseEndTimer) {
                C2DVector active_pulse_dir = Pulses.rbegin()->first;
                active_pulse_dir.AccurateNormalise();
                C2DVector stored_pulse_dir = PulseVector;
                stored_pulse_dir.AccurateNormalise();
                if (active_pulse_dir.Dot(stored_pulse_dir) > 0.707f) {
                    if (NGlobalConsole::GCheatModeEnableDoubleTapRoll)
                        roll = true;
                    FacingDirection = *InitialFacingDirections.rbegin();
                    PulseStartTimer = 0;
                    PulseEndTimer = 0;
                }
            }
            std::list<C3DVector>::iterator it_partner = InitialFacingDirections.begin();
            for (std::list<std::pair<C2DVector, long> >::iterator it = Pulses.begin(); it != Pulses.end();) {
                std::pair<C2DVector, long>& pairery = *it;
                C2DVector& pulse_vector = pairery.first;
                long& pulse_life = pairery.second;
                if (--pulse_life == 0) {
                    it = Pulses.erase(it);
                    it_partner = InitialFacingDirections.erase(it_partner);
                } else {
                    ++it;
                    ++it_partner;
                }
            }
        }
        if (roll && PulseVector.IsNonZero()) {
            PulseVector.AccurateNormalise();
            ProcessAnalogJoystickAxis(PulseVector.X);
            ProcessAnalogJoystickAxis(PulseVector.Y);
            CGameEvent game_event(GAME_EVENT_CONTROLLED_CREATURE_ROLL);
            game_event.AddFloat(PulseVector.X);
            game_event.AddFloat(PulseVector.Y);
            game_event.AddFloat(FacingDirection.X);
            game_event.AddFloat(FacingDirection.Y);
            game_event.AddFloat(FacingDirection.Z);
            processed_input.AddGameEvent(game_event);
            processed_input.SetPriority(GAME_EVENT_PRIORITY_HIGH);
            if (wf != WFLastRoll) {
                Pulses.clear();
                InitialFacingDirections.clear();
                PulseVector = C2DVector(0, 0);
                StickPulled = false;
                WFLastRoll = wf;
            }
        }
    } else if (IsEventGameAction(GAME_ACTION_BLOCK, event) && IsEventButtonPressed(event)) {
        if (!MyPlayer->IsSpellMode()) {
            C2DVector mov_dir(0, 0);
            if (event.GetDeviceType() == INPUT_DEVICE_TYPE_JOYSTICK) {
                mov_dir = event.GetJoystickPosition();
                mov_dir.Y *= -1.0f;
                ProcessAnalogJoystickAxis(mov_dir.X);
                ProcessAnalogJoystickAxis(mov_dir.Y);
            } else if (IS_THING_ALIVE(MyPlayer->GetPControlledCreature()))
                mov_dir = MyPlayer->GetPControlledCreature()->GetLastRelativeMovementAcceleration();
            CThingCreatureBase* pthing = MyPlayer->GetPControlledCreature();
            if (IS_THING_ALIVE(pthing)) {
                C3DVector facing_dir = pthing->GetPhysicsTC()->GetFacingVector();
                const float MAGNITUDE_THRESHOLD = 0.75f;
                if (mov_dir.GetSquaredMagnitude() > GFSqr(MAGNITUDE_THRESHOLD)) {
                    CGameEvent game_event(GAME_EVENT_CONTROLLED_CREATURE_ROLL);
                    game_event.AddFloat(mov_dir.X);
                    game_event.AddFloat(mov_dir.Y);
                    game_event.AddFloat(facing_dir.X);
                    game_event.AddFloat(facing_dir.Y);
                    game_event.AddFloat(facing_dir.Z);
                    processed_input.AddGameEvent(game_event);
                    processed_input.SetPriority(GAME_EVENT_PRIORITY_HIGH);
                }
            }
        }
    }
}
