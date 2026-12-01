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

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef std::pair<C2DVector, long> Pulse;
typedef std::list<Pulse> PulsesList;
typedef std::list<C3DVector> FacesList;
union EngineBuffer { unsigned long word[512]; unsigned char bytes[2048]; };
static EngineBuffer player, creature, physics, process, ebuf, obuf;
static long frame;
static bool stick, released, block, pressed, held, in_queue, spell, cheat;
static int device, alive, issues, cases, events, priority, requests;
static float vx, vy, jx, jy, fx, fy, mx, my;
static float payload[5], expected[5];
const float DELTA_NOTIONAL_ZERO = 0.0001f;
namespace NGlobalConsole { bool GCheatModeEnableDoubleTapRoll; }
template<class T> static T& field(void* p, unsigned offset) {
    return *reinterpret_cast<T*>(static_cast<unsigned char*>(p)+offset);
}
static void check(bool success, int line) {
    if (!success && ++issues <= 12) printf("case %d line %d\n", cases, line);
}
#define CHECK(value) check((value), __LINE__)
long FABLE_FASTCALL CWorld::GetFrame() { return frame; }
bool CInputProcessGameBase::GetControlMovementFromGameActionEvent(EGameAction action, const CInputEvent&, C2DVector& v) const {
    CHECK(action == GAME_ACTION_MOVEMENT);
    if (stick) { v.X = vx; v.Y = vy; }
    return stick;
}
bool CInputProcessGameBase::IsEventGameAction(EGameAction action, const CInputEvent&) const {
    CHECK(action == GAME_ACTION_BLOCK);
    return block;
}
bool CInputProcessGameBase::IsEventButtonReleased(const CInputEvent&) const { return released; }
bool CInputProcessGameBase::IsEventButtonPressed(const CInputEvent&) const { return pressed; }
bool CInputProcessGameBase::IsGameActionEventInQueue(EGameAction action, EInputButtonEventType t) const {
    CHECK(action == GAME_ACTION_BLOCK && (t == INPUT_BUTTON_TYPE_HELD || t == INPUT_BUTTON_TYPE_PRESSED));
    return t == INPUT_BUTTON_TYPE_HELD ? held : in_queue;
}
#ifndef FABLE_ROLL_REAL_AXIS
void CInputProcessGameBase::ProcessAnalogJoystickAxis(float&) const {}
#endif
CThingPlayerCreature* CPlayer::GetPControlledCreature() const {
    return alive == 0 ? 0 : reinterpret_cast<CThingPlayerCreature*>(&creature);
}
EInputDeviceType CInputEvent::GetDeviceType() const { return static_cast<EInputDeviceType>(device); }
C2DVector CInputEvent::GetJoystickPosition() const { return C2DVector(jx,jy); }
C2DVector& C2DVector::AccurateNormalise() {
    const float norm = sqrtf(X*X + Y*Y);
    if (norm > 0) { X /= norm; Y /= norm; }
    return *this;
}
struct FixtureFacing {
    C3DVector facing() const {
        CHECK(static_cast<const void*>(this) == &physics);
        C3DVector out; out.X=fx; out.Y=fy; out.Z=0.25f; return out;
    }
};
void CGameEvent::AddData(long size, const void* source) {
    CHECK(size == 4 && EndPos <= 16);
    memcpy(Data+EndPos,source,size);
    EndPos += static_cast<unsigned char>(size);
}
void CProcessedInput::AddGameEvent(const CGameEvent& g) {
    CHECK(g.Type == 38 && g.Player == -1 && g.EndPos == 20 && g.Valid && !g.Replacement);
    memcpy(payload,g.Data,sizeof(payload)); ++events;
}
#ifndef FABLE_ROLL_REAL_PRIORITY
void CProcessedInput::SetPriority(EGameEventPriority mode) { Priority=mode; }
#endif
void CInputProcessJumpingAndRolling::ProcessInput(const CInputEvent& event, CProcessedInput& result) {
    ProcessRolling(event,result);
}
#ifndef FABLE_ROLL_LINK_PRODUCTION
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

#endif

