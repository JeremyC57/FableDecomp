// Behaviour test for 0x00910D50 CAIStateGroup_MinionGuardHeardYellForHelp::FindYellForHelpEvent(), linked with the row's object (the test only declares
// the function and defines what it calls out of line): the messages of the world's message manager are gone through from the front, each asked in the
// order type 11, originator alive, seen or heard by the guard's creature; the first that passes comes back, else null.
#include <stdio.h>
#include <string.h>
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s log %s\n", __LINE__, #c, g_log); return 1; } } while (0)
static char g_log[256]; static void Log(char c) { int n = (int)strlen(g_log); if (n < 255) { g_log[n] = c; g_log[n + 1] = 0; } }
// ---- the game's types as far as the calls need them
enum EAIActionReturn { AI_ACTION_FINISHED = 2 }; enum EAIActionRepeat { ACTION_REPEAT_UNTIL_FINISHED = 1 }; enum EMovementType { AI_MOVEMENT_RUNNING = 5 };
class CBaseObject; class CThing; class CThingAICreature; class CThingCreatureBase; class CThingPlayerCreature; class CCreatureActionBase; class CPlayer; class CMessageEvent;
class CBaseIntelligentPointer { public:
    CBaseIntelligentPointer(); virtual ~CBaseIntelligentPointer(); CBaseObject* GetPItem() const; void SetPItem(CBaseObject* item);
    void* PData;
};
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer { public: virtual ~CIntelligentPointer() { } };
struct SThing { void** Vtable; unsigned char Pad04[0x68]; unsigned long Flags; unsigned char Pad70[0x21]; unsigned char Bits; unsigned char Rest[0x20]; };   // type flags +0x6c, dead = bit 0 at +0x91
struct SEvent { long Head[2]; long Type; unsigned char Pad0c[0x3c]; void* OriginatorVtable; SThing* Originator; long Target[2]; };                             // 0x58 bytes, POriginator +0x48
struct SNode { SNode* Next; SNode* Prev; SEvent Event; };
class CMessageEventManager { public: void* World; SNode* Messages; void RemoveMessage(const CMessageEvent* event); };
class CWorld { public: unsigned char Pad[0x60]; CMessageEventManager* Manager; };
class CPlayerManager { public: CPlayer& GetMainPlayer(); };
class CPlayer { public: CThingPlayerCreature* GetPControlledCreature() const; };
struct SBrain { unsigned char Pad[0x18]; SThing* Creature; };
class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase() { }
    SBrain* PBrain;
    void Terminate();
