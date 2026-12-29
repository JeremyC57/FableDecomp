// Behaviour test for 0x007DF380 CCreatureAction_UseWallMount::~CCreatureAction_UseWallMount(), linked with the row's object: the destructor of the
// pointer at +0xA8, then the one of the base class, each once. The row's object holds CTCWallMountEffects::FrameUpdate too; what that function calls stands here.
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
static const void* g_pointer = 0; static void Step(const char* what);
class CBaseIntelligentPointer {
public:
    CBaseIntelligentPointer(); virtual ~CBaseIntelligentPointer();
    void SetPItem(CBaseObject* item); CBaseObject* GetPItem() const;
    CBaseObject* Item;
};
static void* g_baseTable = 0;                                   // the class table while the constructor of the base runs
CBaseIntelligentPointer::CBaseIntelligentPointer() : Item((CBaseObject*)-1) { Born(this); g_baseTable = *(void**)this; }
CBaseIntelligentPointer::~CBaseIntelligentPointer() { g_pointer = this; Step("pointer destroyed"); }
void CBaseIntelligentPointer::SetPItem(CBaseObject* item) { CHECK(*(void**)this != g_baseTable); Item = item; }
CBaseObject* CBaseIntelligentPointer::GetPItem() const { return Item; }
class CThingCreatureBase; class CCreatureActionBase;
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer { public: CIntelligentPointer(); virtual ~CIntelligentPointer(); };
template <class T> CIntelligentPointer<T>::CIntelligentPointer() { }
template <class T> CIntelligentPointer<T>::~CIntelligentPointer() { }
template class CIntelligentPointer<CThingCreatureBase>;          // its deleting destructor stands in the class table that the row writes
static const void* g_order[16]; static int g_steps = 0; static void Step(const char* p) { if (g_steps < 16) g_order[g_steps] = p; ++g_steps; }
static const void* g_base = 0;
class CCreatureActionBase { public: virtual ~CCreatureActionBase(); };
CCreatureActionBase::~CCreatureActionBase() { g_base = this; Step("base destroyed"); }
static const void *g_creature = 0, *g_object = 0, *g_made = 0, *g_given = 0, *g_taker = 0;
class CCreatureAction_UseWallMount { public: virtual ~CCreatureAction_UseWallMount(); CCreatureAction_UseWallMount(CThingCreatureBase& creature, CThing& object); long Words[0xAC / 4]; };
CCreatureAction_UseWallMount::CCreatureAction_UseWallMount(CThingCreatureBase& creature, CThing& object)
{
    g_creature = &creature; g_object = &object; g_made = this; Born((char*)this + 0xA8);                                 // PObjectToUse at +0xA8 is one more pointer
    for (int i = 0; i < 0xAC / 4; ++i) Words[i] = 0;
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
int main()
{
    long block[0xC0 / 4];
    Setup();
    for (int i = 0; i < 0xC0 / 4; ++i) block[i] = 1000 + i;
    CCreatureAction_UseWallMount* action = (CCreatureAction_UseWallMount*)(block + 1);
    action->CCreatureAction_UseWallMount::~CCreatureAction_UseWallMount();
    CHECK(g_steps == 2 && std::strcmp((const char*)g_order[0], "pointer destroyed") == 0 && std::strcmp((const char*)g_order[1], "base destroyed") == 0);
    CHECK(g_pointer == block + 1 + 0xA8 / 4 && g_base == action);
    for (int k = 0; k < 0xC0 / 4; ++k) if (k != 1 && k != 1 + 0xA8 / 4) CHECK(block[k] == 1000 + k);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("PASS_007df380\n");
    return 0;
}
