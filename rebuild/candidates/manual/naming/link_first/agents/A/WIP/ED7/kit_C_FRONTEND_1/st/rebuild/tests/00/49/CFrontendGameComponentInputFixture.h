// What CFrontendGameComponent::Input 0x004963A0 and the functions of its file call, for the tests that run the object of that file. Every callee writes a line
// into g_log. The component, the input manager and the events are plain memory with the offsets of Fable.exe.
// A test defines ROW, includes this file, and defines static void Test().
#include <stdio.h>
#include <string.h>
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CINPUTEVENT_ACCESSORS
#define FABLE_RETAIL_CINPUTMANAGER_EVENTSCANEND
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CFRONTENDGAMECOMPONENT_SETQUIT
#define FABLE_RETAIL_CFRONTENDGAMECOMPONENT_GETPROFILENAMES
#define FABLE_RETAIL_CFRONTENDGAMECOMPONENT_GETSAVENAMES
#define FABLE_RETAIL_CFRONTENDGAMECOMPONENT_CTOR_DTOR
#define FABLE_RETAIL_CFRONTENDGAMECOMPONENT_CHANGESELECTION
#define FABLE_RETAIL_CFRONTENDGAMECOMPONENT_INPUT
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C2DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CTexture.h"
#include "engine/CGameComponent.h"
#include "engine/CInputEvent.h"
#include "engine/CInputEventScanInfo.h"
#include "engine/CInputManager.h"
#include "engine/CFrontendGameComponent.h"

static int g_bad;
#define CHECK(c) do { if (!(c)) { ++g_bad; if (g_bad < 9) printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
static char g_log[4096];
static void Log(const char* what, long value) { size_t n = strlen(g_log); if (n < sizeof g_log - 40) sprintf(g_log + n, "%s%ld ", what, value); }
static unsigned g_seed = 7; static long Random(long n) { g_seed = g_seed * 1103515245u + 12345u; return (long)(g_seed >> 16 & 0x7fff) % n; }

// the component
enum { SIZE = 0x1e60, CREATE_GAME = 0x10, JOYSTICK = 0x14, CREATE_EDITOR = 0x18, CREATE_RELEASE = 0x19, MODE = 0x1c, TEXT = 0x168, TEXT_POS = 0x1e8,
       PROFILES = 0x1e0c, PROFILES_OFFSET = 0x1e18, SAVES = 0x1e1c, SAVES_OFFSET = 0x1e28, WORLDS = 0x1e30, WORLDS_OFFSET = 0x1e3c, WORLD_TO_LOAD = 0x1e40, HIGHLIGHT = 0x1e44 };
typedef char SizeIsRight[sizeof(CFrontendGameComponent) == SIZE ? 1 : -1];
static double g_raw[SIZE / 8]; static char* const g_c = (char*)g_raw; static char g_names[64][4];
static long& At(char* c, int offset) { return *(long*)(c + offset); }
static void List(char* c, int offset, long count) { *(void**)(c + offset) = g_names; *(void**)(c + offset + 4) = g_names + count; *(void**)(c + offset + 8) = g_names + 64; }
static void __fastcall OnSetQuit(void* self) { CHECK(self == g_c); Log("quit", 0); }
static void __fastcall OnWrongSlot(void*) { Log("WRONGSLOT", 0); }
typedef void (__fastcall* Slot)(void*);
static Slot g_componentTable[8] = { OnWrongSlot, OnWrongSlot, OnWrongSlot, OnWrongSlot, OnSetQuit, OnWrongSlot, OnWrongSlot, OnWrongSlot };      // slot 4, as in 0x01238768

// private functions of the object under test
extern "C" void __fastcall RunInput(void* self); extern "C" void __fastcall RunClearString(void* self); extern "C" void __fastcall RunSetMode(void* self, int, long mode);
extern "C" long __fastcall MaxProfile(const void* self); extern "C" long __fastcall MaxWorld(const void* self); extern "C" long __fastcall MaxSave(const void* self);
#pragma comment(linker, "/alternatename:@RunInput@4=?Input@CFrontendGameComponent@@AAEXXZ")
#pragma comment(linker, "/alternatename:@RunClearString@4=?ClearString@CFrontendGameComponent@@AAEXXZ")
#pragma comment(linker, "/alternatename:@RunSetMode@12=?SetMode@CFrontendGameComponent@@AAEXW4EGameMode@@@Z")
#pragma comment(linker, "/alternatename:@MaxProfile@4=?GetMaxVisibleProfileNumber@CFrontendGameComponent@@ABEJXZ")
#pragma comment(linker, "/alternatename:@MaxWorld@4=?GetMaxVisibleWorldNumber@CFrontendGameComponent@@ABEJXZ")
#pragma comment(linker, "/alternatename:@MaxSave@4=?GetMaxVisibleSaveNumber@CFrontendGameComponent@@ABEJXZ")