protected:
    const CWorld& PeekWorld() const; CWorld& GetWorld() const; CPlayerManager& GetPlayerManager() const;
    EAIActionReturn AIAction_PerformActionAndWait(const CCreatureActionBase& action, bool wait);
    EAIActionReturn AIAction_LookAtThing(EAIActionRepeat repeat, CIntelligentPointer<const CThing> thing, long frames, float speed);
    EAIActionReturn AIAction_MoveToThingProximity(EAIActionRepeat repeat, CIntelligentPointer<const CThing> thing, float radius, bool& calculated, EMovementType movement, bool a, bool b, bool c, bool d, float e);
};
class CAIStateGroup_MinionGuardHeardYellForHelp : public CAIStateGroupBase { public:
    virtual void Update(); virtual bool IsRunnable();
    friend struct SAccess;
private:
    const CMessageEvent* FindYellForHelpEvent();
};
typedef CAIStateGroup_MinionGuardHeardYellForHelp Group;
struct SAccess { static const CMessageEvent* Find(Group& g) { return g.FindYellForHelpEvent(); } };
class CMessageEventFilter_IsOfType { public: long Type; bool operator()(const CMessageEvent&) const; };
class CMessageEventFilter_IsOriginatorAlive { public: bool operator()(const CMessageEvent&) const; };
class CMessageEventFilter_CanBeSeenOrHeard { public: SThing* Creature; bool operator()(const CMessageEvent&) const; };
class CCreatureActionBase { public: virtual ~CCreatureActionBase(); void* Fields[8]; };
class CCreatureAction_DeclarePlayerACriminal : public CCreatureActionBase { public:
    CCreatureAction_DeclarePlayerACriminal(CThingCreatureBase& guard, CThingPlayerCreature& hero); virtual ~CCreatureAction_DeclarePlayerACriminal();
};
// ---- the world of the test
static void* g_table[93]; static SThing g_guard, g_yeller, g_hero; static SThing* g_controlled = 0; static float g_fov = 180.0f, g_part = 1.0f / 360.0f, g_speed;
static CWorld g_world; static CMessageEventManager g_manager; static CPlayerManager g_players; static CPlayer* const g_player = (CPlayer*)&g_players;
static SBrain g_brain; static SNode g_head, g_node[4]; static long g_groupData[5]; static Group& g_group = *(Group*)g_groupData;
static unsigned g_heard = 0; static int g_live = 0; static bool g_bad = false; static const void* g_expected = 0;
static int g_look = 2, g_moves = 0, g_lastMove = 0, g_moveEnd = 2, g_dieAt = -1;
static void Bad(bool wrong) { if (wrong) { g_bad = true; Log('!'); } }
static int Number(const CMessageEvent& e) { for (int i = 0; i < 4; ++i) if ((const void*)&e == &g_node[i].Event) return i; Bad(true); return 0; }
CBaseIntelligentPointer::CBaseIntelligentPointer() { PData = 0; ++g_live; }                                                  // 0x00A01B10
CBaseIntelligentPointer::~CBaseIntelligentPointer() { --g_live; }                                                            // 0x00A01C10
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return (CBaseObject*)PData; }                                       // 0x00A01B50
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { PData = item; }                                                  // 0x00A01B90
bool CMessageEventFilter_IsOfType::operator()(const CMessageEvent& e) const { Log('T'); Bad(Type != 11); return ((const SEvent&)e).Type == Type; }                                  // 0x006AF1C0
bool CMessageEventFilter_IsOriginatorAlive::operator()(const CMessageEvent& e) const { Log('O'); const SThing* t = ((const SEvent&)e).Originator; return t != 0 && !(t->Bits & 1); }
bool CMessageEventFilter_CanBeSeenOrHeard::operator()(const CMessageEvent& e) const { Log('H'); Bad(Creature != &g_guard); return (g_heard >> Number(e) & 1) != 0; }
const CWorld& CAIStateGroupBase::PeekWorld() const { Bad((void*)this != (void*)g_groupData); Log('P'); return g_world; }      // 0x008FCFA0
CWorld& CAIStateGroupBase::GetWorld() const { Bad((void*)this != (void*)g_groupData); Log('W'); return g_world; }
CPlayerManager& CAIStateGroupBase::GetPlayerManager() const { Bad((void*)this != (void*)g_groupData); Log('m'); return g_players; }
CPlayer& CPlayerManager::GetMainPlayer() { Bad(this != &g_players); Log('p'); return *g_player; }
CThingPlayerCreature* CPlayer::GetPControlledCreature() const { Bad(this != g_player); Log('c'); return (CThingPlayerCreature*)g_controlled; }
void CAIStateGroupBase::Terminate() { Bad((void*)this != (void*)g_groupData); Log('t'); }                                     // 0x008FCF40
void CMessageEventManager::RemoveMessage(const CMessageEvent* event)
{
    Log('r'); Bad(this != &g_manager || (const void*)event != g_expected);
    ((SEvent*)event)->Originator = 0;                          // the message is gone: the function must have taken the originator before
}
static float __fastcall GetFOV(void* self) { Bad(self != &g_guard); Log('f'); return g_fov; }                                // slot 92 of the creature's vtable
EAIActionReturn CAIStateGroupBase::AIAction_LookAtThing(EAIActionRepeat repeat, CIntelligentPointer<const CThing> thing, long frames, float speed)
{
    Log('L'); g_speed = g_fov * g_part; Bad((void*)this != (void*)g_groupData || repeat != 1 || frames != 35 || speed != g_speed || (thing.PData != &g_yeller && thing.PData != 0));
    Bad((thing.PData == 0) != (g_yeller.Flags != 15 && g_yeller.Flags != 31)); if (g_dieAt == 0) g_yeller.Bits |= 1;
    return (EAIActionReturn)g_look;
}
EAIActionReturn CAIStateGroupBase::AIAction_MoveToThingProximity(EAIActionRepeat repeat, CIntelligentPointer<const CThing> thing, float radius, bool& calculated, EMovementType movement, bool a, bool b, bool c, bool d, float e)
{
    Log('M'); Bad((void*)this != (void*)g_groupData || repeat != 2 || thing.PData != &g_yeller || radius != 3.0f || movement != 5 || !a || b || !c || !d || e != 0.0f);
    Bad(calculated != (g_moves != 0)); calculated = true; ++g_moves; if (g_dieAt == g_moves) g_yeller.Bits |= 1;
    return (EAIActionReturn)(g_moves < g_lastMove ? 4 : g_moveEnd);
}
CCreatureActionBase::~CCreatureActionBase() { }
CCreatureAction_DeclarePlayerACriminal::CCreatureAction_DeclarePlayerACriminal(CThingCreatureBase& guard, CThingPlayerCreature& hero) { Log('d'); Bad((void*)&guard != &g_guard || (void*)&hero != &g_hero); Fields[0] = this; }
CCreatureAction_DeclarePlayerACriminal::~CCreatureAction_DeclarePlayerACriminal() { Log('x'); Bad(Fields[0] != this); }
EAIActionReturn CAIStateGroupBase::AIAction_PerformActionAndWait(const CCreatureActionBase& action, bool wait) { Log('A'); Bad((void*)this != (void*)g_groupData || wait || action.Fields[0] != (void*)&action); return (EAIActionReturn)3; }
static void Setup(int messages)
{
    int i; g_log[0] = 0; g_live = 0; g_bad = false; g_moves = 0; g_table[92] = (void*)GetFOV; g_heard = 15; g_expected = 0;
    memset(&g_guard, 0, sizeof(SThing)); memset(&g_yeller, 0, sizeof(SThing)); memset(&g_hero, 0, sizeof(SThing));
    g_guard.Vtable = g_table; g_guard.Bits = 1; g_yeller.Flags = 15; g_yeller.Bits = 0xFE; g_hero.Bits = 0xFE; g_controlled = &g_hero;      // only bit 0 says dead; the guard's own state is not asked
    g_world.Manager = &g_manager; g_manager.World = &g_world; g_manager.Messages = &g_head; g_brain.Creature = &g_guard; g_groupData[0] = 0; g_groupData[1] = (long)&g_brain;
    g_head.Next = g_head.Prev = &g_head;
    for (i = 0; i < 4; ++i) { memset(&g_node[i], 0, sizeof(SNode)); g_node[i].Event.Type = 11; g_node[i].Event.Originator = &g_yeller; }
    for (i = 0; i < messages; ++i) { g_node[i].Next = &g_head; g_node[i].Prev = g_head.Prev; g_head.Prev->Next = &g_node[i]; g_head.Prev = &g_node[i]; }
    g_look = 2; g_lastMove = 1; g_moveEnd = 2; g_dieAt = -1; g_fov = 180.0f;
}
#define CALL(want) do { const void* got = SAccess::Find(g_group); CHECK(got == ((want) < 0 ? (const void*)0 : &g_node[(want) < 0 ? 0 : (want)].Event)); } while (0)
// ---- the search: the first message of type 11 whose originator is alive and which the creature sees or hears
#define ASK(messages, change, log, want) do { Setup(messages); change; CALL(want); CHECK(strcmp(g_log, log) == 0 && !g_bad && g_live == 0); } while (0)
int main()
{
    static SThing dead; dead.Bits = 1;
    ASK(0, (void)0, "P", -1);
    ASK(1, (void)0, "PTOH", 0);
    ASK(4, (void)0, "PTOH", 0);
    ASK(4, g_node[0].Event.Type = 10; g_node[1].Event.Originator = &dead; g_heard = 8, "PTTOTOHTOH", 3);
    ASK(3, g_node[0].Event.Originator = 0; g_node[1].Event.Type = 12, "PTOTTOH", 2);
    ASK(3, g_heard = 0, "PTOHTOHTOH", -1);
    ASK(2, g_node[0].Event.Type = 0; g_node[1].Event.Type = 11 + 256, "PTT", -1);
    printf("00910d50_TEST PASS\n");
    return 0;
}
