// Behaviour test for 0x00694020 CCreatureActionBase::FrameUpdate(), linked with the row's object. The test holds only what the function calls out of line
// (action-event algorithms, interface map, haste and sound components, string and tree functions) and a creature action whose virtuals record their calls.
#include <stdio.h>
#include <string.h>
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s log %s\n", __LINE__, #c, g_log); return 1; } } while (0)
static char g_log[1024];
static void Log(const char* s) { if (strlen(g_log) + strlen(s) < 1000) strcat(g_log, s); }

enum ETCInterfaceType { TCI_SOUND = 0x10, TCI_ENTITY_EVENTS = 0x42, TCI_HASTE = 0x8c, TCI_LAST = 0x7fffffff };
class CTCBase;
class CBaseObject;
class CTCParamsBase;
static int g_strings = 0;                                              // live strings
class CCharString { public:
    CCharString(const char* text, long length);
    CCharString(const CCharString& other);
    ~CCharString();
    const char* Text;
};
CCharString::CCharString(const char* text, long length) : Text(text) { if (length != -1) Log("length? "); ++g_strings; }
CCharString::CCharString(const CCharString& other) : Text(other.Text) { ++g_strings; }
CCharString::~CCharString() { --g_strings; }

struct SInfo { unsigned long RefCount; void (__fastcall* DeleteFunc)(void*); void* Data; };   // CCPPointerInfo
template <class T> class CCountedPointer { public: T* Data; SInfo* Info; };
class CCreatureActionBase;
namespace NCreatureAction {
class CActionEventBase { public: long ActivationFrame; bool Finished; };
class CDispatchActionEventIfActivationFrame { public:
    CDispatchActionEventIfActivationFrame(long frame, CCreatureActionBase& action) : Frame(frame), Action(&action) { }
    long Frame; CCreatureActionBase* Action;
};
class CIsActionEventFinished { };
}
typedef CCountedPointer<NCreatureAction::CActionEventBase> TEvent;
static long g_dispatchFrame; static CCreatureActionBase* g_dispatchAction; static int g_removeCopies;
static void __fastcall DeleteEvent(void* data);
static void Assign(TEvent& to, const TEvent& from)
{
    if (from.Info) ++from.Info->RefCount;
    if (to.Info && --to.Info->RefCount == 0) to.Info->DeleteFunc(to.Info->Data);
    to.Data = from.Data; to.Info = from.Info;
}
namespace std {
struct random_access_iterator_tag { };
template <class I, class F> F __fastcall for_each(I first, I last, F f);                                 // 0x00695B20
template <class I, class P> I __fastcall __find_if(I first, I last, P pred, const random_access_iterator_tag&);   // 0x00695E30
template <class I, class O, class P> O __fastcall remove_copy_if(I first, I last, O result, P pred);     // 0x00696240
template <> NCreatureAction::CDispatchActionEventIfActivationFrame __fastcall for_each<TEvent*, NCreatureAction::CDispatchActionEventIfActivationFrame>(TEvent* first, TEvent* last, NCreatureAction::CDispatchActionEventIfActivationFrame f)
{
    g_dispatchFrame = f.Frame; g_dispatchAction = f.Action;
    for (; first != last; ++first) if (first->Data->ActivationFrame <= f.Frame) first->Data->Finished = true;
    return f;
}
template <> TEvent* __fastcall __find_if<TEvent*, NCreatureAction::CIsActionEventFinished>(TEvent* first, TEvent* last, NCreatureAction::CIsActionEventFinished, const random_access_iterator_tag&)
{
    while (first != last && !first->Data->Finished) ++first;
    return first;
}
template <> TEvent* __fastcall remove_copy_if<TEvent*, TEvent*, NCreatureAction::CIsActionEventFinished>(TEvent* first, TEvent* last, TEvent* result, NCreatureAction::CIsActionEventFinished)
{
    ++g_removeCopies;
    for (; first != last; ++first) if (!first->Data->Finished) { Assign(*result, *first); ++result; }
    return result;
}
template <class A, class B> struct pair { pair(const A& a, const B& b) : first(a), second(b) { } A first; B second; };
template <class T> struct less;
template <class T> class allocator;
template <class P> struct _Select1st;
template <class T> struct _Nonconst_traits;
struct _Rb_tree_node_base { long _M_color; _Rb_tree_node_base* _M_parent; _Rb_tree_node_base* _M_left; _Rb_tree_node_base* _M_right; };
template <class V, class Traits> struct _Rb_tree_iterator { _Rb_tree_iterator(_Rb_tree_node_base* x) : _M_node(x) { } _Rb_tree_node_base* _M_node; };
template <class K, class V, class KeyOfValue, class Compare, class Alloc> class _Rb_tree { public:
    typedef _Rb_tree_iterator<V, _Nonconst_traits<V> > iterator;
    unsigned int erase(const K& key);                                  // 0x0058119B
    pair<iterator, bool> insert_unique(const V& value);                // 0x00580D21
    void* Header; unsigned long Count;
};
template <class D> struct _Rb_global { static _Rb_tree_node_base* __cdecl _Rebalance_for_erase(_Rb_tree_node_base* z, _Rb_tree_node_base*& root, _Rb_tree_node_base*& leftmost, _Rb_tree_node_base*& rightmost); };
}
typedef std::pair<void* const, float> TMultiplier;
typedef std::_Rb_tree<void*, TMultiplier, std::_Select1st<TMultiplier>, std::less<void*>, std::allocator<TMultiplier> > TMultipliers;
class CTCHaste { public:
    unsigned char _data[0x18];
    TMultipliers Multipliers;                                          // +0x18
private:
    void UpdateActionSpeedMultiplier();                                // 0x00800020
};
static CTCHaste g_haste; static int g_hasteUpdates; static void* g_paused; static float g_multiplier;
void CTCHaste::UpdateActionSpeedMultiplier() { if (this == &g_haste) ++g_hasteUpdates; }
template <> unsigned int TMultipliers::erase(void* const& key) { Log("release "); if (this != &g_haste.Multipliers || g_paused != key) return 0; g_paused = 0; return 1; }
template <> std::pair<TMultipliers::iterator, bool> TMultipliers::insert_unique(const TMultiplier& value)
{
    Log("pause "); if (this == &g_haste.Multipliers) { g_paused = value.first; g_multiplier = value.second; }
    return std::pair<iterator, bool>(iterator(0), true);
}

