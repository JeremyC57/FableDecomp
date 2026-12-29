// Behaviour test for 0x007DF770 CTCWallMountEffects::FrameUpdate(), linked with the row's object: while the component waits for an answer, the latest yes or no message is
// asked for. Yes to the first question runs the effect, yes to the second one gives the living creature its action; no to the first question asks the second one, no to the
// second one ends the waiting. Every message that was answered is removed. The world, the messages, the pointers and the subtitle stand here.
#include <cstdio>
#include <cstring>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
static const void* g_alive[64]; static int g_nalive = 0;         // the objects on the stack that are constructed and not yet destroyed
static void Born(const void* p) { CHECK(g_nalive < 64); g_alive[g_nalive++] = p; }
static void Dead(const void* p) { int i = g_nalive; while (i > 0 && g_alive[i - 1] != p) --i; CHECK(i > 0); if (i > 0) g_alive[i - 1] = g_alive[--g_nalive]; }
class CCharString { public: const char* Text; CCharString(const char* text, long length); ~CCharString(); };
CCharString::CCharString(const char* text, long length) : Text(text) { Born(this); CHECK(length == -1); }
CCharString::~CCharString() { Dead(this); }
class CBaseObject; class CThing; class CWorld; class CFontBank; class CMessageEvent;
class CBaseIntelligentPointer {
public:
    CBaseIntelligentPointer(); virtual ~CBaseIntelligentPointer();
    void SetPItem(CBaseObject* item); CBaseObject* GetPItem() const;
    CBaseObject* Item;
};
static void* g_baseTable = 0;                                   // the class table while the constructor of the base runs
CBaseIntelligentPointer::CBaseIntelligentPointer() : Item((CBaseObject*)-1) { Born(this); g_baseTable = *(void**)this; }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { Dead(this); }
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { CHECK(*(void**)this != g_baseTable); Item = item; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return Item; }
class CThingCreatureBase; class CCreatureActionBase;
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer { public: CIntelligentPointer(); virtual ~CIntelligentPointer(); };
template <class T> CIntelligentPointer<T>::CIntelligentPointer() { }
template <class T> CIntelligentPointer<T>::~CIntelligentPointer() { }
template class CIntelligentPointer<CThingCreatureBase>;          // its deleting destructor stands in the class table that the row writes
static const void* g_order[16]; static int g_steps = 0; static void Step(const void* p) { if (g_steps < 16) g_order[g_steps] = p; ++g_steps; }
class CCreatureActionBase { public: virtual ~CCreatureActionBase(); };
CCreatureActionBase::~CCreatureActionBase() { Step("base destroyed"); }
static const void *g_creature = 0, *g_object = 0, *g_made = 0, *g_given = 0, *g_taker = 0;
class CCreatureAction_UseWallMount { public: CCreatureAction_UseWallMount(CThingCreatureBase& creature, CThing& object); long Words[0xB0 / 4]; };
CCreatureAction_UseWallMount::CCreatureAction_UseWallMount(CThingCreatureBase& creature, CThing& object)
{
    g_creature = &creature; g_object = &object; g_made = this; Born((char*)this + 0xA8);                                 // PObjectToUse at +0xA8 is one more pointer
    for (int i = 0; i < 0xB0 / 4; ++i) Words[i] = 0;
}
class CThingCreatureBase { public: bool SetCurrentAction(const CCreatureActionBase& action); unsigned char Bytes[0x94]; };
bool CThingCreatureBase::SetCurrentAction(const CCreatureActionBase& action) { g_given = &action; g_taker = this; Step("given"); return true; }
class CMessageEventFilter_IsOfType { public: long Type; };
class CMessageEventManager {
public:
    template <class F> const CMessageEvent* FindMostRecentMessage(const F& filter) const;
    void RemoveMessage(const CMessageEvent* message);
};
static long g_message[0x58 / 4]; static bool g_there = false; static int g_finds = 0, g_removes = 0; static long g_messages[1];
template <class F> const CMessageEvent* CMessageEventManager::FindMostRecentMessage(const F& filter) const
{
    ++g_finds; CHECK((void*)this == g_messages && filter.Type == 0x10); return g_there ? (const CMessageEvent*)g_message : 0;
}
template const CMessageEvent* CMessageEventManager::FindMostRecentMessage<CMessageEventFilter_IsOfType>(const CMessageEventFilter_IsOfType&) const;
void CMessageEventManager::RemoveMessage(const CMessageEvent* message) { ++g_removes; CHECK((void*)this == g_messages && (void*)message == g_message); Step("removed"); }
static long g_world[0x64 / 4]; static long g_self[7];
class CTCBase { protected: CWorld& GetWorld() const; };
CWorld& CTCBase::GetWorld() const { CHECK((void*)this == g_self); return *(CWorld*)g_world; }
class CTCWallMountEffects { public: void Update() { FrameUpdate(); } virtual void FrameUpdate(); private: void DoEffect(); };
static int g_effects = 0;
void CTCWallMountEffects::DoEffect() { ++g_effects; CHECK((void*)this == g_self); Step("effect"); }
class CMainGameComponent { protected: static CMainGameComponent* PMainGameComponent; friend void Setup(); };
CMainGameComponent* CMainGameComponent::PMainGameComponent = 0;
template <class T> class CCountedPointer { public: T* Data; void* Info; };
class CPlayerGui;
template <class T> class CTBaseSingletonNoDefaultAlloc { static CCountedPointer<T> PClass; friend void Setup(); };
template <class T> CCountedPointer<T> CTBaseSingletonNoDefaultAlloc<T>::PClass;
static char g_component[0x16150], g_gui[0x40], g_font[1]; static int g_texts = 0;
void Setup()
{
    CMainGameComponent::PMainGameComponent = (CMainGameComponent*)g_component; *(void**)(g_component + 0x1614C) = g_font;
    CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass.Data = (CPlayerGui*)g_gui;
    g_world[0x60 / 4] = (long)g_messages;
}
class CSubtitleRenderer { public: void SetText(const CFontBank& font, const CCharString& text, const CCharString& b, const CCharString& yes, const CCharString& no, unsigned long lines, float time, bool x, bool y); };
void CSubtitleRenderer::SetText(const CFontBank& font, const CCharString& text, const CCharString& b, const CCharString& yes, const CCharString& no, unsigned long lines, float time, bool x, bool y)
{
    ++g_texts; Step("text"); CHECK((void*)this == g_gui + 0x18 && (void*)&font == g_font && lines == 4 && time == 0.0f && !x && y);
    CHECK(std::strcmp(text.Text, "Do you want to take the item?") == 0 && *b.Text == 0 && std::strcmp(yes.Text, "Yes") == 0 && std::strcmp(no.Text, "No") == 0);
}
static CThingCreatureBase g_hero; static long g_mount[1];
static void* g_table[23];                                        // the component is a CTCBase of its own table; slot 9 is not asked for here
static void Run(long waiting, bool creature, bool dead, bool message, long answer)
{
    g_self[0] = (long)g_table; g_self[1] = (long)g_mount; g_self[2] = 22; g_self[3] = 33; g_self[4] = waiting; g_self[5] = 55; g_self[6] = creature ? (long)&g_hero : 0;
    std::memset(g_hero.Bytes, 0xFE, sizeof(g_hero.Bytes)); if (dead) g_hero.Bytes[0x91] = 1;
    g_there = message; g_message[0x3C / 4] = answer; g_steps = g_finds = g_removes = g_effects = g_texts = 0; g_creature = g_object = g_made = g_given = g_taker = 0;
    ((CTCWallMountEffects*)g_self)->CTCWallMountEffects::FrameUpdate();
    CHECK(g_nalive == 0 && g_self[0] == (long)g_table && g_self[1] == (long)g_mount && g_self[2] == 22 && g_self[3] == 33 && g_self[5] == 55);
}
static bool Is(int step, const char* what) { return step < g_steps && std::strcmp((const char*)g_order[step], what) == 0; }
int main()
{
    Setup(); CHECK(sizeof(g_hero) == 0x94);
    Run(0, true, false, true, 1);                                    // it does not wait: nothing is asked
    CHECK(g_finds == 0 && g_steps == 0 && g_self[4] == 0 && g_self[6] == (long)&g_hero);
    Run(1, true, false, false, 1);                                   // no answer yet
    CHECK(g_finds == 1 && g_steps == 0 && g_self[4] == 1 && g_self[6] == (long)&g_hero);
    Run(1, true, false, true, 1);                                    // yes, run the effect
    CHECK(g_finds == 1 && g_steps == 2 && Is(0, "effect") && Is(1, "removed") && g_self[4] == 0 && g_self[6] == 0);
    Run(2, true, false, true, 1);                                    // yes, take the item: the living creature gets the action
    CHECK(g_steps == 3 && Is(0, "given") && Is(1, "base destroyed") && Is(2, "removed") && g_self[4] == 0 && g_self[6] == 0);
    CHECK(g_creature == &g_hero && g_object == g_mount && g_taker == &g_hero && g_given == g_made);
    Run(2, true, true, true, 1);                                     // the creature is dead
    CHECK(g_steps == 1 && Is(0, "removed") && g_made == 0 && g_self[4] == 0 && g_self[6] == 0);
    Run(2, false, false, true, 1);                                   // there is no creature
    CHECK(g_steps == 1 && Is(0, "removed") && g_made == 0 && g_self[4] == 0 && g_self[6] == 0);
    Run(1, true, false, true, 0);                                    // no to the effect: the second question
    CHECK(g_steps == 2 && Is(0, "text") && Is(1, "removed") && g_self[4] == 2 && g_self[6] == (long)&g_hero);
    Run(2, true, false, true, 0);                                    // no to the second one
    CHECK(g_steps == 1 && Is(0, "removed") && g_texts == 0 && g_made == 0 && g_self[4] == 0 && g_self[6] == 0);
    Run(3, true, false, true, 1);                                    // another state: only the end of the waiting
    CHECK(g_steps == 1 && Is(0, "removed") && g_effects == 0 && g_made == 0 && g_self[4] == 0 && g_self[6] == 0);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("007df770_TEST PASS\n");
    return 0;
}
