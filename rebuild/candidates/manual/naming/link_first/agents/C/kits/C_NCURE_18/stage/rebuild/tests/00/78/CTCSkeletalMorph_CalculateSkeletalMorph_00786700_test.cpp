// Behaviour test for 0x00786700 CTCSkeletalMorph::CalculateSkeletalMorph() const, linked with the row's object: the morph is reset, each of the component's morphs adds one parameter of its target and gets its
// strength, then the morph is told; the resource manager is made on first use, once.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static char g_words[2048];                                              // what the function did, in its order
static void Word(const char* s) { if (strlen(g_words) + strlen(s) < 2040) strcat(g_words, s); }
static void Number(long n) { char b[16]; sprintf(b, "%ld", n); Word(b); }
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (%s)\n", __LINE__, #c, g_words); return 1; } } while (0)
template <class T> static void Put(void* object, int at, T value) { memcpy((char*)object + at, &value, sizeof value); }
template <class T> static T At(const void* object, int at, T*) { T value; memcpy(&value, (const char*)object + at, sizeof value); return value; }
#define AT(type, object, at) At((object), (at), (type*)0)
extern "C" void UnusedSlot() { printf("FAIL: a slot was called that the function does not use\n"); exit(3); }   // the other entries of the class tables

class CCharString { public: ~CCharString(); };
CCharString::~CCharString() { Word("~string? "); }
void __cdecl operator delete(void*);
static int g_infosDeleted = 0;
static void* g_made[16]; static int g_makes = 0;
void* __cdecl operator new(size_t size) { Word("new "); Number((long)size); Word("; "); void* p = calloc(1, size); g_made[g_makes++] = p; return p; }
void __cdecl operator delete(void*) { ++g_infosDeleted; }
template <class T> class CCountedPointer { public: static void __fastcall DeleteData(void* data); void Reset(T* data); T* Data; long* Info; };
class C3DSkeletalMorphTarget { public: int Id; };
class CSkeletalMorphResourceManager { public: CCountedPointer<C3DSkeletalMorphTarget>& GetMorphTarget(const CCharString& name); };
template <class T> class CTBaseSingleton { private: static CCountedPointer<T> PClass; };
template <> CCountedPointer<CSkeletalMorphResourceManager> CTBaseSingleton<CSkeletalMorphResourceManager>::PClass = { 0, 0 };
static CSkeletalMorphResourceManager* g_manager = 0;
template <> void CCountedPointer<CSkeletalMorphResourceManager>::Reset(CSkeletalMorphResourceManager* data) { Word("manager; "); Data = g_manager = data; }                         // 0x004A9A80
static C3DSkeletalMorphTarget g_targets[3]; static long g_infos[3][3]; static CCountedPointer<C3DSkeletalMorphTarget> g_pointers[3]; static char g_morphs[3][12];
CCountedPointer<C3DSkeletalMorphTarget>& CSkeletalMorphResourceManager::GetMorphTarget(const CCharString& name)                                                                  // 0x006C3620
{
    int i = ((char*)&name - g_morphs[0]) / 12; Word(this == g_manager && (char*)&name == g_morphs[i] + 4 ? "target " : "target? "); Number(i); Word("; "); return g_pointers[i];
}
class C3DSkeletalMorphParameter { public: C3DSkeletalMorphParameter(const C3DSkeletalMorphTarget& target); void SetCurrentValue(float value); int Target; float Value; char Rest[12]; };
C3DSkeletalMorphParameter::C3DSkeletalMorphParameter(const C3DSkeletalMorphTarget& target) : Target(target.Id), Value(-1) { }                                                 // 0x00A455A0
void C3DSkeletalMorphParameter::SetCurrentValue(float value) { Value = value; Word("value "); Number((long)(value * 100)); Word("; "); }                                        // 0x00A45370
template <> void __fastcall CCountedPointer<C3DSkeletalMorphParameter>::DeleteData(void*) { Word("DeleteData "); }
class C3DSkeletalMorph { public: void Reset(); void AddMorphParameter(const CCountedPointer<C3DSkeletalMorphParameter>& parameter); void NotifyParamUpdate(); int Id; };
static C3DSkeletalMorph g_morph; static CCountedPointer<C3DSkeletalMorphParameter> g_added[4]; static int g_adds = 0; static bool g_keep = true;
void C3DSkeletalMorph::Reset() { Word(this == &g_morph ? "reset; " : "reset? "); }                                                                                               // 0x00A45410
void C3DSkeletalMorph::AddMorphParameter(const CCountedPointer<C3DSkeletalMorphParameter>& p) { g_added[g_adds++] = p; if (g_keep) ++p.Info[0]; Word("add; "); }                // 0x00A45470
void C3DSkeletalMorph::NotifyParamUpdate() { Word(this == &g_morph ? "notify; " : "notify? "); }                                                                                 // 0x00A45330
extern "C" void __fastcall Calculate(const void* component);
#pragma comment(linker, "/alternatename:@Calculate@4=?CalculateSkeletalMorph@CTCSkeletalMorph@@ABEXXZ")

int main()
{
    static char component[0x24]; int i; g_makes = 0;
    for (i = 0; i < 3; ++i) { g_targets[i].Id = 30 + i; g_infos[i][0] = 5; g_pointers[i].Data = &g_targets[i]; g_pointers[i].Info = g_infos[i]; Put(g_morphs[i], 8, 0.25f * (i + 1)); }
    Put(component, 0x1c, &g_morph); Put(component, 0x10, (void*)g_morphs); Put(component, 0x14, (void*)g_morphs);
    Calculate(component);
    CHECK(strcmp(g_words, "reset; notify; ") == 0 && !g_manager);                                          // no morph, no manager
    g_words[0] = 0; Put(component, 0x14, (void*)(g_morphs + 2));
    Calculate(component);
    CHECK(strcmp(g_words, "reset; new 16; manager; target 0; new 20; new 12; add; value 25; target 1; new 20; new 12; add; value 50; notify; ") == 0);
    CHECK(g_adds == 2 && g_added[0].Data->Target == 30 && g_added[0].Data->Value == 0.25f && g_added[1].Data->Target == 31 && g_added[1].Data->Value == 0.5f);
    CHECK(g_added[0].Info[0] == 1 && g_added[1].Info[0] == 1 && g_added[0].Info[2] == (long)g_added[0].Data);  // only the morph's reference is left
    for (i = 0; i < 3; ++i) CHECK(g_infos[i][0] == 5);                                                         // the targets' references are given back
    g_words[0] = 0; g_keep = false; Put(component, 0x10, (void*)(g_morphs + 2)); Put(component, 0x14, (void*)(g_morphs + 3)); i = g_infosDeleted;
    Calculate(component);
    CHECK(strcmp(g_words, "reset; target 2; new 20; new 12; add; value 75; DeleteData notify; ") == 0 && g_infosDeleted == i + 1);   // nobody keeps it: the parameter goes
    puts("00786700_TEST PASS");
    return 0;
}