template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class C> class CVectorMap { public: std::pair<K, V>* First; std::pair<K, V>* Last; std::pair<K, V>* LowerBound(const K& key); };
typedef std::pair<ETCInterfaceType, CTCBase*> TEntry;
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > TInterfaces;
template <> TEntry* TInterfaces::LowerBound(const ETCInterfaceType& key) { TEntry* p = First; while (p != Last && p->first < key) ++p; return p; }   // 0x0040F020
class CThing { public:
    CTCBase* AddTC(const CCharString& name, bool activate, const CTCParamsBase* params);                 // 0x004C9D60
    unsigned char _pad00[0x20];
    unsigned long Present[9];                                          // +0x20
    TInterfaces Interfaces;                                            // +0x44
};
static CTCBase* const HASTE = (CTCBase*)&g_haste;
static int g_addFailures;
static void SetPresent(CThing& t, long type) { t.Present[type >> 5] |= 1UL << (type & 31); }
CTCBase* CThing::AddTC(const CCharString& name, bool activate, const CTCParamsBase* params)
{
    Log(strcmp(name.Text, "CTCHaste") == 0 && !activate && params == 0 ? "add " : "add? ");
    if (g_addFailures > 0) { --g_addFailures; return 0; }
    SetPresent(*this, TCI_HASTE); return HASTE;
}
class CBaseIntelligentPointer { public: CBaseObject* GetPItem() const; void* Vtable; CThing* Thing; };
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return (CBaseObject*)Thing; }                   // 0x00A01B50
class CMainGameComponent { protected: static long ConstantFPS; };
long CMainGameComponent::ConstantFPS = 30;