struct State {
    C2DVector stored, pulse[6];
    C3DVector face, dirs[6];
    long start, end, last, life[6], count;
    bool pulled;
};
static float magnitude(C2DVector v) { return sqrtf(v.X*v.X + v.Y*v.Y); }
static C2DVector unit(C2DVector v) {
    float n=magnitude(v);
    if (n>0) { v.X/=n; v.Y/=n; }
    return v;
}
static C3DVector faced(float a,float b,float c) { C3DVector v;v.X=a;v.Y=b;v.Z=c;return v; }
static void record(C2DVector movement,C3DVector facing) {
    expected[0]=movement.X;expected[1]=movement.Y;
    expected[2]=facing.X;expected[3]=facing.Y;expected[4]=facing.Z;
    ++requests;priority=4;
}
static void predict(State& s) {
    C3DVector facing=faced(fx,fy,0.25f);
    if (!stick) {
        if (block && pressed && !spell && alive==2) {
            C2DVector v=device==1 ? C2DVector(jx,-jy) : C2DVector(mx,my);
            const double squared = double(v.X)*v.X + double(v.Y)*v.Y;
#ifdef FABLE_ROLL_LINK_PRODUCTION
            // Retail compares the live x87 sum directly with 0.5625f.
            if (squared > 0.5625) record(v,facing);
#else
            // Round-to-nearest-even maps the midpoint to 0.5625f.
            // The next binary32 value is 2^-24 higher at this exponent.
            const double midpoint = 0.5625 + 1.0 / 33554432.0;
            if (squared > midpoint) record(v,facing);
#endif
        }
        return;
    }
    bool emit=s.last==frame;
    if (!emit) {
        C2DVector input(vx,vy);
        float m=released ? 0 : magnitude(input);
        if (m>0.8f && !s.pulled) {
            s.pulled=true;
            if (!s.end) {s.start=5;s.end=10;}
        }
        if (m<0.8f) s.pulled=false;
        float previous=magnitude(s.stored);
        if (s.start!=0) {
            --s.start;
            if (m>previous-DELTA_NOTIONAL_ZERO) {
                s.stored=input; previous=m;
                if (alive==2) {s.face=facing;emit=!spell&&(held||in_queue);}
            }
        }
        if (s.end!=0) {
            if (--s.end==0) s.stored=C2DVector(0,0);
            else if (m<previous*0.5f && alive==2) {
                s.pulse[s.count]=s.stored;s.life[s.count]=7;s.dirs[s.count]=facing;++s.count;
                s.start=s.end=0;s.stored=C2DVector(0,0);s.pulled=false;
            }
        }
        if (s.count && s.end) {
            C2DVector a=unit(s.pulse[s.count-1]),b=unit(s.stored);
            if (a.X*b.X+a.Y*b.Y>0.707f) {
                emit=emit||cheat;s.face=s.dirs[s.count-1];s.start=s.end=0;
            }
        }
        long left=0;
        for (int i=0;i<s.count;++i) {
            if (--s.life[i]!=0) {s.pulse[left]=s.pulse[i];s.dirs[left]=s.dirs[i];s.life[left++]=s.life[i];}
        }
        s.count=left;
    }
    if (emit && s.stored.X*s.stored.X+s.stored.Y*s.stored.Y > DELTA_NOTIONAL_ZERO*DELTA_NOTIONAL_ZERO) {
        s.stored=unit(s.stored);record(s.stored,s.face);
        if (s.last!=frame) {s.count=0;s.stored=C2DVector(0,0);s.pulled=false;s.last=frame;}
    }
}
static unsigned rng;
static unsigned choose(unsigned size) {rng=rng*1664525U+1013904223U;return (rng>>12)%size;}
static bool closef(float a,float b) {return fabs(a-b)<0.000002;}
static bool eq2(C2DVector a,C2DVector b) {return closef(a.X,b.X)&&closef(a.Y,b.Y);}
static bool eq3(C3DVector a,C3DVector b) {return closef(a.X,b.X)&&closef(a.Y,b.Y)&&closef(a.Z,b.Z);}
static void test(unsigned seed) {
    ++cases;rng=seed;
    memset(&player,0,sizeof player);memset(&creature,0,sizeof creature);
    memset(&physics,0,sizeof physics);memset(&process,0,sizeof process);memset(&obuf,0,sizeof obuf);
    events=priority=requests=0;
    const float values[]={0,0.0001f,0.2f,0.5f,0.75f,0.8f,1.0f,-1.0f};
    frame=51;stick=choose(3)!=0;released=choose(5)==0;block=choose(4)!=0;pressed=choose(4)!=0;
    held=choose(2)!=0;in_queue=choose(2)!=0;spell=choose(4)==0;
    cheat=choose(2)!=0;NGlobalConsole::GCheatModeEnableDoubleTapRoll=cheat;
    alive=choose(3);device=1+choose(3);
    vx=values[choose(8)];vy=values[choose(8)];jx=values[choose(8)];jy=values[choose(8)];
    mx=values[choose(8)];my=values[choose(8)];fx=0.3f;fy=-0.4f;
    State s;s.stored=C2DVector(values[choose(8)],values[choose(8)]);s.face=faced(7,8,9);
    s.start=choose(4);s.end=choose(5);s.pulled=choose(2)!=0;s.last=choose(5)==0?51:50;s.count=choose(4);
    for(int i=0;i<s.count;++i) {
        s.pulse[i]=C2DVector(values[choose(8)],values[choose(8)]);
        s.dirs[i]=faced(float(i),float(i+1),float(i+2));s.life[i]=1+choose(4);
    }
    C3DVector (FixtureFacing::*fn)() const=&FixtureFacing::facing;
    unsigned long table[71]={0};memcpy(&table[70],&fn,4);field<void*>(&physics,0)=table;
    field<void*>(&creature,0x60)=&physics;creature.bytes[0x91]=alive==1;
    field<float>(&creature,0x1c0)=mx;field<float>(&creature,0x1c4)=my;
    player.bytes[0x218]=spell;field<void*>(&process,0x18)=&player;
    CInputProcessJumpingAndRolling& pc=*reinterpret_cast<CInputProcessJumpingAndRolling*>(&process);
    pc.PulseVector=s.stored;pc.FacingDirection=s.face;pc.PulseStartTimer=s.start;pc.PulseEndTimer=s.end;
    pc.StickPulled=s.pulled;pc.WFLastRoll=s.last;
    new(&pc.Pulses) PulsesList;new(&pc.InitialFacingDirections) FacesList;
    for(int i=0;i<s.count;++i) {pc.Pulses.push_back(Pulse(s.pulse[i],s.life[i]));pc.InitialFacingDirections.push_back(s.dirs[i]);}
    predict(s);
    pc.CInputProcessJumpingAndRolling::ProcessInput(*reinterpret_cast<CInputEvent*>(&ebuf),*reinterpret_cast<CProcessedInput*>(&obuf));
    CHECK(events==requests);CHECK(obuf.word[0xac/4]==static_cast<unsigned long>(priority));
    if(events==1) for(int k=0;k<5;++k) CHECK(closef(expected[k],payload[k]));
    CHECK(eq2(pc.PulseVector,s.stored));CHECK(eq3(pc.FacingDirection,s.face));
    CHECK(pc.PulseStartTimer==s.start && pc.PulseEndTimer==s.end);
    CHECK(pc.StickPulled==s.pulled && pc.WFLastRoll==s.last);
    PulsesList::iterator it=pc.Pulses.begin();FacesList::iterator f=pc.InitialFacingDirections.begin();
    for(int k=0;k<s.count;++k) {
        if(it==pc.Pulses.end()||f==pc.InitialFacingDirections.end()) {CHECK(false);break;}
        CHECK(eq2(it->first,s.pulse[k])&&it->second==s.life[k]);CHECK(eq3(*f,s.dirs[k]));++it;++f;
    }
    CHECK(it==pc.Pulses.end() && f==pc.InitialFacingDirections.end());
    pc.Pulses.~PulsesList();pc.InitialFacingDirections.~FacesList();
}
int __cdecl main() {
    for (unsigned seed=0;seed<8192;++seed) test(seed);
    CHECK(cases == 8192);
    printf("006a40d0_TEST %s\n",issues?"FAIL":"PASS");return issues!=0;
}
