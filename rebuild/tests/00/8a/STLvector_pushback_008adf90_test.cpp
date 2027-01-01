// Behaviour test for 0x008ADF90, vector<CScriptThing>::push_back: every script thing is a counted holder of its thing; the list grows, the old things are ended and their block freed. Runs the row's object.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { if (++g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(const void* object, int offset) { return *(T*)((char*)object + offset); }
static unsigned int g_random = 1;
static int Random(int n) { g_random = g_random * 1103515245u + 12345u; return (int)((g_random >> 12) % (unsigned int)n); }
static char g_heap[0x40000]; static unsigned int g_top; static int g_on, g_mallocs, g_frees, g_refuse;      // the heap of the function: every block filled, every block given back once; g_refuse: how many requests go through before one is refused (-1: none)
extern "C" void* __cdecl malloc(unsigned int size) { if (g_on && g_refuse >= 0 && g_refuse-- == 0) return 0; char* p = g_heap + g_top + 8; g_top += (size + 23) & ~7u; if (g_top > sizeof g_heap) exit(3); *(unsigned int*)(p - 8) = 0x600D; *(unsigned int*)(p - 4) = size; memset(p, 0x5B, size + 8); if (g_on) ++g_mallocs; return p; }
extern "C" void __cdecl free(void* p) { if (!g_on || !p) return; CHECK(((unsigned int*)p)[-2] == 0x600D); ((unsigned int*)p)[-2] = 0xDEAD; ++g_frees; }
static unsigned int SizeOf(const void* p) { return p && ((unsigned int*)p)[-2] == 0x600D ? ((unsigned int*)p)[-1] : 0; }      // the size of a block that is in use
static bool EndIsClean(const void* p) { return At<unsigned int>(p, SizeOf(p)) == 0x5B5B5B5B; }
void* __cdecl operator new(unsigned int size) { return malloc(size); }
void __cdecl operator delete(void* p) { free(p); }
static unsigned int g_bottom; static void FreshHeap() { if (!g_bottom) g_bottom = g_top + 0x4000; g_top = g_bottom; g_mallocs = g_frees = 0; g_refuse = -1; g_on = 1; }
static void HeapIsEmpty() { g_on = 0; CHECK(g_mallocs == g_frees); }
struct Vec { char* First; char* Last; char* End; };
extern "C" void __cdecl NeverCalled() { printf("a function ran that no path of this test reaches\n"); exit(2); }       // class table entries and the like: the names only have to exist
#pragma comment(linker, "/alternatename:?DecrementScriptCounter@CScriptThing@@UAEXXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetActivationTriggerStatus@CScriptThing@@UBE_NXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetAngleXY@CScriptThing@@UBEMXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetCurrentMapName@CScriptThing@@UBE?AVCCharString@@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetCurrentScriptPriority@CScriptThing@@UBE?AW4EScriptAIPriority@@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetCurrentStateGroupType@CScriptThing@@UBE?AW4EAIStateGroupType@@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetDataString@CScriptThing@@UBE?AVCCharString@@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetDefName@CScriptThing@@UBE?AVCCharString@@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetFocalPos@CScriptThing@@UBE?AVC3DVector@@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetHomeMapName@CScriptThing@@UBE?AVCCharString@@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetHomePos@CScriptThing@@UBE?AVC3DVector@@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetName@CScriptThing@@UBEABVCCharString@@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetPThing@CScriptThing@@UBEPAVCThing@@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetPThingUniqueID@CScriptThing@@UBE_KXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetPos@CScriptThing@@UBEABVC3DVector@@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetScriptCounter@CScriptThing@@UAEJXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?IncrementScriptCounter@CScriptThing@@UAEXXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?IsAlive@CScriptThing@@UBE_NXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?IsAwareOfHero@CScriptThing@@UBE_NXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?IsBeingCarriedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?IsDead@CScriptThing@@UBE_NXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?IsEqualTo@CScriptThing@@MBE_NABV1@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?IsNull@CScriptThing@@UBE_NXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?IsOpenDoor@CScriptThing@@UBE_NXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?IsSneaking@CScriptThing@@UBE_NXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?IsSummonedCreature@CScriptThing@@UBE_NXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?IsUnconscious@CScriptThing@@UBE_NXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?IsUsable@CScriptThing@@UBE_NXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgAttackedWithBareHandsWithoutHittingAnything@CScriptThing@@UBE_NXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgAttackedWithMeleeWeaponWithoutHittingAnything@CScriptThing@@UBE_NXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgExpressionPerformedTo@CScriptThing@@UBE_NAAVCCharString@@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgGetThingsKilled@CScriptThing@@UBE_NAAV?$vector@KV?$allocator@K@std@@@std@@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithBareHands@CScriptThing@@UBE_NXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithMeleeWeapon@CScriptThing@@UBE_NXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgHitEnemyWithRangedWeapon@CScriptThing@@UBE_NXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithBareHands@CScriptThing@@UBE_NXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithMeleeWeapon@CScriptThing@@UBE_NXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgHitFriendWithRangedWeapon@CScriptThing@@UBE_NXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgHowLongWasExpressionPerformed@CScriptThing@@UBEJXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgIsHitBy@CScriptThing@@UBE_NABVCCharString@@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnyAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnyNonAggressiveSpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgIsHitByAnySpecialAbilityFrom@CScriptThing@@UBE_NABVCCharString@@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgIsHitBySpecialAbilityFrom@CScriptThing@@UBE_NW4EHeroAbility@@ABVCCharString@@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithDecapitate@CScriptThing@@UBE_NABVCCharString@@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithFlourish@CScriptThing@@UBE_NABVCCharString@@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithProjectileWeapon@CScriptThing@@UBE_NABVCCharString@@AAM@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgIsHitByWithWeapon@CScriptThing@@UBE_NABVCCharString@@0@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgIsKicked@CScriptThing@@UBE_NXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgIsKilledBy@CScriptThing@@UBE_NABVCCharString@@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgIsKnockedOutBy@CScriptThing@@UBE_NABVCCharString@@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgIsPresentedWithItem@CScriptThing@@UBE_NAAVCCharString@@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgIsTalkedToBy@CScriptThing@@UBE_NABVCCharString@@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgIsTriggeredBy@CScriptThing@@UBE_NABVCCharString@@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgIsUsedBy@CScriptThing@@UBE_NABVCCharString@@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgOnCutSceneAnimEvent@CScriptThing@@UBE_NAAVCCharString@@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgOnMoralityChanged@CScriptThing@@UBE_NAAJ@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgOpenedChest@CScriptThing@@UBE_NXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgPerformedAnyAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgPerformedAnyNonAggressiveSpecialAbility@CScriptThing@@UBE_NXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgPerformedAnySpecialAbility@CScriptThing@@UBE_NXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgPerformedFlourish@CScriptThing@@UBE_NXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgPerformedSpecialAbility@CScriptThing@@UBE_NW4EHeroAbility@@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgPerformedSuccessfulFlourish@CScriptThing@@UBE_NXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgReceivedInventoryItem@CScriptThing@@UBE_NXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgReceivedMoney@CScriptThing@@UBE_NAAJ@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgTalkedToAnyone@CScriptThing@@UBE_NXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgWhoExpressedToMe@CScriptThing@@UBE?AV1@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgWhoHitMe@CScriptThing@@UBE?AV1@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgWhoKilledMe@CScriptThing@@UBE?AV1@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgWhoKnockedMeOut@CScriptThing@@UBE?AV1@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?MsgWhoTalkedToMe@CScriptThing@@UBE?AV1@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?SetActivationTriggerStatus@CScriptThing@@UAEX_N@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?SetAsUsable@CScriptThing@@UAEX_N@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?SetDataString@CScriptThing@@UAEXABVCCharString@@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?SetFriendsWithEverythingFlag@CScriptThing@@UAEX_N@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?SetToKillOnLevelUnload@CScriptThing@@UAEX_N@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?UpdateThingAttachment@CScriptThing@@UAEXXZ=_NeverCalled")
struct Info { int Count; void (__fastcall *Delete)(void*); void* Object; }; struct Holder { void** Table; void* Object; Info* Count; }; static Info g_info[6]; static char g_thing[6]; static int g_ended, g_bases;
extern "C" void __fastcall Deleted(void*) { CHECK(!"a thing that is still held was deleted"); } extern "C" void __fastcall BaseEnd(void*) { ++g_bases; }
#pragma comment(linker, "/alternatename:??1CBaseClass@@UAE@XZ=@BaseEnd@4")
static Holder* const DEAD = (Holder*)0xDEAD0005; extern "C" void* __fastcall EndHolder(Holder* h, void*, int flags) { CHECK(!(flags & 1) && h->Object != DEAD); if (h->Count) --h->Count->Count; h->Object = DEAD; h->Count = 0; ++g_ended; return h; }
static void* g_table[1] = { (void*)EndHolder }; static void Take(Holder* h, int k) { h->Table = g_table; h->Object = k < 0 ? 0 : &g_thing[k]; h->Count = k < 0 ? 0 : &g_info[k]; if (h->Count) ++h->Count->Count; }
static bool Holds(const Holder* h, int k) { return h->Object == (k < 0 ? 0 : &g_thing[k]) && h->Count == (k < 0 ? 0 : &g_info[k]) && h->Table && h->Table != (void**)0x5B5B5B5B; }
static bool Counts(const int* key, int n, int more) { int c[6], i; for (i = 0; i < 6; ++i) c[i] = 1; for (i = 0; i < n; ++i) if (key[i] >= 0) ++c[key[i]]; if (more >= 0) ++c[more]; for (i = 0; i < 6; ++i) if (g_info[i].Count != c[i]) return false; return true; }
typedef void* (__fastcall *Delete)(Holder*, void*, int); static void Drop(Vec* v) { for (Holder* h = (Holder*)v->First; h != (Holder*)v->Last; ++h) ((Delete)h->Table[0])(h, 0, 0); free(v->First); }
static void Start() { FreshHeap(); g_ended = 0; for (int i = 0; i < 6; ++i) { g_info[i].Count = 1; g_info[i].Delete = Deleted; g_info[i].Object = &g_thing[i]; } }
extern "C" void __fastcall Function(Vec* self, void*, const Holder* x); extern "C" void __fastcall Grow(Vec* self, void*, Holder* place, const Holder* x, const void* tag, unsigned int n, bool end);
#pragma comment(linker, "/alternatename:@Function@12=?push_back@?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@QAEXABVCScriptThing@@@Z")
#pragma comment(linker, "/alternatename:@Grow@28=?_M_insert_overflow@?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@IAEXPAVCScriptThing@@ABV3@ABU__false_type@2@I_N@Z")
int main()
{
    CHECK(sizeof(Holder) == 12); int turn, i;
    for (turn = 0; turn < 500; ++turn) {        // one after the other, some of them copies of one that the list holds
        Start(); Vec v = { 0, 0, 0 }; int key[24], n = Random(24);
        for (i = 0; i < n; ++i) { Holder x; int k = Random(7) - 1; const Holder* from = &x; if (i && Random(3) == 0) { int q = Random(i); k = key[q]; from = (Holder*)v.First + q; } else Take(&x, k); key[i] = k; Function(&v, 0, from); if (from == &x) EndHolder(&x, 0, 0);
            CHECK((v.Last - v.First) / 12 == i + 1 && SizeOf(v.First) == (unsigned)(v.End - v.First) && g_mallocs == g_frees + 1 && Counts(key, i + 1, -1)); if (g_fails) return 1; } for (i = 0; i < n; ++i) CHECK(Holds((Holder*)v.First + i, key[i])); Drop(&v); CHECK(Counts(key, 0, -1)); HeapIsEmpty();
    }
    for (turn = 0; turn < 3000; ++turn) {        // the growth by itself: n things at any place
        int size = Random(9), at = Random(size + 1), n = Random(5), key[16], len = size + (size > n ? size : n), k = Random(7) - 1; bool end = at == size && Random(2); Start(); Holder *c = size || Random(2) ? (Holder*)malloc(12 * size + 12) : 0, other; for (i = 0; i < size; ++i) Take(&c[i], key[i] = Random(7) - 1);
        Take(&other, k); const Holder* x = &other; if (size && Random(3) == 0) { int q = Random(size); x = c + q; EndHolder(&other, 0, 0); Take(&other, k = key[q]); } Vec v = { (char*)c, (char*)(c + size), (char*)(c + size) }; int ended = g_ended, before = g_frees; Grow(&v, 0, c + at, x, 0, n, end);
        Holder* d = (Holder*)v.First; for (i = size - 1; i >= at; --i) key[i + n] = key[i]; for (i = at; i < at + n; ++i) key[i] = k; CHECK(g_ended == ended + size && g_frees == before + (c != 0)); size += n;
        CHECK((!c || d != c) && v.Last == (char*)(d + size) && v.End == (char*)(d + len) && SizeOf(d) == 12 * (unsigned)len && (!d || EndIsClean(d)) && Counts(key, size, k)); if (g_fails) return 1; for (i = 0; i < size; ++i) CHECK(Holds(&d[i], key[i])); Drop(&v); EndHolder(&other, 0, 0); CHECK(Counts(key, 0, -1)); HeapIsEmpty();
    }
    Holder x; Start(); Take(&x, 2); Vec v = { 0, 0, 0 }; g_refuse = 0; Function(&v, 0, &x); CHECK(v.First == 0 && v.Last == (char*)12 && v.End == (char*)12 && g_info[2].Count == 2); HeapIsEmpty();        // no memory: nothing is written to address 0, nothing counted
    printf(g_fails ? "008adf90_TEST FAIL\n" : "008adf90_TEST PASS\n");
    return g_fails ? 1 : 0;
}