class CSoundPair { public: long FirstSound, LastSound; };
class CSoundInit { public: CSoundInit(); unsigned char Data[0x20]; };
CSoundInit::CSoundInit() { memset(Data, 0x5a, sizeof Data); }
class CTCSoundPlayer { public: unsigned long PlayAttachedSample(const CSoundPair& pair, const CSoundInit& init, bool a, bool b, bool c); };
static CTCSoundPlayer g_sound; static const CSoundPair* g_soundPair;
unsigned long CTCSoundPlayer::PlayAttachedSample(const CSoundPair& pair, const CSoundInit& init, bool a, bool b, bool c)   // 0x0066B280
{
    Log(this == &g_sound && init.Data[0] == 0x5a && init.Data[31] == 0x5a && a && !b && !c ? "sound " : "sound? "); g_soundPair = &pair;
    return 1000 + pair.FirstSound;
}

class CTCEntityEvents;
namespace NEntityEvents {
enum EEventType { EVENT_NONE, EVENT_CUT_SCENE_ANIM = 77 };
class CEventBase { public:
    virtual ~CEventBase() { }
    virtual EEventType GetType() const = 0;
    virtual void OnAdd(const CTCEntityEvents& events);
    virtual long GetLifeTime() const;
    virtual bool IsReadyToDie() const;
    long WorldFrame;
};
void CEventBase::OnAdd(const CTCEntityEvents&) { }
long CEventBase::GetLifeTime() const { return 0; }
bool CEventBase::IsReadyToDie() const { return false; }
class CEventCutSceneAnimEvent : public CEventBase { public:
    virtual EEventType GetType() const;
    CCharString EventName;
};
EEventType CEventCutSceneAnimEvent::GetType() const { return EVENT_CUT_SCENE_ANIM; }
}
class CTCEntityEvents { public: void AddEvent(NEntityEvents::CEventBase* event); };
static CTCEntityEvents g_events; static int g_eventCount; static const char* g_eventNames[4];
void CTCEntityEvents::AddEvent(NEntityEvents::CEventBase* event)       // 0x008113C0
{
    Log("event ");
    if (this == &g_events && event->GetType() == NEntityEvents::EVENT_CUT_SCENE_ANIM && event->WorldFrame == 0 && g_eventCount < 4)
        g_eventNames[g_eventCount++] = ((NEntityEvents::CEventCutSceneAnimEvent*)event)->EventName.Text;
    delete event;
}

struct SCutSceneNode { std::_Rb_tree_node_base Base; long Frame; const char* Name; };   // Name +0x14 is the CCharString
static SCutSceneNode g_header, g_scene[3]; static void* g_freed[8]; static int g_freeCount; static bool g_watch = false;
extern "C" void __cdecl free(void* p) { if (g_watch && p >= (void*)g_scene && p < (void*)(g_scene + 3) && g_freeCount < 8) g_freed[g_freeCount++] = p; }   // nothing is released
// the tree of the test is a chain through the right links: unlinking its leftmost node
template <> std::_Rb_tree_node_base* std::_Rb_global<bool>::_Rebalance_for_erase(std::_Rb_tree_node_base* z, std::_Rb_tree_node_base*& root, std::_Rb_tree_node_base*& leftmost, std::_Rb_tree_node_base*& rightmost)
{
    if (z != leftmost || &root != &g_header.Base._M_parent || &leftmost != &g_header.Base._M_left || &rightmost != &g_header.Base._M_right) Log("links? ");
    root = leftmost = z->_M_right ? z->_M_right : &g_header.Base; if (rightmost == z) rightmost = &g_header.Base;
    return z;
}

