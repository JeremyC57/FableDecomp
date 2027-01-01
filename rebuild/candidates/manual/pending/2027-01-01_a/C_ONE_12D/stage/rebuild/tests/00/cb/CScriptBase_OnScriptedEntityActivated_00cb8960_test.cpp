// Behaviour test for 0x00CB8960 CScriptBase::OnScriptedEntityActivated: links the row's object. A script that runs is set going; one that waits is started and loaded; a new entity gets its script from the binding of its name, goes into the sorted map, is counted once and loaded. The entity's counter goes up each time.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:?FastCompare@CCharString@@QBE_NABV1@@Z=@Less@12")
#pragma comment(linker, "/alternatename:?LoadEntityScript@CScriptBase@@IAEX_KAAVCActiveEntityScriptBase@@@Z=@Load@20")
#pragma comment(linker, "/alternatename:?SetFuncAsPaused@CSpawnedFuncBase@@QAEX_N@Z=@Pause@12")
#pragma comment(linker, "/alternatename:@ActivateRow@20=?OnScriptedEntityActivated@CScriptBase@@QAEX_KAAVCScriptThing@@@Z")
#define WANT(x) do { if (!(x)) { ++g_bad; printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
struct Info { long count; void (__fastcall* gone)(void*); void* data; };
struct Started { void** vft; }; struct Script { char pad[0x34]; Started* started; Info* info; unsigned char flags; };
struct Ref { Script* data; Info* info; }; struct Pair { unsigned __int64 key; Ref script; }; struct Map { Pair* first; Pair* last; Pair* room; unsigned char less, dirty, rest[2]; };
struct Binding { void** vft; }; struct Bound { long name; Binding* data; Info* info; }; struct Bounds { Bound* first; Bound* last; Bound* room; unsigned char less, dirty, rest[2]; };
struct Scripts { void* vft; void* threads; Map scripts; Bounds bindings; }; struct Entity { void** vft; long name; };
extern "C" void __fastcall ActivateRow(Scripts* self, int, unsigned __int64 id, Entity* entity);
static Scripts g_s; static Entity g_entity; static char g_log[300]; static Script g_new; static Info g_newinfo; static Bound g_bound[3]; static Binding g_binding[3];
static void Say(const char* what, long n) { sprintf(g_log + strlen(g_log), "%s%ld;", what, n); }
static void __fastcall Gone(void*) { ++g_bad; }
static long* __fastcall Name(Entity* e) { return &e->name; }
static void __fastcall KeepOnUnload(Entity* e, int, bool kill) { WANT(e == &g_entity && !kill); Say("keep", 0); }
static void __fastcall Count(Entity* e) { WANT(e == &g_entity); Say("count", 0); }
static void __fastcall Init(Started*) { Say("init", 0); }
static Ref* __fastcall Create(Binding* b, int, Ref* out, Entity* e, unsigned __int64 id) { WANT(e == &g_entity); Say("create", (long)(b - g_binding)); Say("for", (long)(id >> 32)); g_newinfo.count = 1; out->data = &g_new; out->info = &g_newinfo; return out; }
static void __fastcall NotASlot(void*) { ++g_bad; exit(1); }
extern "C" {
bool __fastcall Less(const long* a, int, const long* b) { return *a < *b; }
void __fastcall Load(Scripts* s, int, unsigned __int64 id, Script* script) { WANT(s == &g_s); Say("load", (long)(id >> 32)); WANT(script != 0 && g_s.scripts.dirty == 0); }
void __fastcall Pause(Script* script, int, bool paused) { WANT(!paused && (script->flags & 1)); Say("go", 0); }
void __fastcall SortAll(Pair* a, Pair* b, unsigned long less) { WANT(a == g_s.scripts.first && b == g_s.scripts.last && (less & 0xff) == 0x5a && g_s.scripts.dirty == 1); for (Pair* p = b - 1; p > a && p->key < p[-1].key; --p) { Pair t = *p; *p = p[-1]; p[-1] = t; } Say("sort", (long)(b - a)); }
}
template<class T> class CCountedPointer;
namespace std { template<class A, class B> struct pair; }
class CActiveEntityScriptBase; template<class K, class V> class CKeyPairCompareLess { public: unsigned char less; };
typedef std::pair<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> > TEntry; typedef CKeyPairCompareLess<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> > TCompare;
namespace std { template<class I, class C> void __fastcall sort(I first, I last, C less); template<> void __fastcall sort(TEntry* first, TEntry* last, TCompare less) { SortAll((Pair*)first, (Pair*)last, less.less); } }
static const char* Run(unsigned __int64 id, long name) { g_log[0] = 0; g_entity.name = name; ActivateRow(&g_s, 0, id, &g_entity); return g_log; }
#define ID(hi) (((unsigned __int64)(hi) << 32) + 5)
int main()
{
    static void* entity[80]; static void* started[4]; static void* binding[4]; int i;
    for (i = 0; i < 80; ++i) entity[i] = (void*)NotASlot;
    for (i = 0; i < 4; ++i) started[i] = binding[i] = (void*)NotASlot;
    entity[1] = (void*)Name; entity[70] = (void*)KeepOnUnload; entity[72] = (void*)Count; started[2] = (void*)Init; binding[1] = (void*)Create; g_entity.vft = entity;
    Started st = { started }; g_new.started = &st; g_newinfo.gone = Gone; g_s.scripts.less = 0x5a; g_s.bindings.first = g_bound; g_s.bindings.last = g_bound + 3; g_s.bindings.room = g_bound + 3;
    for (i = 0; i < 3; ++i) { g_bound[i].name = 10 * i; g_bound[i].data = &g_binding[i]; g_binding[i].vft = binding; }
    WANT(strcmp(Run(ID(4), 10), "create1;for4;sort1;load4;count0;") == 0); WANT(g_newinfo.count == 1 && g_s.scripts.last - g_s.scripts.first == 1 && g_s.scripts.first->key == ID(4) && g_s.scripts.first->script.data == &g_new && g_s.scripts.dirty == 0);
    g_new.flags = 1; WANT(strcmp(Run(ID(2), 20), "create2;for2;sort2;keep0;load2;count0;") == 0); WANT(g_newinfo.count == 1 && g_s.scripts.last - g_s.scripts.first == 2 && g_s.scripts.first->key == ID(2));
    WANT(strcmp(Run(ID(4), 0), "go0;count0;") == 0);
    g_new.flags = 2; WANT(strcmp(Run(ID(2), 0), "init0;load2;count0;") == 0);
    WANT(strcmp(Run(ID(2) - 1, 0), "create0;for2;sort3;load2;count0;") == 0); WANT(g_s.scripts.first[0].key == ID(2) - 1 && g_s.scripts.first[2].key == ID(4) && g_s.scripts.dirty == 0);
    printf(g_bad ? "00cb8960_TEST FAIL\n" : "00cb8960_TEST PASS\n");
    return g_bad ? 1 : 0;
}