// the callees of the component
static bool g_mayMove;
#define OWN() CHECK((char*)this == g_c)
bool CFrontendGameComponent::ChangeSelection(NGameComponentHelpers::ECursorMovement movement) { OWN(); Log("move", movement); return g_mayMove; }
void CFrontendGameComponent::ShowMoreProfiles() { OWN(); Log("moreprofiles", 0); }
void CFrontendGameComponent::ShowMoreWorlds() { OWN(); Log("moreworlds", 0); }
void CFrontendGameComponent::ShowMoreSaves() { OWN(); Log("moresaves", 0); }
void CFrontendGameComponent::ChooseProfileNumber(long number) { OWN(); Log("profile", number); }
void CFrontendGameComponent::ChooseWorldNumber(long number) { OWN(); Log("world", number); }
void CFrontendGameComponent::ChooseSaveNumber(long number) { OWN(); Log("save", number); }
void CFrontendGameComponent::GetWorldNames() { OWN(); Log("worldnames", 0); }
void __fastcall CFrontendGameComponent::GetSaveNames(std::vector<CWideString>& names) { Log("savenames", (char*)&names - g_c); }
void __fastcall CFrontendGameComponent::GetProfileNames(std::vector<CWideString>& names) { Log("profilenames", (char*)&names - g_c); }
const CWideString& CWideString::operator=(const unsigned short* text) { Log("text", (char*)this - g_c); Log("first", text[0]); return *this; }

// the events: where Fable.exe keeps type and device; key, button and position stand in the 32 data bytes
struct SEvent { long key, button; float x, y; char data[16]; long deviceType, device, type; float current, start; };
typedef char EventSizeIsRight[sizeof(SEvent) == sizeof(CInputEvent) ? 1 : -1];
static int g_eventsAlive; static SEvent g_events[8]; static int g_eventCount, g_next;
#define EVENT() ((const SEvent*)this)
CInputEvent::CInputEvent() { ++g_eventsAlive; memset(this, 0x77, sizeof *this); }
CInputEvent::~CInputEvent() { --g_eventsAlive; }
EInputEventType CInputEvent::GetType() const { return (EInputEventType)EVENT()->type; }
EInputKey CInputEvent::GetKey() const { return (EInputKey)EVENT()->key; }
long CInputEvent::GetDeviceNumber() const { return EVENT()->device; }
long CInputEvent::GetJoystickButton() const { return EVENT()->button; }
C2DVector CInputEvent::GetJoystickPosition() const { return C2DVector(EVENT()->x, EVENT()->y); }

// the manager
static void* g_manager[64]; static CInputEventScanInfo* g_scan;
static void __fastcall OnUpdate(void* self) { CHECK(self == g_manager); Log("update", 0); }
static Slot g_managerTable[4] = { OnWrongSlot, OnWrongSlot, OnUpdate, OnWrongSlot };
CInputManager* GPInputManager; long g_KeyToNumber[256];
static bool Give(CInputEvent& event) { if (g_next >= g_eventCount) return false; memcpy(&event, &g_events[g_next++], sizeof(SEvent)); return true; }
bool CInputManager::EventScanStart(CInputEventScanInfo& info, CInputEvent& event) const { CHECK((void*)this == g_manager && !info.Started); g_scan = &info; Log("start", 0); return Give(event); }
bool CInputManager::EventScanNext(CInputEventScanInfo& info, CInputEvent& event) const { CHECK((void*)this == g_manager && &info == g_scan); Log("next", 0); return Give(event); }
void CInputManager::EventScanEnd(CInputEventScanInfo& info) const { CHECK((void*)this == g_manager && &info == g_scan); Log("end", 0); }

static void Clear()
{
    memset(g_c, 0x5a, SIZE); *(void**)g_c = g_componentTable; g_manager[0] = g_managerTable; GPInputManager = (CInputManager*)g_manager; g_log[0] = 0; g_next = g_eventCount = 0; g_eventsAlive = 0;
    List(g_c, PROFILES, Random(20)); List(g_c, SAVES, Random(20)); List(g_c, WORLDS, Random(20)); At(g_c, PROFILES_OFFSET) = Random(12); At(g_c, SAVES_OFFSET) = Random(12); At(g_c, WORLDS_OFFSET) = Random(12);
}
// how many names fit: at most 8; a scroll offset behind the end counts as many
static long Fits(const char* c, int list, int offset) { long n = (*(char**)(c + list + 4) - *(char**)(c + list)) / 4 - *(long*)(c + offset); return n < 0 || n > 8 ? 8 : n; }
// what SetMode does, written down a second time
static void RefSetMode(char* c, long mode)
{
    At(c, MODE) = mode; At(c, HIGHLIGHT) = 1; for (int i = 0; i < 0x84; ++i) c[TEXT + i] = 0;
    switch (mode) {
    case 10: Log("worldnames", 0); break;
    case 11: Log("savenames", SAVES); Log("text", WORLD_TO_LOAD); Log("first", 0); At(c, SAVES_OFFSET) = 0; break;
    case 12: Log("profilenames", PROFILES); At(c, PROFILES_OFFSET) = 0; break;
    }
}
static char g_want[SIZE], g_wantLog[sizeof g_log];
static void Compare() { CHECK(memcmp(g_want, g_c, SIZE) == 0); CHECK(strcmp(g_wantLog, g_log) == 0); if (strcmp(g_wantLog, g_log) && g_bad < 9) printf("  got  %s\n  want %s\n", g_log, g_wantLog); CHECK(!g_eventsAlive); }

static void Test();
int main()
{
    Test(); if (g_bad) { printf("%s FAIL %d\n", ROW, g_bad); return 1; }
    printf("%s\n", PASS); return 0;
}