#define V(n) virtual void n() { Log("slot? "); }
class CCreatureActionBase { public:
    V(v00) V(v04) V(v08)
    virtual void PerformAction() { Log("perform "); }                  // +0x0c
    virtual void Finish() { Log("finish "); }                          // +0x10
    V(v14)
    virtual long GetAnimationLength() { return AnimLength; }           // +0x18
    V(v1c) V(v20) V(v24) V(v28) V(v2c) V(v30) V(v34) V(v38) V(v3c) V(v40) V(v44) V(v48) V(v4c) V(v50) V(v54) V(v58) V(v5c) V(v60)
    virtual void SetProgress(float progress) { Progress = progress; }  // +0x64
    V(v68) V(v6c) V(v70) V(v74) V(v78) V(v7c) V(v80) V(v84) V(v88) V(v8c) V(v90) V(v94) V(v98) V(v9c) V(va0) V(va4) V(va8) V(vac) V(vb0) V(vb4) V(vb8)
    V(vbc) V(vc0) V(vc4) V(vc8) V(vcc) V(vd0)
    virtual void UpdateAnimation() { Log("anim "); }                   // +0xd4
    V(vd8) V(vdc) V(ve0) V(ve4) V(ve8) V(vec) V(vf0) V(vf4) V(vf8)
    virtual float GetSpeedScale() { return SpeedScale; }               // +0xfc
    void Run() { g_watch = true; CCreatureActionBase::FrameUpdate(); g_watch = false; }

    unsigned char _pad04[4];
    CBaseIntelligentPointer PCreature;                                 // +0x08
    long TotalTime, ActionTime, AnimDelayTime, FramesRunning;          // +0x10
    unsigned char _pad20[0x34 - 0x20];
    CSoundPair Sounds; unsigned long PlayingSoundID;                   // +0x34
    float RunningTimeSeconds, LastRunningTimeSeconds;                  // +0x40
    long StartFrame, PauseFrame, PauseTimer;                           // +0x48
    unsigned char _pad54[0x60 - 0x54];
    bool AddedActionAnim, Finished, PerformedAction, Initialised;      // +0x60
    unsigned char _pad64[0x74 - 0x64];
    long* PAnimEntry;                                                  // +0x74
    unsigned char _pad78[0x84 - 0x78];
    TEvent* EventsFirst; TEvent* EventsLast; TEvent* EventsEnd;        // +0x84
    SCutSceneNode* SceneHeader; unsigned long SceneCount;              // +0x90
    float Progress, SpeedScale; long AnimLength;                       // the test's own
protected:
    void UpdateActionMovement();
    virtual void FrameUpdate();                                        // the row
};
void CCreatureActionBase::UpdateActionMovement() { Log("move "); }     // 0x00692AA0
static int g_deleted;
static void __fastcall DeleteEvent(void* data) { ++g_deleted; ((NCreatureAction::CActionEventBase*)data)->ActivationFrame = -99; }

static CThing g_thing; static TEntry g_entries[5] = { TEntry((ETCInterfaceType)1, 0), TEntry(TCI_SOUND, (CTCBase*)&g_sound), TEntry(TCI_ENTITY_EVENTS, (CTCBase*)&g_events), TEntry(TCI_HASTE, HASTE), TEntry((ETCInterfaceType)0xa0, 0) };
static CCreatureActionBase a;
static void Init()
{
    memset(&g_thing, 0, sizeof g_thing); g_thing.Interfaces.First = g_entries; g_thing.Interfaces.Last = g_entries + 5;
    memset((char*)&a + 4, 0, sizeof a - 4);
    a.PCreature.Thing = &g_thing; a.TotalTime = 128; a.ActionTime = -1; a.Sounds.FirstSound = 7; a.Sounds.LastSound = 9;
    a.PauseFrame = -1; a.PauseTimer = -5; a.SpeedScale = 1.0f; a.AnimLength = 1000; a.Progress = -1.0f;
    memset(&g_header, 0, sizeof g_header); g_header.Base._M_left = g_header.Base._M_right = &g_header.Base; a.SceneHeader = &g_header;
    g_log[0] = 0; g_addFailures = 0; g_hasteUpdates = 0; g_paused = 0; g_multiplier = -1.0f; g_eventCount = 0; g_freeCount = 0; g_strings = 0; g_removeCopies = 0; g_deleted = 0;
}
static void Scenes(int n, long f0, long f1, long f2)
{
    static const char* const names[3] = { "CS_A", "CS_B", "CS_C" }; long f[3]; f[0] = f0; f[1] = f1; f[2] = f2;
    for (int i = 0; i < n; ++i) { memset(&g_scene[i], 0, sizeof g_scene[i]); g_scene[i].Frame = f[i]; g_scene[i].Name = names[i]; g_scene[i].Base._M_right = i + 1 < n ? &g_scene[i + 1].Base : 0; }
    g_header.Base._M_parent = g_header.Base._M_left = &g_scene[0].Base; g_header.Base._M_right = &g_scene[n - 1].Base; a.SceneCount = n; g_strings = n;
}

int main()
{
    // progress, frame count from the running time, dispatch at the OLD frame, the finished events leave the vector and the others keep their order
    Init();
    NCreatureAction::CActionEventBase ev[5]; static SInfo info[5]; TEvent events[5]; int i;
    for (i = 0; i < 5; ++i) { ev[i].Finished = false; ev[i].ActivationFrame = 50; info[i].RefCount = 1; info[i].DeleteFunc = DeleteEvent; info[i].Data = &ev[i]; events[i].Data = &ev[i]; events[i].Info = &info[i]; }
    ev[1].ActivationFrame = 2; ev[3].ActivationFrame = 1; ++info[3].RefCount;       // events 1 and 3 are due; event 3 has a second owner
    a.EventsFirst = events; a.EventsLast = a.EventsEnd = events + 5; a.FramesRunning = 2; a.RunningTimeSeconds = 1.0f;
    a.Run();
    CHECK(g_dispatchFrame == 2 && g_dispatchAction == &a);
    CHECK(a.Progress == 0.0078125f && a.LastRunningTimeSeconds == 1.0f && a.FramesRunning == 30 && a.PauseTimer == -6);
    CHECK(a.EventsFirst == events && a.EventsLast == events + 3 && a.EventsEnd == events + 5);
    CHECK(events[0].Data == &ev[0] && events[1].Data == &ev[2] && events[2].Data == &ev[4]);
    CHECK(g_deleted == 1 && ev[1].ActivationFrame == -99 && info[3].RefCount == 1 && info[0].RefCount == 1 && info[2].RefCount == 1 && info[4].RefCount == 1);
    CHECK(events[3].Info == 0 && events[3].Data == 0 && events[4].Info == 0 && events[4].Data == 0 && g_removeCopies == 1);
    CHECK(strcmp(g_log, "anim ") == 0);
    a.FramesRunning = 0; a.Run();                                                   // none is due: the vector stays, nothing is copied
    CHECK(a.EventsLast == events + 3 && g_removeCopies == 1 && g_deleted == 1 && events[2].Data == &ev[4]);

    // no time and no length: progress 0. The end of the action finishes once and leaves before the frame count is set
    Init(); a.TotalTime = 0; a.RunningTimeSeconds = 0.0f; a.FramesRunning = 5; a.PauseTimer = 3; a.Run();
    CHECK(a.Progress == 0.0f && a.Finished && a.FramesRunning == 5 && a.PauseTimer == 3 && strcmp(g_log, "anim finish ") == 0);
    a.Run();
    CHECK(strcmp(g_log, "anim finish anim ") == 0 && a.FramesRunning == 0 && a.PauseTimer == 2);
    Init(); a.TotalTime = 0; a.RunningTimeSeconds = 1.0f; a.Run(); CHECK(a.Progress > 1.0e30f && a.Finished);   // a time without a length still divides
    Init(); a.TotalTime = -1; a.FramesRunning = 5; a.RunningTimeSeconds = 2.0f; a.Run();   // a negative length never ends
    CHECK(!a.Finished && a.Progress == -2.0f && a.FramesRunning == 60);

    // the animation's end (counted from StartFrame) moves the creature, not when the action is finished
    Init(); a.AnimLength = 10; a.StartFrame = 4; a.FramesRunning = 14; a.Run(); CHECK(strcmp(g_log, "anim move ") == 0);
    Init(); a.AnimLength = 10; a.StartFrame = 4; a.FramesRunning = 13; a.Run(); CHECK(strcmp(g_log, "anim ") == 0);
    Init(); a.AnimLength = 0; a.Finished = true; a.Run(); CHECK(strcmp(g_log, "anim ") == 0);

    // the pause frame: the haste component is added until the creature has it, then this action holds it at speed 0; the timer lets it go
    Init(); a.PauseFrame = 30; a.RunningTimeSeconds = 1.0f; a.SpeedScale = 0.25f; g_addFailures = 2; a.Run();
    CHECK(strcmp(g_log, "anim add add add pause ") == 0 && g_strings == 0);
    CHECK(a.PauseFrame == -1 && a.PauseTimer == 3 && g_paused == &a && g_multiplier == 0.0f && g_hasteUpdates == 1);
    a.Run(); a.Run(); a.Run(); CHECK(a.PauseTimer == 0 && g_paused == &a && g_hasteUpdates == 1);
    a.Run(); CHECK(a.PauseTimer == -1 && g_paused == 0 && g_hasteUpdates == 2);
    a.PauseFrame = 30; g_log[0] = 0; a.Run(); CHECK(strcmp(g_log, "anim pause ") == 0 && g_paused == &a);
    Init(); a.PauseTimer = 0; a.Run(); CHECK(a.PauseTimer == -1 && g_hasteUpdates == 0 && strcmp(g_log, "anim ") == 0);   // no haste component

    // the action's frame: performed once, with the sound when the creature has a player
    Init(); SetPresent(g_thing, TCI_SOUND); a.ActionTime = 15; a.RunningTimeSeconds = 0.5f; a.Run();
    CHECK(strcmp(g_log, "anim perform sound ") == 0 && a.PerformedAction && a.PlayingSoundID == 1007 && g_soundPair == &a.Sounds);
    a.Run(); CHECK(strcmp(g_log, "anim perform sound anim ") == 0);
    Init(); a.ActionTime = 15; a.RunningTimeSeconds = 0.5f; a.Run(); CHECK(strcmp(g_log, "anim perform ") == 0 && a.PlayingSoundID == 0);
    Init(); a.ActionTime = 16; a.RunningTimeSeconds = 0.5f; a.Run(); CHECK(strcmp(g_log, "anim ") == 0 && !a.PerformedAction);
    long entry = 1;
    Init(); a.ActionTime = 15; a.RunningTimeSeconds = 0.5f; a.PAnimEntry = &entry; a.Run(); CHECK(strcmp(g_log, "anim ") == 0);   // waits for its animation
    a.AddedActionAnim = true; a.Run(); CHECK(strcmp(g_log, "anim anim perform ") == 0);
    entry = 0; a.AddedActionAnim = false; a.PerformedAction = false; g_log[0] = 0; a.Run(); CHECK(strcmp(g_log, "anim perform ") == 0);

    // cut-scene events: the due ones go to the entity events with their names and leave the tree
    Init(); SetPresent(g_thing, TCI_ENTITY_EVENTS); Scenes(3, 5, 15, 16); a.RunningTimeSeconds = 0.5f; a.Run();
    CHECK(strcmp(g_log, "anim event event ") == 0 && g_eventCount == 2 && strcmp(g_eventNames[0], "CS_A") == 0 && strcmp(g_eventNames[1], "CS_B") == 0);
    CHECK(a.SceneCount == 1 && g_header.Base._M_left == &g_scene[2].Base && g_freeCount == 2 && g_freed[0] == &g_scene[0] && g_freed[1] == &g_scene[1] && g_strings == 1);
    Init(); Scenes(1, 5, 0, 0); a.RunningTimeSeconds = 1.0f; a.Run();               // no component: the event is only removed
    CHECK(a.SceneCount == 0 && g_eventCount == 0 && g_freeCount == 1 && g_strings == 0 && strcmp(g_log, "anim ") == 0);

    // the frame count ends at TotalTime
    Init(); a.TotalTime = 20; a.RunningTimeSeconds = 2.0f; a.Run(); CHECK(a.FramesRunning == 20 && !a.Finished);
    puts("00694020_TEST PASS");
    return 0;
}
